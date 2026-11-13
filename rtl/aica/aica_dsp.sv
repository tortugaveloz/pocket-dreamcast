// aica_dsp.sv : the AICA's effects DSP. A program of 128 steps runs once a sample; each step multiplies, adds, and
// may read or write the delay memory in the sound RAM, a work memory, an input register or an effect output.
//
// A step takes 16 clocks (128 a sample at 44.1 kHz is one every 17.7 clocks of 100 MHz), so nothing here is fast:
//   phase 0   the step's instruction and coefficient are read
//   phase 1   the work memory, the input and the memory address it names are read; the accumulator of the step
//             before, shifted, is taken
//   phase 2   an input register is written from the memory word of two steps ago; the multiplier's inputs are
//             taken, and the memory's address inside the ring
//   phase 3   the product is taken, and the address with the ring's base
//   phase 4   the request of the step before has been answered (the step waits here for it, which costs nothing when it
//             came within 15 clocks of its request); this step's read or write is put in the request registers
//   phase 15  everything else changes at once: accumulator, latches, work memory, effect output
// After the 128 steps one more clears the sends
// that were read. The three multipliers (the step's, and the two that convert the memory's floating point by
// multiplying by a power of two) are DSP blocks; program, coefficients, addresses, work memory, inputs, sends and
// outputs are block RAMs. docs/aica.md 5.
module aica_dsp (
    input  logic        clk,
    input  logic        rst,
    input  logic        tick,                   // one clock a sample
    // writes of the register map from 0x3000 on (program, coefficients, addresses; the rest is not kept here)
    input  logic        dsp_we,
    input  logic [1:0]  be,
    input  logic [14:2] addr,
    input  logic [15:0] wdata,
    input  logic [1:0]  rbl,                    // the delay memory's size and place (0x2804)
    input  logic [9:0]  rbp,
    // the channels' sends: mix_sel steady from the clock before mix_we, three clocks or more between two
    input  logic        mix_we,
    input  logic [3:0]  mix_sel,
    input  logic [20:0] mix_val,
    // the sound RAM, in words: the request stays until the answer
    output logic        mem_req,
    output logic        mem_we,
    output logic [19:0] mem_addr,
    output logic [15:0] mem_wdata,
    input  logic        mem_ack,
    input  logic [15:0] mem_rdata,
    // the effect outputs, for the mixer
    input  logic [3:0]  ef_addr,
    output logic [15:0] ef_data,
    output logic        run                     // the sample's steps are being done
);
    logic [7:0]  step;                          // 0-127 the program, 128 the clearing of the sends read
    logic [3:0]  ph;
    logic        rp;                            // the sends' page being read; the channels sum into the other
    logic [15:0] mdec;
    logic        rq_v, rq_we;                   // the request to the sound RAM: kept in registers of its own until its answer
    logic [19:0] rq_addr;
    logic [15:0] rq_wdata;
    wire         prog = run && !step[7];
    wire         last = ph == 4'd15;
    wire         hold = prog && ph == 4'd4 && rq_v && !mem_ack;      // a step waits at phase 4 for the answer of the step before
    wire         fin  = prog && last;

    // ---- what the CPUs write
    wire        w_coef = dsp_we && addr[14:9] == 6'b011000;
    wire        w_madr = dsp_we && addr[14:8] == 7'b0110010;
    wire        w_mpro = dsp_we && addr[14:12] == 3'b011 && (addr[11] ^ addr[10]);
    wire [6:0]  w_step = {addr[11], addr[9:4]};
    wire [3:0]  w_be   = addr[2] ? {2'b00, be} : {be, 2'b00};
    logic [31:0] ih, il;
    logic [15:0] cq, mq;
    aica_bram4 #(7) u_ph (.clk, .re(ph == 4'd0), .ra(step[6:0]), .q(ih), .be(w_mpro && !addr[3] ? w_be : 4'd0), .wa(w_step),
                          .d({wdata, wdata}));
    aica_bram4 #(7) u_pl (.clk, .re(ph == 4'd0), .ra(step[6:0]), .q(il), .be(w_mpro && addr[3] ? w_be : 4'd0), .wa(w_step),
                          .d({wdata, wdata}));
    aica_bram2 #(7) u_cf (.clk, .re(ph == 4'd0), .ra(step[6:0]), .q(cq), .be(w_coef ? be : 2'd0), .wa(addr[8:2]), .d(wdata));

    wire [6:0] TRA  = ih[31:25];
    wire       TWT  = ih[24];
    wire [6:0] TWA  = ih[23:17];
    wire       XSEL = ih[15];
    wire [1:0] YSEL = ih[14:13];
    wire [5:0] IRA  = ih[12:7];
    wire       IWT  = ih[6];
    wire [4:0] IWA  = ih[5:1];
    wire       TABLE = il[31], MWT = il[30], MRD = il[29], EWT = il[28];
    wire [3:0] EWA  = il[27:24];
    wire       ADRL = il[23], FRCL = il[22];
    wire [1:0] SHFT = il[21:20];
    wire       YRL  = il[19], NEGB = il[18], ZERO = il[17], BSEL = il[16], NOFL = il[15];
    wire [5:0] MASA = il[14:9];
    wire       ADREB = il[8], NXADR = il[7];

    aica_bram2 #(6) u_ma (.clk, .re(ph == 4'd1), .ra(MASA), .q(mq), .be(w_madr ? be : 2'd0), .wa(addr[7:2]), .d(wdata));

    // ---- the state the program sees
    logic signed [25:0] acc;
    logic [23:4]  yreg;                         // the low four bits are never used
    logic [12:0]  frc;
    logic [11:0]  adrs;
    logic [15:0]  m0, mv;                       // the word last read, and the one an input write sees (two steps on)
    logic         nf1, nf2;                     // NOFL of the step before, and of the one before that

    // the accumulator of the step before, shifted and cut or stopped at 24 bits
    wire [26:0] a2  = SHFT[1] ^ SHFT[0] ? {acc, 1'b0} : {acc[25], acc};
    wire        ovf = !SHFT[1] && a2[26:23] != 4'b0000 && a2[26:23] != 4'b1111;
    wire [23:0] sh  = ovf ? {a2[26], {23{~a2[26]}}} : a2[23:0];
    logic [23:0] shr;                           // taken in phase 1: the step's SHIFTED

    // ---- work memory, input registers, sends
    logic [23:0] tq, memq;
    logic [19:0] mixa, mixq;
    logic [23:0] cv;                            // the memory word of two steps ago as 24 bits
    aica_bram #(7, 24) u_temp (.clk, .re(ph == 4'd1), .ra(TRA + mdec[6:0]), .q(tq), .we(fin && TWT), .wa(TWA + mdec[6:0]), .d(shr));
    aica_bram #(5, 24) u_mems (.clk, .re(ph == 4'd1), .ra(IRA[4:0]), .q(memq), .we(prog && ph == 4'd2 && IWT), .wa(IWA), .d(cv));
    wire [21:0] msum = {{2{mixa[19]}}, mixa} + {mix_val[20], mix_val};
    wire        movf = msum[21:19] != 3'b000 && msum[21:19] != 3'b111;
    aica_mixram u_mix (.clk, .aa({~rp, mix_sel}), .aq(mixa), .awe(mix_we), .ad(movf ? {msum[21], {19{~msum[21]}}} : msum[19:0]),
                       .ba({rp, step[7] ? ph : IRA[3:0]}), .bq(mixq), .bclr(run && step[7]));
    aica_bram #(4, 16) u_ef (.clk, .re(1'b1), .ra(ef_addr), .q(ef_data), .we(fin && EWT), .wa(EWA), .d(shr[23:8]));

    wire [23:0] inputs = !IRA[5] ? memq : !IRA[4] ? {mixq, 4'd0} : 24'd0;

    // ---- the step's multiplier and adder
    logic signed [23:0] xr;
    logic signed [12:0] yr;
    logic signed [36:0] pr;
    wire [12:0] ysel = YSEL == 2'd0 ? frc : YSEL == 2'd1 ? cq[15:3] : YSEL == 2'd2 ? yreg[23:11] : {1'b0, yreg[15:4]};
    always_ff @(posedge clk) begin
        if (ph == 4'd1) shr <= sh;
        if (ph == 4'd2) begin xr <= XSEL ? inputs : tq; yr <= ysel; end
        if (ph == 4'd3) pr <= xr * yr;
    end
    wire        neg = NEGB && !ZERO;
    wire [25:0] b   = ZERO ? 26'd0 : BSEL ? acc : {{2{tq[23]}}, tq};
    wire [25:0] sum = {pr[36], pr[36:12]} + (b ^ {26{neg}}) + {25'd0, neg};

    // ---- the memory's floating point, by two multipliers: a word read times 2^(11 - exponent), the value to write
    //      times 2^(its spare sign bits). NOFL: the word eight places up, the value eight places down
    wire        den = mv[14] && mv[13];                                             // exponents 12-15: no hidden bit
    wire signed [15:0] ra = nf2 ? mv : {{4{mv[15]}}, den ? mv[15] : ~mv[15], mv[10:0]};
    wire [3:0]  rsh = nf2 ? 4'd8 : den ? 4'd0 : 4'd11 - mv[14:11];
    wire signed [12:0] rsc = 13'd1 << rsh;
    logic [28:0] rprod;
    assign rprod = ra * rsc;
    always_ff @(posedge clk) cv <= rprod[23:0];

    logic [11:0] df;                                                                // sign bits that differ, from the top
    logic [3:0]  ex;
    logic [11:0] oh;
    always_comb begin
        for (int i = 0; i < 12; i++) df[i] = shr[23 - i] ^ shr[22 - i];
        ex = 4'd12; oh = 12'h800;
        for (int i = 11; i >= 0; i--) if (df[i]) begin ex = i[3:0]; oh = 12'd1 << i; end
    end
    wire signed [12:0] wsc = NOFL ? 13'd8 : {1'b0, oh};
    logic signed [36:0] wprod;
    logic [15:0] wpr;
    assign wprod = $signed(shr) * wsc;
    always_ff @(posedge clk) wpr <= wprod[26:11];

    // ---- the memory address: MADRS + ring count + address register + 1, inside the ring, from the ring's base
    wire [15:0] a0 = mq + (TABLE ? 16'd0 : mdec) + (ADREB ? {4'd0, adrs} : 16'd0) + {15'd0, NXADR};
    wire [2:0]  rm = TABLE ? 3'b111 : {&rbl, rbl[1], |rbl};
    logic [19:0] mar;                           // in two clocks: the sum, then the ring's size and base
    wire [9:0]  mah = rbp + {4'd0, mar[15:13] & rm, mar[12:10]};
    assign mem_req   = rq_v;
    assign mem_we    = rq_we;
    assign mem_addr  = rq_addr;
    assign mem_wdata = rq_wdata;
    wire [15:0] m0_now = rq_v && mem_ack && !rq_we ? mem_rdata : m0;          // the word of the step before, as of this clock

    always_ff @(posedge clk) begin
        if (rst) begin
            run <= 1'b0; step <= '0; ph <= '0; rp <= 1'b0; mdec <= '0; rq_v <= 1'b0;
            acc <= '0; yreg <= '0; frc <= '0; adrs <= '0; m0 <= '0; mv <= '0; nf1 <= 1'b0; nf2 <= 1'b0;
        end else begin
            if (tick) begin run <= 1'b1; step <= '0; ph <= '0; rp <= ~rp; end
            else if (run && !hold) begin
                ph <= ph + 4'd1;
                if (last) begin
                    step <= step + 8'd1;
                    if (step[7]) begin run <= 1'b0; mdec <= mdec - 16'd1; end
                end
            end
            if (prog && ph == 4'd2) mar[15:0] <= a0;
            if (prog && ph == 4'd3) mar[19:10] <= mah;
            if (rq_v && mem_ack) begin rq_v <= 1'b0; if (!rq_we) m0 <= mem_rdata; end
            // phase 4: the step before has been answered (the step waited for it): its word moves on, this step's request goes out
            if (prog && ph == 4'd4 && !hold) begin
                mv <= m0_now;
                if (MRD || MWT) begin rq_v <= 1'b1; rq_we <= MWT; rq_addr <= mar; rq_wdata <= NOFL ? wpr : {shr[23], ex, wpr[10:0]}; end
            end
            if (fin) begin
                acc <= sum;
                if (YRL) yreg <= inputs[23:4];
                if (FRCL) frc <= SHFT == 2'd3 ? {1'b0, shr[11:0]} : shr[23:11];
                if (ADRL) adrs <= SHFT == 2'd3 ? {{4{inputs[23]}}, inputs[23:16]} : shr[23:12];
                nf1 <= NOFL; nf2 <= nf1;
            end
        end
    end
endmodule
