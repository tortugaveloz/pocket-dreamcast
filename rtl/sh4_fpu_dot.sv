// Four-term inner product for FIPR (one pass) and FTRV (one row per pass): sum of x[i]*y[i], i = 0..3.
// Like the SH-4's own unit this is an approximate-value computation: the four exact 48-bit products are aligned to
// the largest exponent in a 50-bit window (what falls below it is dropped), summed, normalised and rounded once.
// Four 24x24 multipliers (DSP blocks). The inexact flag is always set for finite results (manual 6.6.1).
// Six register stages.
module sh4_fpu_dot
  import sh4_fp_pkg::*;
#(
  parameter int PAR = 4        // multipliers: 4 = one pass per issue; 1 = one multiplier used four times (issue every 4 cycles)
) (
  input  logic        clk,
  input  logic        rst,
  input  logic        in_v,
  input  logic [127:0] in_x,     // x[3:0]
  input  logic [127:0] in_y,
  input  logic        in_rm,
  input  logic        in_dn,
  output logic        out_v,
  output logic [31:0] out_res,
  output logic [5:0]  out_flags,
  output logic        ready      // can accept a new pass (always 1 with PAR = 4)
);
  // ---------------------------------------------------------------- D1: classify, special cases
  logic [31:0] x [4];
  logic [31:0] y [4];
  logic [2:0]  kx [4];
  logic [2:0]  ky [4];
  logic        sp_v; logic [31:0] sp_res; logic [5:0] sp_fl;
  logic        any_snan, any_qnan, any_den, any_pinf, any_ninf, inf0, allz; logic zs;
  logic        ps [4]; logic pz [4]; logic pinf [4];
  always_comb begin
    any_snan = 0; any_qnan = 0; any_den = 0; any_pinf = 0; any_ninf = 0; inf0 = 0; allz = 1; zs = 1;
    for (int i = 0; i < 4; i++) begin
      x[i] = in_x[32*i +: 32]; y[i] = in_y[32*i +: 32];
      kx[i] = kind(x[i], in_dn); ky[i] = kind(y[i], in_dn);
      ps[i] = x[i][31] ^ y[i][31];
      pz[i] = (kx[i] == 3'd0) || (ky[i] == 3'd0);
      pinf[i] = (kx[i] == 3'd2) || (ky[i] == 3'd2);
      if (kx[i] == 3'd4 || ky[i] == 3'd4) any_snan = 1;
      if (kx[i] == 3'd3 || ky[i] == 3'd3) any_qnan = 1;
      if (kx[i] == 3'd5 || ky[i] == 3'd5) any_den = 1;
      if ((kx[i] == 3'd2 && ky[i] == 3'd0) || (kx[i] == 3'd0 && ky[i] == 3'd2)) inf0 = 1;
      if (pinf[i] && !ps[i]) any_pinf = 1;
      if (pinf[i] &&  ps[i]) any_ninf = 1;
      if (!pz[i]) allz = 0;
      if (pz[i] && !ps[i]) zs = 0;          // zs: all zero products are negative
    end
    sp_v = 1; sp_res = 32'd0; sp_fl = 6'd0;
    if (any_snan)                  begin sp_res = QNAN; sp_fl[FV] = 1; end
    else if (any_qnan)             sp_res = QNAN;
    else if (any_den)              sp_fl[FE] = 1;
    else if (inf0 || (any_pinf && any_ninf)) begin sp_res = QNAN; sp_fl[FV] = 1; end
    else if (any_pinf)             sp_res = 32'h7F800000;
    else if (any_ninf)             sp_res = 32'hFF800000;
    else if (allz)                 sp_res = {zs, 31'd0};
    else sp_v = 0;
  end

  logic        v1, sp1, rm1;
  logic [31:0] spres1; logic [5:0] spfl1;
  logic [23:0] mx1 [4]; logic [23:0] my1 [4];
  logic [9:0]  ep1 [4]; logic ps1 [4]; logic pz1 [4];
  always_ff @(posedge clk) begin
    v1 <= in_v & ~rst; sp1 <= sp_v; spres1 <= sp_res; spfl1 <= sp_fl; rm1 <= in_rm;
    for (int i = 0; i < 4; i++) begin
      mx1[i] <= {1'b1, x[i][22:0]}; my1[i] <= {1'b1, y[i][22:0]};
      ep1[i] <= {2'b00, x[i][30:23]} + {2'b00, y[i][30:23]} - 10'd127;
      ps1[i] <= ps[i]; pz1[i] <= pz[i];
    end
  end

  // ---------------------------------------------------------------- D2: the four products
  logic        v2, sp2, rm2; logic [31:0] spres2; logic [5:0] spfl2;
  logic [47:0] pm2 [4]; logic [9:0] ep2 [4]; logic ps2 [4]; logic pz2 [4];
  generate if (PAR == 4) begin : g_par
    assign ready = 1'b1;
    always_ff @(posedge clk) begin
      v2 <= v1 & ~rst; sp2 <= sp1; spres2 <= spres1; spfl2 <= spfl1; rm2 <= rm1;
      for (int i = 0; i < 4; i++) begin
        pm2[i] <= mx1[i] * my1[i]; ep2[i] <= ep1[i]; ps2[i] <= ps1[i]; pz2[i] <= pz1[i];
      end
    end
  end else begin : g_ser
    // one 24x24 multiplier, four cycles per pass; the first-stage registers hold the operands meanwhile
    logic [2:0] cnt; logic busy_s;
    logic [47:0] pser; logic [23:0] ma_s, mb_s;
    assign ready = ~busy_s & ~v1;
    always_comb begin ma_s = mx1[cnt[1:0]]; mb_s = my1[cnt[1:0]]; end
    always_ff @(posedge clk) begin
      v2 <= 1'b0;
      if (rst) begin busy_s <= 1'b0; cnt <= 3'd0; end
      else if (v1 && !busy_s) begin busy_s <= 1'b1; cnt <= 3'd0; end
      else if (busy_s) begin
        pser <= ma_s * mb_s;
        if (cnt >= 3'd1) pm2[cnt[1:0] - 2'd1] <= pser;
        cnt <= cnt + 3'd1;
        if (cnt == 3'd4) begin busy_s <= 1'b0; pm2[3] <= pser; v2 <= 1'b1; sp2 <= sp1; spres2 <= spres1; spfl2 <= spfl1; rm2 <= rm1;
          for (int i = 0; i < 4; i++) begin ep2[i] <= ep1[i]; ps2[i] <= ps1[i]; pz2[i] <= pz1[i]; end end
      end
    end
  end endgenerate

  // ---------------------------------------------------------------- D3: normalise, find the largest exponent
  logic        v3, sp3, rm3; logic [31:0] spres3; logic [5:0] spfl3;
  logic [47:0] pn3 [4]; logic signed [9:0] en3 [4]; logic ps3 [4]; logic pz3 [4]; logic signed [9:0] emax3;
  logic signed [9:0] en_c [4]; logic signed [9:0] emx;
  always_comb begin
    emx = -10'sd512;
    for (int i = 0; i < 4; i++) begin
      en_c[i] = $signed(ep2[i]) + $signed({9'd0, pm2[i][47]});
      if (!pz2[i] && en_c[i] > emx) emx = en_c[i];
    end
  end
  always_ff @(posedge clk) begin
    v3 <= v2 & ~rst; sp3 <= sp2; spres3 <= spres2; spfl3 <= spfl2; rm3 <= rm2;
    emax3 <= emx;
    for (int i = 0; i < 4; i++) begin
      pn3[i] <= pm2[i][47] ? pm2[i] : {pm2[i][46:0], 1'b0};
      en3[i] <= en_c[i]; ps3[i] <= ps2[i]; pz3[i] <= pz2[i];
    end
  end

  // ---------------------------------------------------------------- D4: align to the largest exponent and add
  logic        v4, sp4, rm4; logic [31:0] spres4; logic [5:0] spfl4;
  logic signed [53:0] sum_c; logic signed [53:0] term [4];
  logic [51:0] al [4]; logic signed [9:0] sh [4];
  logic signed [53:0] sum4; logic signed [9:0] emax4;
  always_comb begin
    sum_c = 54'sd0;
    for (int i = 0; i < 4; i++) begin
      sh[i] = emax3 - en3[i];
      al[i] = pz3[i] ? 52'd0 : ((sh[i] > 10'sd50) ? 52'd0 : ({2'b00, pn3[i], 2'b00} >> sh[i][5:0]));
      term[i] = ps3[i] ? -$signed({2'b00, al[i]}) : $signed({2'b00, al[i]});
      sum_c = sum_c + term[i];
    end
  end
  always_ff @(posedge clk) begin
    v4 <= v3 & ~rst; sp4 <= sp3; spres4 <= spres3; spfl4 <= spfl3; rm4 <= rm3;
    sum4 <= sum_c; emax4 <= emax3;
  end

  // ---------------------------------------------------------------- D5: sign, magnitude, normalise
  logic        v5, sp5, rm5, s5, z5; logic [31:0] spres5; logic [5:0] spfl5;
  logic [53:0] mag5; logic [5:0] lz; logic signed [9:0] ex5; logic [53:0] mg;
  always_comb begin
    mg = sum4[53] ? -sum4 : sum4;
    lz = 6'd54;
    for (int i = 0; i < 54; i++) if (mg[i]) lz = 6'(53 - i);
  end
  always_ff @(posedge clk) begin
    v5 <= v4 & ~rst; sp5 <= sp4; spres5 <= spres4; spfl5 <= spfl4; rm5 <= rm4;
    s5 <= sum4[53]; z5 <= (sum4 == 54'sd0);
    mag5 <= mg << lz;                                            // leading one at bit 53
    ex5  <= emax4 + 10'sd4 - $signed({4'd0, lz});             // leading one was at window bit 53 - lz (bit 49 has weight 2^emax)
  end

  // ---------------------------------------------------------------- D6: round and pack
  logic [37:0] rp;
  always_comb rp = rnd_pack(s5, ex5, mag5[53:30], mag5[29], |mag5[28:0], rm5);
  always_ff @(posedge clk) begin
    out_v <= v5 & ~rst;
    if (sp5) begin out_res <= spres5; out_flags <= spfl5; end
    else if (z5) begin out_res <= 32'd0; out_flags <= 6'b000001; end            // exact cancellation: +0, inexact set
    else begin out_res <= rp[31:0]; out_flags <= rp[37:32] | 6'b000001; end
  end
endmodule
