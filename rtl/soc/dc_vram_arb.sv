// dc_vram_arb: the video-memory port shared by the CPU side of the glue (c_*) and gpu_top (g_*). A request's address
// (beat address = byte offset bits 22:3) is in the view its v32 says: the 64-bit view, or the 32-bit view (two 4 MiB
// banks; a beat is two consecutive words of one bank). The arbiter passes the view on: the memory behind the external
// port owns the permutation (docs/soc.md 2.2). Both sides and the external port use sh4_top's channel protocol
// (docs/cpu.md 3.6): a read channel with one request outstanding and the data in order, a write channel of beats with
// bursts of four (or 16: a long write, *_wr_long, the TA's record).
//
//   Writes   a two-entry queue drives the external write channel from registers; a burst keeps the grant until its last
//            beat; otherwise the masters alternate (round robin per transaction).
//   Reads    one outstanding at the external port; a read is accepted only when the write queue is empty, and no write is
//            presented while a read request waits, so the external slave sees every access in the order the arbiter took
//            it (a read the GPU calls urgent also stops new write bursts); a write accepted in the same clock as a read goes after it (neither master asks for a read while an
//            older write of its own is still on its way here: dc_top takes a CPU read only with its write queue empty,
//            and the GPU's reads and writes are of different data). The response is registered and returned to the
//            master that asked.
module dc_vram_arb (
    input  logic        clk,
    input  logic        rst,
    // CPU side
    input  logic        c_rd_req,
    input  logic [23:3] c_rd_addr,
    input  logic        c_rd_burst,
    input  logic        c_rd_v32,
    output logic        c_rd_ready,
    output logic        c_rd_valid,
    input  logic        c_wr_req,
    input  logic [23:3] c_wr_addr,
    input  logic [63:0] c_wr_data,
    input  logic [7:0]  c_wr_be,
    input  logic        c_wr_burst,
    input  logic        c_wr_last,
    input  logic        c_wr_v32,
    input  logic        c_wr_long,          // the burst is 16 beats (dc_vmem's long write)
    output logic        c_wr_ready,
    // GPU
    input  logic        g_rd_req,
    input  logic [23:3] g_rd_addr,
    input  logic        g_rd_burst,
    input  logic        g_rd_v32,
    input  logic        g_rd_long,          // the GPU's read is 32 beats (the picture's read-out)
    input  logic        g_rd_urgent,        // the GPU's read is the video read-out running low: no new write burst is taken until it has gone
    output logic        g_rd_ready,
    output logic        g_rd_valid,
    input  logic        g_wr_req,
    input  logic [23:3] g_wr_addr,
    input  logic [63:0] g_wr_data,
    input  logic [7:0]  g_wr_be,
    input  logic        g_wr_burst,
    input  logic        g_wr_last,
    input  logic        g_wr_v32,
    input  logic        g_wr_long,
    output logic        g_wr_ready,
    // read data to both (valid says whose)
    output logic [63:0] rsp_data,
    output logic        rsp_last,
    // external video memory
    output logic [7:0]  dbg,                // observation: {write queue, read pending, read busy, burst lock, its owner, the read's owner}
    output logic        vram_rd_req,
    output logic [23:3] vram_rd_addr,
    output logic        vram_rd_burst,
    output logic        vram_rd_v32,
    output logic        vram_rd_long,
    input  logic        vram_rd_ready,
    input  logic        vram_rd_valid,
    input  logic [63:0] vram_rd_data,
    input  logic        vram_rd_last,
    output logic        vram_wr_req,
    output logic [23:3] vram_wr_addr,
    output logic [63:0] vram_wr_data,
    output logic [7:0]  vram_wr_be,
    output logic        vram_wr_burst,
    output logic        vram_wr_last,
    output logic        vram_wr_v32,
    output logic        vram_wr_long,
    input  logic        vram_wr_ready
);
    // ---------------------------------------------------------------- writes
    localparam int WE = 2 + 21 + 64 + 8 + 2;
    logic [WE-1:0] wq_h, wq_s;             // the head drives the external port; the second entry waits behind it
    logic [1:0]    wq_n;
    logic          wlock, wlock_g, wpref_g;
    logic          rq_v;
    // an urgent read of the GPU (the read-out of the frame buffer) waits for the queue to empty: with a render writing its tiles back the queue
    // never did, and the screen showed black lines. No new burst is accepted while it waits (the one in hand is finished: `wlock`).
    // The grace after an urgent read: the read-out's next request comes a few clocks after the end of the data of this one, and the writers took the
    // path in between (a burst of theirs, then the queue to drain again before the read could go): the read-out kept falling behind, the screen showed
    // black lines (the probe at the first late pixel: the queue full, the read-out urgent and waiting). While the read-out is urgent and for
    // URG_GRACE clocks after its last request no new write burst is taken; its long reads then go one behind the other.
    localparam int URG_GRACE = 48;
    logic [6:0] urg_hold;
    always_ff @(posedge clk) begin
        if (rst) urg_hold <= '0;
        else if (g_rd_req && g_rd_urgent) urg_hold <= 7'(URG_GRACE);
        else if (urg_hold != 7'd0) urg_hold <= urg_hold - 7'd1;
    end
    wire  urg_rd = ((g_rd_req && g_rd_urgent) || urg_hold != 7'd0) && !wlock;
    wire  full  = wq_n == 2'd2;
    wire  wstop = full || urg_rd;
    wire  sel_g = wlock ? wlock_g : (g_wr_req && (!c_wr_req || wpref_g));
    wire  w_acc = !wstop && (sel_g ? g_wr_req : c_wr_req);
    assign c_wr_ready = !wstop && !sel_g;
    assign g_wr_ready = !wstop &&  sel_g;
    wire [WE-1:0] w_in = sel_g ? {g_wr_long, g_wr_v32, g_wr_addr, g_wr_data, g_wr_be, g_wr_burst, g_wr_last}
                               : {c_wr_long, c_wr_v32, c_wr_addr, c_wr_data, c_wr_be, c_wr_burst, c_wr_last};
    wire w_in_burst = w_in[1], w_in_last = w_in[0];
    assign {vram_wr_long, vram_wr_v32, vram_wr_addr, vram_wr_data, vram_wr_be, vram_wr_burst, vram_wr_last} = wq_h;
    assign vram_wr_req = wq_n != 2'd0 && !rq_v;
    wire  w_pop = vram_wr_req && vram_wr_ready;
    always_ff @(posedge clk) begin
        if (!full) wq_s <= w_in;
        if (w_pop || wq_n == 2'd0) wq_h <= full ? wq_s : w_in;
        if (rst) begin wq_n <= '0; wlock <= 1'b0; wpref_g <= 1'b0; end
        else begin
            if (w_acc) begin
                if (w_in_burst && !w_in_last) begin wlock <= 1'b1; wlock_g <= sel_g; end
                if (w_in_last) begin wlock <= 1'b0; wpref_g <= ~sel_g; end
            end
            wq_n <= wq_n + (w_acc ? 2'd1 : 2'd0) - (w_pop ? 2'd1 : 2'd0);
        end
    end

    // ---------------------------------------------------------------- reads
    logic        rbusy, r_g, rpref_g, rsp_v, rsp_g;
    // (from registers only: gpu_top's texel cache uses its ready late in the clock. A write accepted in the same clock
    // is queued behind the read: it is not presented while the read request waits)
    // (and no write burst half way: the memory behind collects a burst's beats before it takes a read, and a write is not presented
    //  while a read request waits -- a read accepted between two beats of a burst, with the queue empty for the moment, was a deadlock
    //  of the board: the burst's next beat could not go to the memory, the read could not either)
    wire  rd_free = !rq_v && !rbusy && wq_n == 2'd0 && !wlock;
    wire  rsel_g  = g_rd_req && (!c_rd_req || rpref_g);
    assign c_rd_ready = rd_free && !rsel_g;
    assign g_rd_ready = rd_free &&  rsel_g;
    wire  r_acc = rd_free && (c_rd_req || g_rd_req);
    assign vram_rd_req = rq_v;
    assign dbg = {wq_n, rq_v, rbusy, wlock, wlock_g, r_g, 1'b0};
    always_ff @(posedge clk) begin
        rsp_v <= vram_rd_valid; rsp_data <= vram_rd_data; rsp_last <= vram_rd_last; rsp_g <= r_g;
        if (rst) begin rq_v <= 1'b0; rbusy <= 1'b0; rpref_g <= 1'b0; rsp_v <= 1'b0; end
        else begin
            if (r_acc) begin
                rq_v <= 1'b1; r_g <= rsel_g; rpref_g <= ~rsel_g;
                vram_rd_addr <= rsel_g ? g_rd_addr : c_rd_addr; vram_rd_burst <= rsel_g ? g_rd_burst : c_rd_burst;
                vram_rd_v32  <= rsel_g ? g_rd_v32 : c_rd_v32;
                vram_rd_long <= rsel_g && g_rd_long;
            end
            if (rq_v && vram_rd_ready) begin rq_v <= 1'b0; rbusy <= 1'b1; end
            if (vram_rd_valid && vram_rd_last) rbusy <= 1'b0;
        end
    end
    assign c_rd_valid = rsp_v && !rsp_g;
    assign g_rd_valid = rsp_v &&  rsp_g;
endmodule
