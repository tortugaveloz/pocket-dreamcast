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
  // Pipeline (each stage a few logic levels):
  //   R1 operand kinds, mantissas, product exponents     R2 the four products; special-case decision
  //   R3 products normalised, exponents                  R4 largest exponent (compare tree)
  //   R5 alignment                                       R6 signs, pair sums
  //   R7 total                                           R8 magnitude
  //   R9 leading-zero count                              R10 normalising shift
  //   R11 round and pack
  // ---------------------------------------------------------------- R1
  logic [31:0] x [4];
  logic [31:0] y [4];
  logic [2:0]  kx [4];
  logic [2:0]  ky [4];
  always_comb begin
    for (int i = 0; i < 4; i++) begin
      x[i] = in_x[32*i +: 32]; y[i] = in_y[32*i +: 32];
      kx[i] = kind(x[i], in_dn); ky[i] = kind(y[i], in_dn);
    end
  end
  logic        v1, rm1;
  logic [2:0]  kx1 [4]; logic [2:0] ky1 [4]; logic sg1 [4];
  logic [23:0] mx1 [4]; logic [23:0] my1 [4];
  logic [9:0]  ep1 [4];
  always_ff @(posedge clk) begin
    v1 <= in_v & ~rst; rm1 <= in_rm;
    for (int i = 0; i < 4; i++) begin
      kx1[i] <= kx[i]; ky1[i] <= ky[i]; sg1[i] <= x[i][31] ^ y[i][31];
      mx1[i] <= {1'b1, x[i][22:0]}; my1[i] <= {1'b1, y[i][22:0]};
      ep1[i] <= {2'b00, x[i][30:23]} + {2'b00, y[i][30:23]} - 10'd127;
    end
  end
  logic        ps1 [4]; logic pz1 [4];
  always_comb for (int i = 0; i < 4; i++) begin ps1[i] = sg1[i]; pz1[i] = (kx1[i] == 3'd0) || (ky1[i] == 3'd0); end

  // special cases, from the registered kinds
  logic        sp_v; logic [31:0] sp_res; logic [5:0] sp_fl;
  logic        any_snan, any_qnan, any_den, any_pinf, any_ninf, inf0, allz, zs; logic pinf [4];
  always_comb begin
    any_snan = 0; any_qnan = 0; any_den = 0; any_pinf = 0; any_ninf = 0; inf0 = 0; allz = 1; zs = 1;
    for (int i = 0; i < 4; i++) begin
      pinf[i] = (kx1[i] == 3'd2) || (ky1[i] == 3'd2);
      if (kx1[i] == 3'd4 || ky1[i] == 3'd4) any_snan = 1;
      if (kx1[i] == 3'd3 || ky1[i] == 3'd3) any_qnan = 1;
      if (kx1[i] == 3'd5 || ky1[i] == 3'd5) any_den = 1;
      if ((kx1[i] == 3'd2 && ky1[i] == 3'd0) || (kx1[i] == 3'd0 && ky1[i] == 3'd2)) inf0 = 1;
      if (pinf[i] && !ps1[i]) any_pinf = 1;
      if (pinf[i] &&  ps1[i]) any_ninf = 1;
      if (!pz1[i]) allz = 0;
      if (pz1[i] && !ps1[i]) zs = 0;          // zs: all zero products are negative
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

  // ---------------------------------------------------------------- R2: the four products
  logic        v2, sp2, rm2; logic [31:0] spres2; logic [5:0] spfl2;
  logic [47:0] pm2 [4]; logic [9:0] ep2 [4]; logic ps2 [4]; logic pz2 [4];
  generate if (PAR == 4) begin : g_par
    assign ready = 1'b1;
    always_ff @(posedge clk) begin
      v2 <= v1 & ~rst; sp2 <= sp_v; spres2 <= sp_res; spfl2 <= sp_fl; rm2 <= rm1;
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
        if (cnt == 3'd4) begin busy_s <= 1'b0; pm2[3] <= pser; v2 <= 1'b1; sp2 <= sp_v; spres2 <= sp_res; spfl2 <= sp_fl; rm2 <= rm1;
          for (int i = 0; i < 4; i++) begin ep2[i] <= ep1[i]; ps2[i] <= ps1[i]; pz2[i] <= pz1[i]; end end
      end
    end
  end endgenerate

  // ---------------------------------------------------------------- R3: normalise the products
  logic        v3, sp3, rm3; logic [31:0] spres3; logic [5:0] spfl3;
  logic [47:0] pn3 [4]; logic signed [9:0] en3 [4]; logic ps3 [4]; logic pz3 [4];
  always_ff @(posedge clk) begin
    v3 <= v2 & ~rst; sp3 <= sp2; spres3 <= spres2; spfl3 <= spfl2; rm3 <= rm2;
    for (int i = 0; i < 4; i++) begin
      pn3[i] <= pm2[i][47] ? pm2[i] : {pm2[i][46:0], 1'b0};
      en3[i] <= $signed(ep2[i]) + $signed({9'd0, pm2[i][47]}); ps3[i] <= ps2[i]; pz3[i] <= pz2[i];
    end
  end

  // ---------------------------------------------------------------- R4: the largest exponent (a compare tree)
  logic        v4, sp4, rm4; logic [31:0] spres4; logic [5:0] spfl4;
  logic [47:0] pn4 [4]; logic signed [9:0] en4 [4]; logic ps4 [4]; logic pz4 [4]; logic signed [9:0] emax4;
  logic signed [9:0] c0, c1, emx;
  always_comb begin
    c0 = (!pz3[0] && (pz3[1] || en3[0] >= en3[1])) ? (pz3[0] ? -10'sd512 : en3[0]) : (pz3[1] ? -10'sd512 : en3[1]);
    c1 = (!pz3[2] && (pz3[3] || en3[2] >= en3[3])) ? (pz3[2] ? -10'sd512 : en3[2]) : (pz3[3] ? -10'sd512 : en3[3]);
    emx = (c0 >= c1) ? c0 : c1;
  end
  always_ff @(posedge clk) begin
    v4 <= v3 & ~rst; sp4 <= sp3; spres4 <= spres3; spfl4 <= spfl3; rm4 <= rm3;
    emax4 <= emx;
    for (int i = 0; i < 4; i++) begin pn4[i] <= pn3[i]; en4[i] <= en3[i]; ps4[i] <= ps3[i]; pz4[i] <= pz3[i]; end
  end

  // ---------------------------------------------------------------- R5: align to the largest exponent
  logic        v5, sp5, rm5; logic [31:0] spres5; logic [5:0] spfl5;
  logic [51:0] al5 [4]; logic ps5 [4]; logic signed [9:0] emax5;
  logic [51:0] al_c [4]; logic signed [9:0] sh [4];
  always_comb begin
    for (int i = 0; i < 4; i++) begin
      sh[i] = emax4 - en4[i];
      al_c[i] = pz4[i] ? 52'd0 : ((sh[i] > 10'sd50) ? 52'd0 : ({2'b00, pn4[i], 2'b00} >> sh[i][5:0]));
    end
  end
  always_ff @(posedge clk) begin
    v5 <= v4 & ~rst; sp5 <= sp4; spres5 <= spres4; spfl5 <= spfl4; rm5 <= rm4; emax5 <= emax4;
    for (int i = 0; i < 4; i++) begin al5[i] <= al_c[i]; ps5[i] <= ps4[i]; end
  end

  // ---------------------------------------------------------------- R6: signs and pair sums
  logic        v6, sp6, rm6; logic [31:0] spres6; logic [5:0] spfl6;
  logic signed [53:0] s01, s23; logic signed [9:0] emax6;
  logic signed [53:0] t [4];
  always_comb for (int i = 0; i < 4; i++) t[i] = ps5[i] ? -$signed({2'b00, al5[i]}) : $signed({2'b00, al5[i]});
  always_ff @(posedge clk) begin
    v6 <= v5 & ~rst; sp6 <= sp5; spres6 <= spres5; spfl6 <= spfl5; rm6 <= rm5; emax6 <= emax5;
    s01 <= t[0] + t[1]; s23 <= t[2] + t[3];
  end

  // ---------------------------------------------------------------- R7: total
  logic        v7, sp7, rm7; logic [31:0] spres7; logic [5:0] spfl7;
  logic signed [53:0] sum7; logic signed [9:0] emax7;
  always_ff @(posedge clk) begin
    v7 <= v6 & ~rst; sp7 <= sp6; spres7 <= spres6; spfl7 <= spfl6; rm7 <= rm6; emax7 <= emax6;
    sum7 <= s01 + s23;
  end

  // ---------------------------------------------------------------- R8: magnitude
  logic        v8, sp8, rm8, s8, z8; logic [31:0] spres8; logic [5:0] spfl8;
  logic [53:0] mg8; logic signed [9:0] emax8;
  always_ff @(posedge clk) begin
    v8 <= v7 & ~rst; sp8 <= sp7; spres8 <= spres7; spfl8 <= spfl7; rm8 <= rm7; emax8 <= emax7;
    s8 <= sum7[53]; z8 <= (sum7 == 54'sd0);
    mg8 <= sum7[53] ? -sum7 : sum7;
  end

  // ---------------------------------------------------------------- R9: leading zeros
  logic        v9, sp9, rm9, s9, z9; logic [31:0] spres9; logic [5:0] spfl9;
  logic [53:0] mg9; logic [5:0] lz9; logic signed [9:0] emax9;
  logic [5:0] lzc;
  always_comb begin
    lzc = 6'd54;
    for (int i = 0; i < 54; i++) if (mg8[i]) lzc = 6'(53 - i);
  end
  always_ff @(posedge clk) begin
    v9 <= v8 & ~rst; sp9 <= sp8; spres9 <= spres8; spfl9 <= spfl8; rm9 <= rm8; emax9 <= emax8; s9 <= s8; z9 <= z8;
    mg9 <= mg8; lz9 <= lzc;
  end

  // ---------------------------------------------------------------- R10: normalise
  logic        v10, sp10, rm10, s10, z10; logic [31:0] spres10; logic [5:0] spfl10;
  logic [53:0] mag10; logic signed [9:0] ex10;
  always_ff @(posedge clk) begin
    v10 <= v9 & ~rst; sp10 <= sp9; spres10 <= spres9; spfl10 <= spfl9; rm10 <= rm9; s10 <= s9; z10 <= z9;
    mag10 <= mg9 << lz9;                                           // leading one at bit 53
    ex10  <= emax9 + 10'sd4 - $signed({4'd0, lz9});              // leading one was at window bit 53 - lz (bit 49 has weight 2^emax)
  end

  // ---------------------------------------------------------------- R11: round and pack
  logic [37:0] rp;
  always_comb rp = rnd_pack(s10, ex10, mag10[53:30], mag10[29], |mag10[28:0], rm10);
  always_ff @(posedge clk) begin
    out_v <= v10 & ~rst;
    if (sp10) begin out_res <= spres10; out_flags <= spfl10; end
    else if (z10) begin out_res <= 32'd0; out_flags <= 6'b000001; end            // exact cancellation: +0, inexact set
    else begin out_res <= rp[31:0]; out_flags <= rp[37:32] | 6'b000001; end
  end
endmodule
