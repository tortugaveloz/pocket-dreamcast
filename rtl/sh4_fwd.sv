// Operand forwarding: picks the youngest in-flight value for a physical register.
// Sources, youngest first: M-stage ports 1,0, S-stage ports 1,0, then the register-file value.
module sh4_fwd
  import sh4_pkg::*;
(
  input  logic [4:0]  idx,
  input  logic [31:0] rfv,
  input  port_t       m0, m1, s0, s1,
  output logic [31:0] q
);
  always_comb begin
    q = rfv;
    if      (s0.en && s0.idx == idx) q = s0.data;
    if      (s1.en && s1.idx == idx) q = s1.data;
    if      (m0.en && !m0.ld && m0.idx == idx) q = m0.data;
    if      (m1.en && !m1.ld && m1.idx == idx) q = m1.data;
  end
endmodule

// Same, for the D-stage bypass of the register file read (S stage only).
module sh4_byp
  import sh4_pkg::*;
(
  input  logic [4:0]  idx,
  input  logic [31:0] rfv,
  input  port_t       s0, s1,
  output logic [31:0] q
);
  always_comb begin
    q = rfv;
    if (s0.en && s0.idx == idx) q = s0.data;
    if (s1.en && s1.idx == idx) q = s1.data;
  end
endmodule
