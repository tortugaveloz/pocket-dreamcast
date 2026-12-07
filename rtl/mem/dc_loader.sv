// dc_loader.sv : the APF bridge's writes (32-bit words at clk_74a, the data slots' contents) into dc_sys's loader port
// (64-bit beats at the system clock). A dual-clock FIFO (afifo.sv, from MIRLO64) crosses the clocks; every word goes out
// as a beat of its own with the byte enables of its half (the SDRAM's byte masks do the rest). A word's place:
// bridge_addr[27:25] = 0 selects the loader's window; bit 24 = 0 the aux space (the boot ROM image at 0, the flash image at
// 0x200000), 1 the main RAM; bits 23:2 the word. `idle` says nothing is left to write (the CPU is held until then).
// The FIFO has 1024 words and no full check: the bridge cannot be stopped, and the controller takes a word in about five
// clocks of 100 MHz against the bridge's one in eight or more of 74.25 MHz. (A disc command brings up to 64 sectors, 37,632 words, at the
// bridge's pace: the loader is the lowest master of the SDRAM's second client, and it has to keep up with what the console does meanwhile.)
`default_nettype none
module dc_loader (
    input  wire         clk_74a,
    input  wire         clk,
    input  wire         rst,                    // clk
    input  wire         bridge_wr,
    input  wire  [31:0] bridge_addr,
    input  wire  [31:0] bridge_wr_data,
    output logic        ld_req,
    output logic        ld_main,
    output logic [23:3] ld_addr,
    output logic [63:0] ld_data,
    output logic [7:0]  ld_be,
    input  wire         ld_ready,
    output wire         idle,
    // a runtime disc patch (dc_discfeed, clk): the aux space's word pt_word, when it comes with the value pt_old, is written as pt_new
    input  wire         pt_on,
    input  wire  [23:2] pt_word,
    input  wire  [31:0] pt_old,
    input  wire  [31:0] pt_new,
    // words written for the bridge (dc_discfeed's information block made from a track table, clk_74a): an aux-space word, one a clock at most
    input  wire         gen_wr,
    input  wire  [23:2] gen_word,
    input  wire  [31:0] gen_data
);
    logic prev_wr;
    always_ff @(posedge clk_74a) prev_wr <= bridge_wr;
    wire         b_en = bridge_wr && !prev_wr && bridge_addr[31:25] == 7'd0;
    wire         w_en = b_en || gen_wr;
    logic [10:0] w_level;
    logic [54:0] q;
    logic        empty;
    wire         r_en = !empty && (!ld_req || ld_ready);
    // the patch is applied on the bridge's side (74 MHz, a long clock): pt_* are the system clock's but hold still while a disc command's words come
    wire         pmatch = pt_on && !bridge_addr[24] && bridge_addr[23:2] == pt_word && bridge_wr_data == pt_old;
    wire  [31:0] w_word = pmatch ? pt_new : bridge_wr_data;
    wire  [54:0] w_data = b_en ? {bridge_addr[24], bridge_addr[23:2], w_word} : {1'b0, gen_word, gen_data};
    afifo #(.W(55), .AW(10)) u_fifo (.wclk(clk_74a), .wrst(1'b0), .w_en, .w_data, .w_level,
                                    .rclk(clk), .rrst(rst), .r_en, .r_data(q), .r_empty(empty));
    always_ff @(posedge clk) begin
        if (ld_req && ld_ready) ld_req <= 1'b0;
        if (r_en) begin
            ld_req  <= 1'b1;
            ld_main <= q[54];
            ld_addr <= q[53:33];                 // word address bits 23:3
            ld_data <= {q[31:0], q[31:0]};
            ld_be   <= q[32] ? 8'hF0 : 8'h0F;    // address bit 2
        end
        if (rst) ld_req <= 1'b0;
    end
    assign idle = empty && !ld_req;
endmodule
`default_nettype wire
