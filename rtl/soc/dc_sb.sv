// dc_sb: the part of Holly's system block that the combined design needs (docs/soc.md 2.3): the interrupt status and
// mask registers that drive the SH-4's IRL inputs at levels 6, 4 and 2, and the two texture-path mode registers.
//
//   0x005F6900 SB_ISTNRM   normal events; a 1 written clears the bit; bit 30 = some ISTEXT bit, bit 31 = some ISTERR bit
//   0x005F6904 SB_ISTEXT   external lines (GD-ROM 0, AICA 1, modem 2, expansion 3): levels, read only (cleared at the source)
//   0x005F6908 SB_ISTERR   error events; a 1 written clears the bit
//   0x005F6910/14/18       SB_IML2NRM / IML2EXT / IML2ERR   masks for IRL level 2
//   0x005F6920/24/28       SB_IML4NRM / IML4EXT / IML4ERR   masks for IRL level 4
//   0x005F6930/34/38       SB_IML6NRM / IML6EXT / IML6ERR   masks for IRL level 6
//   0x005F6884 SB_LMMODE0, 0x005F6888 SB_LMMODE1: bit 0 = the texture path at 0x11000000 / 0x13000000 uses the 32-bit view
//   (0x005F6880 SB_TFREM and 0x005F688C SB_FFST share their 8-byte words and read 0: the TA and its FIFO do not exist yet.)
//
// Addresses: word offset o = byte offset bits 7:2 inside the 0x005F6800 page (pg = 0) or the 0x005F6900 page (pg = 1).
module dc_sb (
    input  logic        clk,
    input  logic        rst,
    input  logic        we,
    input  logic        w_pg,
    input  logic [5:0]  w_o,
    input  logic [31:0] w_data,
    input  logic        r_pg,
    input  logic [5:1]  r_o,            // the 8-byte word read: both 32-bit registers of it are returned
    output logic [63:0] r_data,
    // events (one-clock pulses) and lines
    input  logic [21:0] ev_nrm,
    input  logic [3:0]  lv_ext,
    input  logic [31:0] ev_err,
    // to the CPU: highest level pending (0 = none), registered
    output logic        irl_req,
    output logic [3:0]  irl_lvl,
    output logic [11:0] irl_code,
    output logic [1:0]  lmmode,
    output logic [21:0] dbg_istnrm,             // the normal interrupt status (a debug overlay's)
    output logic [73:0] dbg_ic,                 // {the three normal masks (level 2, 4, 6), the external status, the level the CPU sees}
    output logic [63:0] dbg_cn                  // macro DBG_AUDPC: 16-bit counts: V-blank-in events, writes clearing its bit, H-blank events, writes to ISTNRM
);
    assign dbg_istnrm = istnrm;
`ifdef DBG_AUDPC
    logic [15:0] cn_vb = '0, cn_vbc = '0, cn_hb = '0, cn_w = '0;
    always_ff @(posedge clk) begin
        if (ev_nrm[3]) cn_vb <= cn_vb + 16'd1;
        if (ev_nrm[5]) cn_hb <= cn_hb + 16'd1;
        if (we && w_pg && w_o == 6'h00) begin cn_w <= cn_w + 16'd1; if (w_data[3]) cn_vbc <= cn_vbc + 16'd1; end
    end
    assign dbg_cn = {cn_vb, cn_vbc, cn_hb, cn_w};
`else
    assign dbg_cn = '0;
`endif
    assign dbg_ic = {m_nrm[0], m_nrm[1], m_nrm[2], istext, irl_lvl};
    logic [21:0] istnrm;
    logic [31:0] isterr;
    logic [3:0]  istext;
    logic [21:0] m_nrm [3];             // [0] level 2, [1] level 4, [2] level 6
    logic [3:0]  m_ext [3];
    logic [31:0] m_err [3];
    wire  [31:0] nrm_rd = {|isterr, |istext, 8'd0, istnrm};

    always_ff @(posedge clk) begin
        istext <= lv_ext;
        if (rst) begin
            istnrm <= '0; isterr <= '0; lmmode <= '0;
            for (int l = 0; l < 3; l++) begin m_nrm[l] <= '0; m_ext[l] <= '0; m_err[l] <= '0; end
        end else begin
            // a new event in the same clock as a clear of its bit is kept
            istnrm <= (istnrm & ~((we && w_pg && w_o == 6'h00) ? w_data[21:0] : 22'd0)) | ev_nrm;
            isterr <= (isterr & ~((we && w_pg && w_o == 6'h02) ? w_data : 32'd0)) | ev_err;
            if (we && w_pg) for (int l = 0; l < 3; l++) begin
                if (w_o == 6'h04 + 6'(4 * l)) m_nrm[l] <= w_data[21:0];
                if (w_o == 6'h05 + 6'(4 * l)) m_ext[l] <= w_data[3:0];
                if (w_o == 6'h06 + 6'(4 * l)) m_err[l] <= w_data;
            end
            if (we && !w_pg && w_o == 6'h21) lmmode[0] <= w_data[0];
            if (we && !w_pg && w_o == 6'h22) lmmode[1] <= w_data[0];
        end
    end

    // read: the 8-byte word {register o+1, register o}
    function automatic logic [31:0] rreg(input logic pg, input logic [5:0] o);
        rreg = 32'd0;
        if (pg) case (o)
            6'h00: rreg = nrm_rd;
            6'h01: rreg = {28'd0, istext};
            6'h02: rreg = isterr;
            6'h04: rreg = {10'd0, m_nrm[0]};  6'h05: rreg = {28'd0, m_ext[0]};  6'h06: rreg = m_err[0];
            6'h08: rreg = {10'd0, m_nrm[1]};  6'h09: rreg = {28'd0, m_ext[1]};  6'h0A: rreg = m_err[1];
            6'h0C: rreg = {10'd0, m_nrm[2]};  6'h0D: rreg = {28'd0, m_ext[2]};  6'h0E: rreg = m_err[2];
            default: ;
        endcase else case (o)
            6'h21: rreg = {31'd0, lmmode[0]};
            6'h22: rreg = {31'd0, lmmode[1]};
            default: ;
        endcase
    endfunction
    assign r_data = {rreg(r_pg, {r_o, 1'b1}), rreg(r_pg, {r_o, 1'b0})};

    // IRL: a level is pending when a status bit is set under its mask; the highest one is presented
    logic [2:0] pend;
    always_comb for (int l = 0; l < 3; l++) pend[l] = |(istnrm & m_nrm[l]) | |(istext & m_ext[l]) | |(isterr & m_err[l]);
    always_ff @(posedge clk) begin
        if (rst) begin irl_req <= 1'b0; irl_lvl <= 4'd0; irl_code <= 12'd0; end
        else begin
            irl_req  <= |pend;
            irl_lvl  <= pend[2] ? 4'd6 : pend[1] ? 4'd4 : pend[0] ? 4'd2 : 4'd0;
            // SH7750 IRL interrupts: INTEVT = 0x200 + 0x20 x (15 - level)
            irl_code <= pend[2] ? 12'h320 : pend[1] ? 12'h360 : 12'h3A0;
        end
    end
endmodule
