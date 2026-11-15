// dc_hstore.sv : Holly's registers that keep what is written and read it back (and have no function here yet): the system
// block's DMA and configuration registers the boot code programs (0x005F6800-0x005F6BFF outside dc_sb's, 0x005F6D00-0x005F6FFF,
// 0x005F7800-0x005F7FFF: G2 and the DMA channels). 16 pages of 256 bytes in four byte-wide RAMs; the word is returned a clock
// after the strobe (the bus takes it then). A page that is not one of them reads 0.
//   0x5F68 0x5F69 0x5F6A 0x5F6B 0x5F6D 0x5F6E 0x5F6F 0x5F74  and  0x5F78 ... 0x5F7F
`default_nettype none
module dc_hstore (
    input  logic        clk,
    input  logic        p_sel,
    input  logic        p_we,
    input  logic [15:2] p_addr,                 // 0x5F6800 - 0x5F7FFF: bits 15:2 of the address, a write's
    input  logic [15:2] p_raddr,                // a read's
    input  logic [3:0]  p_be,
    input  logic [31:0] p_wdata,
    output logic [31:0] p_rdata
);
    // page index: 0x5F68..6B -> 0..3, 0x5F6D..6F -> 4..6, 0x5F78..7F -> 8..15
    wire [7:0] hi = p_raddr[15:8], whi = p_addr[15:8];
    logic [3:0] pg, wpg; logic ok, wok;
    function automatic logic [4:0] page(input logic [7:0] h);        // {ok, page}
        case (h)
            8'h68: page = {1'b1, 4'd0};  8'h69: page = {1'b1, 4'd1};  8'h6A: page = {1'b1, 4'd2};  8'h6B: page = {1'b1, 4'd3};
            8'h6D: page = {1'b1, 4'd4};  8'h6E: page = {1'b1, 4'd5};  8'h6F: page = {1'b1, 4'd6};  8'h74: page = {1'b1, 4'd7};
            8'h78: page = {1'b1, 4'd8};  8'h79: page = {1'b1, 4'd9};  8'h7A: page = {1'b1, 4'd10}; 8'h7B: page = {1'b1, 4'd11};
            8'h7C: page = {1'b1, 4'd12}; 8'h7D: page = {1'b1, 4'd13}; 8'h7E: page = {1'b1, 4'd14}; 8'h7F: page = {1'b1, 4'd15};
            default: page = 5'd0;
        endcase
    endfunction
    assign {wok, wpg} = page(whi);
    always_comb begin
        ok = 1'b1; pg = 4'd0;
        case (hi)
            8'h68: pg = 4'd0;  8'h69: pg = 4'd1;  8'h6A: pg = 4'd2;  8'h6B: pg = 4'd3;
            8'h6D: pg = 4'd4;  8'h6E: pg = 4'd5;  8'h6F: pg = 4'd6;  8'h74: pg = 4'd7;
            8'h78: pg = 4'd8;  8'h79: pg = 4'd9;  8'h7A: pg = 4'd10; 8'h7B: pg = 4'd11;
            8'h7C: pg = 4'd12; 8'h7D: pg = 4'd13; 8'h7E: pg = 4'd14; 8'h7F: pg = 4'd15;
            default: ok = 1'b0;
        endcase
    end
    wire [9:0] ix = {pg, p_raddr[7:2]}, wix = {wpg, p_addr[7:2]};
    (* ramstyle = "M10K" *) logic [7:0] h0 [1024];
    (* ramstyle = "M10K" *) logic [7:0] h1 [1024];
    (* ramstyle = "M10K" *) logic [7:0] h2 [1024];
    (* ramstyle = "M10K" *) logic [7:0] h3 [1024];
    logic [31:0] q; logic okq;
    wire wr = p_sel && p_we && wok;
    always_ff @(posedge clk) begin
        if (wr && p_be[0]) h0[wix] <= p_wdata[7:0];
        if (wr && p_be[1]) h1[wix] <= p_wdata[15:8];
        if (wr && p_be[2]) h2[wix] <= p_wdata[23:16];
        if (wr && p_be[3]) h3[wix] <= p_wdata[31:24];
        q <= {h3[ix], h2[ix], h1[ix], h0[ix]};
        okq <= ok;
    end
    // Read-only registers with a value at reset (they cannot be written, and the RAM would read 0): the game reads SB_SBREV at start and leaves for
    // the BIOS when it is below 10 (found on the Pocket: the console jumped to the game's exit pointer, 0x8C000000, and slept)
    logic [7:0] hi_q; logic [5:0] lo_q;
    always_ff @(posedge clk) begin hi_q <= hi; lo_q <= p_raddr[7:2]; end
    wire sbrev = hi_q == 8'h68 && lo_q == 6'h27;            // 0x005F689C SB_SBREV: system bus revision, 0x0B
    wire g2id  = hi_q == 8'h78 && lo_q == 6'h20;            // 0x005F7880 SB_G2ID: G2 bus version, 0x12
    assign p_rdata = sbrev ? 32'h0000_000B : g2id ? 32'h0000_0012 : okq ? q : 32'd0;
endmodule
`default_nettype wire
