// discfeed_top.sv : dc_discfeed with a model of the bridge's target command (core_bridge_cmd: the request is a rising edge, `done` low from the
// command's start to its end and high until the next one) for tb_discfeed.cpp.
module synch_3 #(parameter WIDTH = 1) (input wire [WIDTH-1:0] i, output reg [WIDTH-1:0] o, input wire clk, output wire rise, output wire fall);
    reg [WIDTH-1:0] a, b;
    always @(posedge clk) begin a <= i; b <= a; o <= b; end
    assign rise = 1'b0, fall = 1'b0;
endmodule
module discfeed_top (
    input  wire clk, input wire clk_74a, input wire rst,
    input  wire disc_req, input wire [23:0] disc_fad, input wire [6:0] disc_cnt,
    output wire disc_done, output wire disc_present,
    input  wire info_tgl,
    input  wire [31:0] rnd,                  // random bits for the model's delays and errors
    input  wire        errs,
    input  wire        br_wr, input wire [31:0] br_addr, input wire [31:0] br_data,     // (clk_74a) the bridge's writes (the track table)
    output wire        gen_wr, output wire [23:2] gen_word, output wire [31:0] gen_data,
    output reg         c_valid,              // (clk_74a) a command was issued: its fields
    output reg  [31:0] nfail,
    output reg  [15:0] c_id, output reg [31:0] c_off, output reg [31:0] c_addr, output reg [31:0] c_len,
    output reg         c_pt_on, output reg [31:0] c_pt_addr, output reg [31:0] c_pt_new
);
    wire        t_read; wire [15:0] t_id; wire [31:0] t_off, t_addr, t_len;
    reg         t_done = 1'b0; reg [2:0] t_err = 3'd0;
    reg         ld_idle = 1'b1;
    dc_discfeed u_f (.clk, .rst, .clk_74a, .disc_req, .disc_fad, .disc_cnt, .disc_done, .disc_present, .ld_idle, .info_tgl,
                     .t_read, .t_id, .t_off, .t_addr, .t_len, .t_done, .t_err, .br_wr, .br_addr, .br_data, .gen_wr, .gen_word, .gen_data, .pt_on, .pt_word, .pt_old(), .pt_new, .dbg());
    wire pt_on; wire [23:2] pt_word; wire [31:0] pt_new;
    // the bridge model
    reg         rd1 = 1'b0, queued = 1'b0, busy = 1'b0;
    reg  [9:0]  cnt = '0;
    reg         will_err = 1'b0;
    initial nfail = 32'd0;
    always @(posedge clk_74a) begin
        rd1 <= t_read; c_valid <= 1'b0;
        if (t_read && !rd1) queued <= 1'b1;
        if (queued && !busy) begin
            queued <= 1'b0; busy <= 1'b1; cnt <= 10'd20 + {2'b0, rnd[7:0]}; will_err <= errs && rnd[12:8] == 5'd0;
            c_valid <= 1'b1; c_pt_on <= pt_on; c_pt_addr <= {8'd0, pt_word, 2'b00}; c_pt_new <= pt_new; c_id <= t_id; c_off <= t_off; c_addr <= t_addr; c_len <= t_len;
            t_done <= 1'b0; t_err <= 3'd0;
        end
        if (busy) begin
            cnt <= cnt - 10'd1;
            if (cnt == 10'd1) begin busy <= 1'b0; t_done <= 1'b1; t_err <= will_err ? 3'd2 : 3'd0; if (will_err) nfail <= nfail + 32'd1; end
        end
    end
    // the loader: not idle for a while after a command ends
    reg [4:0] ldc = '0; reg done_s1 = 0, done_s2 = 0;
    always @(posedge clk) begin
        done_s1 <= t_done; done_s2 <= done_s1;
        if (done_s1 && !done_s2) ldc <= 5'd25;
        else if (ldc != 0) ldc <= ldc - 5'd1;
        ld_idle <= ldc == 0;
    end
endmodule
