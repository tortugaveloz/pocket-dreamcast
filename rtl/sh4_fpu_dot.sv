// Four-term inner product for FIPR (one pass) and FTRV (one row per pass): sum of x[i]*y[i], i = 0..3.
// Like the SH-4's own unit this is an approximate-value computation: the four exact 48-bit products (not normalised)
// are aligned to the largest product exponent in a 52-bit window (what falls below it is dropped), summed, normalised
// and rounded once. Four 24x24 multipliers (DSP blocks). The inexact flag is always set for finite results
// (manual 6.6.1). Used with FIPR_SER = 0 (sh4_fpu.sv); a new pass can start every cycle.
module sh4_fpu_dot
  import sh4_fp_pkg::*;
#(
  parameter int PAR = 4        // (only 4: one pass per cycle)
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
  output logic        ready      // can accept a new pass (always 1)
);
  // Pipeline (eight register stages):
  //   R1 operand kinds (special-operand summary), mantissas, product exponents
  //   R2 the four products (DSP); the largest exponent         R3 alignment
  //   R4 signs, pair sums          R5 total and magnitude      R6 leading-zero count
  //   R7 normalising shift         R8 round and pack, special results
  assign ready = 1'b1;
  // ---------------------------------------------------------------- R1
  logic [31:0] x [4];
  logic [31:0] y [4];
  logic [2:0]  kx [4];
  logic [2:0]  ky [4];
  logic [7:0]  inf;
  always_comb begin
    inf = INFO_NONE;
    for (int i = 0; i < 4; i++) begin
      x[i] = in_x[32*i +: 32]; y[i] = in_y[32*i +: 32];
      kx[i] = kind(x[i], in_dn); ky[i] = kind(y[i], in_dn);
      inf = info_merge(inf, term_info(kx[i], ky[i], x[i][31] ^ y[i][31]));
    end
  end
  logic        v1, rm1; logic [7:0] in1;
  logic        sg1 [4]; logic pz1 [4];
  logic [23:0] mx1 [4]; logic [23:0] my1 [4];
  logic [9:0]  ep1 [4];
  always_ff @(posedge clk) begin
    v1 <= in_v & ~rst; rm1 <= in_rm; in1 <= inf;
    for (int i = 0; i < 4; i++) begin
      sg1[i] <= x[i][31] ^ y[i][31]; pz1[i] <= (kx[i] == 3'd0) || (ky[i] == 3'd0);
      mx1[i] <= {1'b1, x[i][22:0]}; my1[i] <= {1'b1, y[i][22:0]};
      ep1[i] <= {2'b00, x[i][30:23]} + {2'b00, y[i][30:23]} - 10'd127;
    end
  end

  // ---------------------------------------------------------------- R2: the four products; the largest exponent
  logic signed [9:0] c0, c1, emx; logic signed [9:0] eq1 [4];
  always_comb begin
    for (int i = 0; i < 4; i++) eq1[i] = pz1[i] ? -10'sd512 : $signed(ep1[i]);
    // all six comparisons at once, then a one-hot select (ties: the lower index)
    begin
      logic g01, g02, g03, g12, g13, g23; logic [3:0] w;
      g01 = eq1[0] >= eq1[1]; g02 = eq1[0] >= eq1[2]; g03 = eq1[0] >= eq1[3];
      g12 = eq1[1] >= eq1[2]; g13 = eq1[1] >= eq1[3]; g23 = eq1[2] >= eq1[3];
      w[0] = g01 & g02 & g03; w[1] = ~g01 & g12 & g13; w[2] = ~g02 & ~g12 & g23; w[3] = ~g03 & ~g13 & ~g23;
      emx = ({10{w[0]}} & eq1[0]) | ({10{w[1]}} & eq1[1]) | ({10{w[2]}} & eq1[2]) | ({10{w[3]}} & eq1[3]);
      c0 = '0; c1 = '0;
    end
  end
  logic        v2, rm2; logic [7:0] in2; logic signed [9:0] emax2;
  logic [47:0] pm2 [4]; logic signed [9:0] ep2 [4]; logic ps2 [4]; logic pz2 [4];
  always_ff @(posedge clk) begin
    v2 <= v1 & ~rst; rm2 <= rm1; in2 <= in1; emax2 <= emx;
    for (int i = 0; i < 4; i++) begin
      pm2[i] <= mx1[i] * my1[i]; ep2[i] <= ep1[i]; ps2[i] <= sg1[i]; pz2[i] <= pz1[i];
    end
  end

  // ---------------------------------------------------------------- R3: align to the largest exponent
  // bit 46 of a product has the weight 2^(ep - 127); it goes to bit 50 of the window when ep = emax
  logic [51:0] al_c [4]; logic signed [9:0] sh [4];
  always_comb begin
    for (int i = 0; i < 4; i++) begin
      sh[i] = emax2 - ep2[i];
      al_c[i] = (pz2[i] || sh[i] > 10'sd63) ? 52'd0 : ({pm2[i], 4'd0} >> sh[i][5:0]);
    end
  end
  logic        v3, rm3; logic [7:0] in3; logic signed [9:0] emax3;
  logic [51:0] al3 [4]; logic ps3 [4];
  always_ff @(posedge clk) begin
    v3 <= v2 & ~rst; rm3 <= rm2; in3 <= in2; emax3 <= emax2;
    for (int i = 0; i < 4; i++) begin al3[i] <= al_c[i]; ps3[i] <= ps2[i]; end
  end

  // ---------------------------------------------------------------- R4: signs and pair sums
  logic        v4, rm4; logic [7:0] in4; logic signed [9:0] emax4;
  logic signed [53:0] s01, s23;
  logic signed [53:0] t [4];
  always_comb for (int i = 0; i < 4; i++) t[i] = ps3[i] ? -$signed({2'b00, al3[i]}) : $signed({2'b00, al3[i]});
  always_ff @(posedge clk) begin
    v4 <= v3 & ~rst; rm4 <= rm3; in4 <= in3; emax4 <= emax3;
    s01 <= t[0] + t[1]; s23 <= t[2] + t[3];
  end

  // ---------------------------------------------------------------- R5: total and magnitude
  logic        v5, rm5, s5, z5; logic [7:0] in5; logic signed [9:0] emax5;
  logic [53:0] mg5; logic signed [54:0] sum;
  always_comb sum = s01 + s23;
  always_ff @(posedge clk) begin
    v5 <= v4 & ~rst; rm5 <= rm4; in5 <= in4; emax5 <= emax4;
    s5 <= sum[54]; z5 <= (sum == 55'sd0);
    mg5 <= sum[54] ? 54'(-sum) : 54'(sum);
  end

  // ---------------------------------------------------------------- R6: leading zeros
  logic        v6, rm6, s6, z6; logic [7:0] in6; logic signed [9:0] emax6;
  logic [53:0] mg6; logic [5:0] lz6;
  logic [5:0] lzc;
  always_comb begin
    lzc = 6'd54;
    for (int i = 0; i < 54; i++) if (mg5[i]) lzc = 6'(53 - i);
  end
  always_ff @(posedge clk) begin
    v6 <= v5 & ~rst; rm6 <= rm5; in6 <= in5; emax6 <= emax5; s6 <= s5; z6 <= z5;
    mg6 <= mg5; lz6 <= lzc;
  end

  // ---------------------------------------------------------------- R7: normalise
  logic        v7, rm7, s7, z7; logic [7:0] in7;
  logic [53:0] mag7; logic signed [9:0] ex7;
  always_ff @(posedge clk) begin
    v7 <= v6 & ~rst; rm7 <= rm6; in7 <= in6; s7 <= s6; z7 <= z6;
    mag7 <= mg6 << lz6;                                          // leading one at bit 53
    ex7  <= emax6 + 10'sd3 - $signed({4'd0, lz6});               // window bit 50 has the weight 2^(emax - 127)
  end

  // ---------------------------------------------------------------- R8: round and pack, special results
  logic [37:0] rp; logic [38:0] sr;
  always_comb begin
    rp = rnd_pack(s7, ex7, mag7[53:30], mag7[29], |mag7[28:0], rm7);
    sr = info_result(in7);
  end
  always_ff @(posedge clk) begin
    out_v <= v7 & ~rst;
    if (sr[38])   begin out_res <= sr[31:0]; out_flags <= sr[37:32]; end
    else if (z7)  begin out_res <= 32'd0;    out_flags <= 6'b000001; end            // exact cancellation: +0, inexact set
    else          begin out_res <= rp[31:0]; out_flags <= rp[37:32] | 6'b000001; end
  end
endmodule
