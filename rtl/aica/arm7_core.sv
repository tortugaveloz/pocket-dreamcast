// arm7_core: the AICA's sound CPU. ARM7DI class: ARM architecture version 3 in its 32-bit program and data
// configuration (no Thumb, no long multiplies, no halfword loads), little endian. docs/aica.md section 2.
//
// Multi-cycle, built for area: one instruction at a time through a small state machine, one ALU (an adder and the
// logic operations) whose controls are registers, one shifter (one place a clock), the registers of every mode in
// two copies of a block RAM (two read ports). 4 to 6 clocks of 100 MHz an instruction, and one more for each place of a shift.
//
// Memory port: `m_req` with `m_addr` / `m_we` / `m_byte` / `m_wdata` is held until the clock where `m_ack` is high;
// a read's word is on `m_rdata` in that clock (always the aligned 32-bit word: the core takes the byte or rotates).
// A byte store has the byte in all four lanes of `m_wdata`. `m_fetch`: the request is an instruction fetch.
//
// Pace: `cyc` is one pulse for each clock of the original's CPU (about 2.82 MHz). Each instruction is charged the
// cycles the ARM7DI's data sheet gives it, and the next fetch waits until they have gone by: the core runs the sound
// driver at the original's rate, not at its own. `cyc` held high: no brake.
//
// Register RAM index: {bank[2:0], r[3:0]}. Bank 0 = user registers; 1 = FIQ (r8-r14), 2 = IRQ, 3 = SVC, 4 = ABT,
// 5 = UND (r13, r14). Slot 15 of a mode's bank holds its SPSR: register number 15 at the RAM's ports is the SPSR of the
// mode (r15 itself is `pcf`, the address of the next instruction, and never comes from the RAM).
module arm7_core (
    input  logic        clk,
    input  logic        rst,        // synchronous; while high the core is held at the reset vector
    input  logic        fiq,
    input  logic        irq,
    input  logic        cyc,        // a clock of the original's CPU has gone by
    output logic        m_req,
    output logic        m_we,
    output logic        m_byte,
    output logic        m_fetch,
    output logic [31:0] m_addr,
    output logic [31:0] m_wdata,
    input  logic        m_ack,
    input  logic [31:0] m_rdata
);
    typedef enum logic [4:0] {
        S_RST, S_FETCH, S_DEC, S_RS, S_SH, S_EX, S_RT, S_MEM, S_LSH, S_LW, S_LM0, S_LM1, S_LMN,
        S_BL, S_X1, S_X2, S_M0, S_M0B, S_M1, S_M2, S_SW1, S_SW2, S_PS, S_MS0, S_MS1, S_PD, S_LC, S_LSK
    } st_t;
    typedef enum logic [2:0] { X_DP, X_MRS, X_LS, X_LM, X_BR, X_MSR, X_LMX } xc_t;     // X_LMX: a block transfer past its first pass
    localparam logic [1:0] K_UND = 2'd0, K_SWI = 2'd1, K_IRQ = 2'd2, K_FIQ = 2'd3;
    localparam logic [1:0] LSL = 2'd0, LSR = 2'd1, ASR = 2'd2, ROR = 2'd3;
    localparam logic [3:0] A_AND = 4'h0, A_SUB = 4'h2, A_ADD = 4'h4, A_MOV = 4'hD;

    st_t         st;
    xc_t         xc;
    logic [31:0] ir, ra, rb, res;
    logic [29:0] pcf;
    logic        fn, fz, fc, fv, fi, ff;
    logic [4:0]  mode;
    logic        nzp;                   // N and Z are to be taken from `res`
    logic [5:0]  sa;
    logic [1:0]  sty;
    logic        rrx, sc, lbyte;
    logic [3:0]  aop;
    logic [1:0]  xk;

    // ------------------------------------------------------------------------------------------ register RAM
    function automatic logic [2:0] bank_of(input logic [4:0] m, input logic [3:0] r, input logic usr);
        logic [2:0] b;
        b = 3'd0;
        if (!usr && r[3]) begin
            if (m[3:0] == 4'h1) b = 3'd1;
            else if (r >= 4'd13)
                case (m[3:0])
                    4'h2: b = 3'd2;
                    4'h3: b = 3'd3;
                    4'h7: b = 3'd4;
                    4'hB: b = 3'd5;
                    default: b = 3'd0;
                endcase
        end
        return b;
    endfunction
    wire [2:0] bk14 = bank_of(mode, 4'd14, 1'b0);          // the mode's own bank (0 in user mode: no SPSR)

    // the exception being taken: its mode and its bank
    wire [4:0] xmode = xk == K_UND ? 5'b11011 : xk == K_SWI ? 5'b10011 : xk == K_IRQ ? 5'b10010 : 5'b10001;
    wire [2:0] xbank = xk == K_UND ? 3'd5 : xk == K_SWI ? 3'd3 : xk == K_IRQ ? 3'd2 : 3'd1;
    logic        rw_we, pa_re, pb_re;
    logic [3:0]  rw_r, pa_r, pb_r;                              // the register at each port; `*_u`: of the user bank
    logic        rw_u, pb_u, rw_x;                              // `rw_x`: of the bank of the exception being taken
    logic [31:0] rw_d, paq, pbq;
    wire  [6:0]  rw_a = {rw_x ? xbank : bank_of(mode, rw_r, rw_u), rw_r};
    wire  [6:0]  pa_a = {bank_of(mode, pa_r, 1'b0), pa_r};
    wire  [6:0]  pb_a = {bank_of(mode, pb_r, pb_u), pb_r};
    aica_sdpram #(.W(32), .D(128)) u_ra (.clk, .we(rw_we), .wa(rw_a), .wd(rw_d), .re(pa_re), .ra(pa_a), .q(paq));
    aica_sdpram #(.W(32), .D(128)) u_rb (.clk, .we(rw_we), .wa(rw_a), .wd(rw_d), .re(pb_re), .ra(pb_a), .q(pbq));

    // ------------------------------------------------------------------------------------------ decode of `ir`
    wire [3:0] rn = ir[19:16], rd = ir[15:12], rs = ir[11:8], rm = ir[3:0];
    wire       c000 = ir[27:25] == 3'b000, c001 = ir[27:25] == 3'b001;
    logic      d_mul, d_swp, d_mrs, d_msr, d_dp, d_dprs, d_ls, d_lm, d_b, d_swi, d_und;
    // the class of the word is registered in the clock after it is fetched (S_PD): the decoder's compares and the
    // decisions of S_DEC were one path (the original's CPU has about 35 clocks for each of its own: one more here is free)
    logic      e_mul, e_swp, e_mrs, e_msr, e_dp, e_dprs, e_ls, e_lm, e_b, e_swi, e_und;
    arm7_dec u_dec (.ir, .d_mul(e_mul), .d_swp(e_swp), .d_mrs(e_mrs), .d_msr(e_msr), .d_dp(e_dp), .d_dprs(e_dprs),
                    .d_ls(e_ls), .d_lm(e_lm), .d_b(e_b), .d_swi(e_swi), .d_und(e_und));
    always_ff @(posedge clk)
        {d_mul, d_swp, d_mrs, d_msr, d_dp, d_dprs, d_ls, d_lm, d_b, d_swi, d_und}
            <= {e_mul, e_swp, e_mrs, e_msr, e_dp, e_dprs, e_ls, e_lm, e_b, e_swi, e_und};
    wire       noshift = ir[11:7] == 5'd0 && ir[6:5] == LSL;

    logic cond, cond_q;                         // cond_q: the condition as it was in S_PD (the flags do not change between the fetch and the decode)
    always_comb begin
        unique case (ir[31:29])
            3'd0: cond = fz;
            3'd1: cond = fc;
            3'd2: cond = fn;
            3'd3: cond = fv;
            3'd4: cond = fc && !fz;
            3'd5: cond = fn == fv;
            3'd6: cond = !fz && fn == fv;
            default: cond = 1'b1;
        endcase
        if (ir[28]) cond = !cond;                               // 1111 (NV) never runs
    end

    // The LDM/STM list: `ir[15:0]` is shifted down as the transfer goes on, `li` is the register number of its bit 0.
    // S_LC counts the registers (one clock a list bit, the list rotated through all 16 places: it is as it was after them),
    // S_LSK steps over the bits that are clear. Both cost only clocks the original's pace (35 for each of its own) has to spare.
    logic [3:0] li;
    logic [4:0] lcn;
    logic       lmu;                                                // S without r15 in a load: the user registers (from the decode)
    wire        l_end = ir[15:1] == 15'd0;                          // the register being moved is the last of the list

    // ------------------------------------------------------------------------------------------ data path
    // pcf + 4 or + 8: in the fetch, the address after this instruction; from the decode on (pcf has moved), the value
    // r15 reads as, the instruction's address + 8, or + 12 where the data sheet says so (stored, or read by an
    // instruction with its shift amount in a register)
    wire         pc8   = st != S_FETCH && !(st == S_DEC && !d_dprs);
    wire  [29:0] pcinc = pcf + (pc8 ? 30'd2 : 30'd1);
    wire  [31:0] cpsr  = {fn, fz, fc, fv, 20'd0, fi, ff, 1'b0, mode};

    // Shifter on rb: one place a clock, `sa` clocks (the original's sound CPU has about 35 clocks of this one for each
    // of its own, so a barrel shifter would buy nothing). The bit that leaves is the carry.
    wire         sleft = sty == LSL;
    wire         sin   = rrx ? fc : sty == ASR ? rb[31] : sty == ROR && rb[0];
    wire  [31:0] step  = sleft ? {rb[30:0], 1'b0} : {sin, rb[31:1]};
    wire         sout  = sleft ? rb[31] : rb[0];
    wire         sgo   = sa != 6'd0;
    // a count from a register: past 32 a shift gives the same as 33 places, a rotation the same as its low five bits
    // (as 32 places when they are zero)
    wire  [5:0]  sreg  = ir[6:5] == ROR ? {|paq[7:5] && paq[4:0] == 5'd0, paq[4:0]}
                       : (|paq[7:6] || (paq[5] && |paq[4:0])) ? 6'd33 : paq[5:0];

    // ALU: an adder on the two operands, each as it is or inverted, and the logic operations on the same pair
    logic [1:0]  bsel;                                          // 0: rb, 1: the constant 4, 2: zero
    logic [31:0] alb, xa, xb, alu_y, lg;
    logic [32:0] sum;
    logic        cin, arith, inva, invb, alu_c, alu_v;
    logic [1:0]  lsel;                                          // 0: and, 1: exclusive or, 2: or, 3: the second operand
    always_comb begin
        alb = bsel == 2'd0 ? rb : bsel == 2'd1 ? 32'd4 : 32'd0;
        cin = 1'b0; arith = 1'b1; inva = 1'b0; invb = 1'b0; lsel = 2'd0;
        unique case (aop)
            4'h0, 4'h8: arith = 1'b0;                                           // AND, TST
            4'h1, 4'h9: begin arith = 1'b0; lsel = 2'd1; end                    // EOR, TEQ
            4'h2, 4'hA: begin invb = 1'b1; cin = 1'b1; end                      // SUB, CMP
            4'h3:       begin inva = 1'b1; cin = 1'b1; end                      // RSB
            4'h4, 4'hB: ;                                                       // ADD, CMN
            4'h5:       cin = fc;                                               // ADC
            4'h6:       begin invb = 1'b1; cin = fc; end                        // SBC
            4'h7:       begin inva = 1'b1; cin = fc; end                        // RSC
            4'hC:       begin arith = 1'b0; lsel = 2'd2; end                    // ORR
            4'hD:       begin arith = 1'b0; lsel = 2'd3; end                    // MOV
            4'hE:       begin arith = 1'b0; invb = 1'b1; end                    // BIC
            default:    begin arith = 1'b0; invb = 1'b1; lsel = 2'd3; end       // MVN
        endcase
        xa    = ra  ^ {32{inva}};
        xb    = alb ^ {32{invb}};
        sum   = {1'b0, xa} + {1'b0, xb} + 33'(cin);
        lg    = lsel == 2'd0 ? ra & xb : lsel == 2'd1 ? ra ^ xb : lsel == 2'd2 ? ra | xb : xb;
        alu_y = arith ? sum[31:0] : lg;
        alu_c = sum[32];
        alu_v = (xa[31] == xb[31]) && (sum[31] != xa[31]);
    end

    // ------------------------------------------------------------------------------------------ the original's pace
    // `cr`: the original's cycles the core may still spend (negative: spent ahead; positive: the core is the one that
    // is late, and it catches up). It stops at 31, which a paced core does not reach. The data sheet's table: 1 an instruction (also one that does not run); +1 a shift
    // by a register; +2 a write to r15; a load 3, a store 2; a block load n + 2, a block store n + 1; SWP 4; a branch,
    // SWI and an interrupt 3; the undefined trap 4; a multiply 1 + m (+1 with the addition), m = 1 and one more for
    // every two bits of the multiplier (the data sheet stops at 16; here a multiplier with bit 31 set is charged 17).
    logic signed [5:0] cr;
    logic [4:0]  chg, chgr, dcost;                  // chgr: the charge, taken a clock later (the decode is not in the counter's path)
    logic        mt;
    wire         go = cr > 6'sd0;
    always_comb begin
        if (d_und)               dcost = 5'd3;
        else if (d_swi)          dcost = 5'd2;
        else if (d_mul)          dcost = 5'd1 + 5'(ir[21]);
        else if (d_swp)          dcost = 5'd3;
        else if (d_mrs || d_msr) dcost = 5'd0;
        else if (d_dp)           dcost = 5'(d_dprs) + (rd == 4'd15 && ir[24:23] != 2'b10 ? 5'd2 : 5'd0);
        else if (d_ls)           dcost = !ir[20] ? 5'd1 : rd == 4'd15 ? 5'd4 : 5'd2;
        else if (d_lm)           dcost = 5'(ir[20]) + (ir[20] && ir[15] ? 5'd2 : 5'd0);     // and 1 for each register of the list (S_LC)
        else                     dcost = 5'd2;
        chg = 5'd0;
        if (st == S_FETCH && m_ack) chg = take_fiq || take_irq ? 5'd3 : 5'd1;
        if (st == S_DEC && cond_q)  chg = dcost;
        if (st == S_M1 && res != 32'd0 && mt) chg = 5'd1;
        if (st == S_LC && sa != 6'd0 && ir[0]) chg = 5'd1;          // a block transfer: 1 for each register of the list
    end
    always_ff @(posedge clk) begin
        chgr <= chg;
        cr <= cr + 6'(cyc && cr != 6'sd31) - 6'(chgr);
        mt <= st == S_M1 && !mt;
        if (st == S_RST) begin cr <= '0; chgr <= '0; end
    end

    // ------------------------------------------------------------------------------------------ memory port
    wire [31:0] dadr = ra;                                      // the data address (a pre-indexed one is moved to ra)
    wire        st_r15 = st == S_MEM ? rd == 4'd15 : li == 4'd15;
    assign m_req   = (st == S_FETCH && go) || st == S_MEM || st == S_LM1 || st == S_SW1 || st == S_SW2;
    assign m_fetch = st == S_FETCH;
    assign m_we    = (st == S_MEM || st == S_LM1) ? !ir[20] : st == S_SW2;
    assign m_byte  = (st == S_MEM || st == S_SW1 || st == S_SW2) && ir[22];
    assign m_addr  = st == S_FETCH ? {pcf, 2'b00} : dadr;
    wire [31:0] wsrc = (st != S_SW2 && st_r15) ? {pcinc, 2'b00} : pbq;
    assign m_wdata = m_byte ? {4{wsrc[7:0]}} : wsrc;

    // ------------------------------------------------------------------------------------------ control
    wire       take_fiq = fiq && !ff, take_irq = irq && !fi;
    wire       priv = mode[3:0] != 4'h0;
    wire       dp_test = aop[3:2] == 2'b10;
    wire       ld_direct = !ir[22] && dadr[1:0] == 2'b00;      // an aligned word load goes straight to the register
    wire [31:0] broff = {{6{ir[23]}}, ir[23:0], 2'b00};
    wire [31:0] imm   = {20'd0, ir[11:8] & {4{ir[26]}}, ir[7:0]};      // 12 bits of a load or store, 8 of the rest

    always_comb begin
        // the register RAM's ports, by state
        rw_we = 1'b0; rw_r = rd; rw_u = 1'b0; rw_x = 1'b0; rw_d = alu_y;
        pa_re = 1'b0; pa_r = m_rdata[19:16];
        pb_re = 1'b0; pb_r = m_rdata[3:0]; pb_u = 1'b0;
        unique case (st)
            // the registers the instruction names are read in the clock after its fetch (S_PD), from the instruction register: the fetched
            // word came from the SDRAM straight into the register RAM's read addresses (-0.27 ns in a whole-system fit); S_DEC takes them as before
            S_PD: begin
                pa_re = 1'b1; pa_r = ir[19:16];
                pb_re = 1'b1; pb_r = ir[3:0];
            end
            S_DEC: begin
                pa_re = 1'b1;
                pa_r  = d_msr ? 4'd15 : d_mul ? rd : rs;
                pb_re = d_ls || d_mrs;
                pb_r  = d_mrs ? 4'd15 : rd;
            end
            S_EX: begin
                unique case (xc)
                    X_DP:    rw_we = !dp_test && rd != 4'd15;
                    X_MRS:   rw_we = rd != 4'd15;
                    X_LS:    begin rw_we = (!ir[24] || ir[21]) && rn != 4'd15; rw_r = rn; end
                    X_LM:    begin rw_we = ir[21] && rn != 4'd15;              rw_r = rn; end
                    default: ;
                endcase
                pa_re = 1'b1; pa_r = 4'd15;                     // for S_RT
            end
            S_MEM: begin
                rw_d  = m_rdata;
                rw_we = m_ack && ir[20] && ld_direct && rd != 4'd15;
            end
            S_LW: rw_we = rd != 4'd15;
            S_LM1: begin
                rw_d  = m_rdata;
                rw_r  = li; rw_u = lmu;
                rw_we = m_ack && ir[20] && li != 4'd15;
                pa_re = 1'b1; pa_r = 4'd15;                     // for S_RT
            end
            S_LMN: begin pb_re = 1'b1; pb_r = li; pb_u = lmu; end
            S_BL:  begin rw_we = 1'b1; rw_r = 4'd14; end
            S_X1:  begin rw_we = 1'b1; rw_r = 4'd14; rw_x = 1'b1; end
            S_X2:  begin rw_we = 1'b1; rw_r = 4'd15; rw_x = 1'b1; end
            S_M0:  begin pa_re = 1'b1; pa_r = rs; end
            S_M2:  begin rw_we = rn != 4'd15; rw_r = rn; end
            S_MS1: begin rw_we = ir[22] && bk14 != 3'd0; rw_r = 4'd15; end
            default: ;
        endcase
    end

    always_ff @(posedge clk) begin
        if (nzp) begin
            fn  <= res[31];
            fz  <= res == 32'd0;
            nzp <= 1'b0;
        end
        unique case (st)
            S_RST: begin
                mode <= 5'b10011; fi <= 1'b1; ff <= 1'b1;
                pcf  <= '0;
                nzp  <= 1'b0;
                st   <= S_FETCH;
            end
            S_FETCH: if (m_ack) begin
                ir   <= m_rdata;
                pcf  <= pcinc;
                ra   <= {pcinc, 2'b00};                         // an interrupt's link value, as it is
                aop  <= A_SUB; bsel <= 2'd2;
                if (take_fiq || take_irq) begin
                    xk <= take_fiq ? K_FIQ : K_IRQ;
                    st <= S_X1;
                end else
                    st <= S_PD;
            end
            S_PD: begin st <= S_DEC; cond_q <= cond; end
            S_DEC: begin
                // operands
                ra    <= (rn == 4'd15 || d_b || d_swi || d_und) ? {pcinc, 2'b00} : paq;
                rb    <= rm == 4'd15 ? {pcinc, 2'b00} : pbq;
                sty   <= ir[6:5];
                sa    <= {ir[11:7] == 5'd0 && (ir[6:5] == LSR || ir[6:5] == ASR), ir[11:8], ir[7] || ir[11:5] == {5'd0, ROR}};
                rrx   <= ir[11:7] == 5'd0 && ir[6:5] == ROR;
                sc    <= fc;
                aop   <= ir[24:21];
                bsel  <= 2'd0;
                lbyte <= 1'b0;
                if (!cond_q)
                    st <= S_FETCH;
                else if (d_und || d_swi) begin                 // the link value: this instruction's address + 8, less 4
                    xk   <= d_swi ? K_SWI : K_UND;
                    aop  <= A_SUB; bsel <= 2'd1;
                    st   <= S_X1;
                end else if (d_mul) begin
                    aop <= A_ADD;
                    st  <= S_M0;
                end else if (d_swp)
                    st  <= S_SW1;
                else if (d_mrs) begin
                    xc  <= X_MRS;
                    aop <= A_MOV;
                    st  <= S_PS;
                end else if (d_msr || d_dp) begin
                    xc <= d_msr ? X_MSR : X_DP;
                    if (d_msr) aop <= A_MOV;
                    if (c001) begin                             // immediate: 8 bits rotated right by twice the field
                        rb  <= imm;
                        sa  <= {1'b0, ir[11:8], 1'b0};
                        sty <= ROR; rrx <= 1'b0;
                        st  <= ir[11:8] != 4'd0 ? S_SH : d_msr ? (ir[22] ? S_MS0 : S_MS1) : S_EX;
                    end else if (d_dprs)
                        st <= S_RS;
                    else
                        st <= !noshift ? S_SH : d_msr ? (ir[22] ? S_MS0 : S_MS1) : S_EX;
                end else if (d_ls) begin
                    xc  <= X_LS;
                    aop <= ir[23] ? A_ADD : A_SUB;
                    if (!ir[25]) begin
                        rb <= imm;
                        st <= S_EX;
                    end else
                        st <= noshift ? S_EX : S_SH;
                end else if (d_lm) begin
                    xc  <= X_LM;
                    aop <= ir[23] ? A_ADD : A_SUB;
                    lcn <= 5'd0; li <= 4'd0; sa <= 6'd16; lmu <= ir[22] && !(ir[20] && ir[15]);
                    st  <= S_LC;
                end else begin                                  // B, BL
                    xc  <= X_BR;
                    rb  <= broff;
                    if (ir[24]) begin                           // the link value: this instruction's address + 8, less 4
                        aop <= A_SUB; bsel <= 2'd1;
                        st  <= S_BL;
                    end else begin
                        aop <= A_ADD;
                        st  <= S_EX;
                    end
                end
            end
            S_RS: begin
                sa  <= sreg;
                rrx <= 1'b0;
                st  <= S_SH;
            end
            S_SH: begin
                if (sgo) begin rb <= step; sc <= sout; sa <= sa - 6'd1; end
                if (sa[5:1] == 5'd0) st <= xc == X_MSR ? (ir[22] ? S_MS0 : S_MS1) : S_EX;
            end
            S_EX: begin
                res <= alu_y;
                st  <= S_FETCH;
                unique case (xc)
                    X_DP: begin
                        if (!dp_test && rd == 4'd15) pcf <= alu_y[31:2];
                        if (ir[20]) begin
                            if (rd == 4'd15) begin              // also the old TEQP forms: CPSR <- SPSR, no flags
                                if (bk14 != 3'd0) st <= S_RT;
                            end else begin
                                nzp <= 1'b1;
                                if (arith) begin fc <= alu_c; fv <= alu_v; end
                                else fc <= sc;
                            end
                        end
                    end
                    X_LS: begin
                        if (ir[24]) ra <= alu_y;
                        st <= S_MEM;
                    end
                    X_LM: begin
                        xc <= X_LMX;
                        if (!ir[23]) ra <= alu_y;
                        aop  <= A_ADD;
                        bsel <= ir[24] == ir[23] ? 2'd1 : 2'd2;
                        st   <= S_LM0;
                    end
                    X_BR: pcf <= alu_y[31:2];
                    default: ;
                endcase
            end
            S_RT: begin
                {fn, fz, fc, fv} <= paq[31:28];
                {fi, ff} <= paq[7:6];
                mode <= paq[4:0];
                st   <= S_FETCH;
            end
            S_MEM: if (m_ack) begin
                st <= S_FETCH;
                if (ir[20]) begin
                    if (ld_direct) begin
                        if (rd == 4'd15) pcf <= m_rdata[31:2];
                    end else begin
                        rb    <= m_rdata;
                        sa    <= {1'b0, dadr[1:0], 3'b000};
                        sty   <= ir[22] ? LSR : ROR;
                        rrx   <= 1'b0;
                        lbyte <= ir[22];
                        st    <= S_LSH;
                    end
                end
            end
            S_LSH: begin
                if (sgo) begin rb <= step; sa <= sa - 6'd1; end
                else begin
                    if (lbyte) rb[31:8] <= 24'd0;
                    aop <= A_MOV;
                    st  <= S_LW;
                end
            end
            S_LW: begin
                if (rd == 4'd15) pcf <= alu_y[31:2];
                st <= S_FETCH;
            end
            S_LM0: begin
                ra   <= alu_y;
                bsel <= 2'd1;
                st   <= S_LM1;
            end
            S_LM1: if (m_ack) begin
                ra       <= alu_y;
                if (ir[20] && li == 4'd15) pcf <= m_rdata[31:2];
                if (l_end)
                    st <= (ir[20] && li == 4'd15 && ir[22] && bk14 != 3'd0) ? S_RT : S_FETCH;
                else begin
                    ir[15:0] <= {1'b0, ir[15:1]};
                    li       <= li + 4'd1;
                    st       <= S_LSK;
                end
            end
            S_LMN: st <= xc == X_LM ? S_EX : S_LM1;
            S_LC: begin
                if (sa != 6'd0) begin
                    lcn      <= lcn + 5'(ir[0]);
                    ir[15:0] <= {ir[0], ir[15:1]};
                    sa       <= sa - 6'd1;
                end else begin
                    rb <= {25'd0, lcn, 2'b00};
                    st <= S_LSK;
                end
            end
            S_LSK: begin
                if (!ir[0] && li != 4'd15) begin
                    ir[15:0] <= {1'b0, ir[15:1]};
                    li       <= li + 4'd1;
                end else
                    st <= !ir[20] ? S_LMN : xc == X_LM ? S_EX : S_LM1;
            end
            S_BL: begin
                aop  <= A_ADD; bsel <= 2'd0;
                st   <= S_EX;
            end
            S_X1: begin
                rb   <= cpsr;
                aop  <= A_MOV; bsel <= 2'd0;
                st   <= S_X2;
            end
            S_X2: begin
                mode <= xmode;
                fi   <= 1'b1;
                if (xk == K_FIQ) ff <= 1'b1;
                pcf  <= xk == K_UND ? 30'd1 : xk == K_SWI ? 30'd2 : xk == K_IRQ ? 30'd6 : 30'd7;
                st   <= S_FETCH;
            end
            S_M0: begin
                ra  <= ir[21] ? paq : 32'd0;
                sty <= LSL; rrx <= 1'b0;
                st  <= S_M0B;
            end
            S_M0B: begin
                res <= paq;
                st  <= S_M1;
            end
            S_M1: begin
                if (res == 32'd0) begin
                    bsel <= 2'd2;
                    st   <= S_M2;
                end else begin
                    if (res[0]) ra <= alu_y;
                    rb  <= step;
                    res <= {1'b0, res[31:1]};
                end
            end
            S_M2: begin
                res <= alu_y;
                if (ir[20]) nzp <= 1'b1;
                st  <= S_FETCH;
            end
            S_SW1: if (m_ack) begin
                rb <= m_rdata;
                st <= S_SW2;
            end
            S_SW2: if (m_ack) begin
                sa    <= {1'b0, ra[1:0], 3'b000};
                sty   <= ir[22] ? LSR : ROR;
                rrx   <= 1'b0;
                lbyte <= ir[22];
                st    <= S_LSH;
            end
            S_PS: begin
                rb <= ir[22] ? pbq : cpsr;
                st <= S_EX;
            end
            S_MS0: begin                                        // SPSR: the fields the mask leaves keep their value
                rb <= {ir[19] ? rb[31:28] : paq[31:28], 20'd0, ir[16] ? rb[7:0] : paq[7:0]};
                st <= S_MS1;
            end
            S_MS1: begin
                if (!ir[22]) begin
                    if (ir[19]) {fn, fz, fc, fv} <= rb[31:28];
                    if (ir[16] && priv) begin {fi, ff} <= rb[7:6]; mode <= rb[4:0]; end
                end
                st <= S_FETCH;
            end
            default: st <= S_RST;
        endcase
        if (rst) st <= S_RST;
    end
endmodule

// arm7_dec: the class of an instruction word. Everything the ARM7DI has no instruction for takes the undefined
// instruction trap here: the coprocessor instructions (there is no coprocessor), the patterns later versions gave to
// the long multiplies and the halfword loads, and the PSR patterns outside the two forms of MRS and MSR.
module arm7_dec (
    input  logic [31:0] ir,
    output logic        d_mul, d_swp, d_mrs, d_msr, d_dp, d_dprs, d_ls, d_lm, d_b, d_swi, d_und
);
    wire c000 = ir[27:25] == 3'b000, c001 = ir[27:25] == 3'b001;
    wire ext  = c000 && ir[7] && ir[4];
    wire psr  = (c000 || c001) && ir[24:23] == 2'b10 && !ir[20] && !ext;
    assign d_mul  = ext && ir[24:22] == 3'b000 && ir[6:5] == 2'b00;
    assign d_swp  = ext && ir[24:23] == 2'b10 && ir[21:20] == 2'b00 && ir[11:8] == 4'h0 && ir[6:5] == 2'b00;
    assign d_mrs  = psr && c000 && !ir[21] && ir[19:16] == 4'hF && ir[11:0] == 12'h000;
    assign d_msr  = psr && ir[21] && ir[15:12] == 4'hF && (c001 || ir[11:4] == 8'h00);
    assign d_dp   = (c000 || c001) && !ext && !psr;
    assign d_dprs = d_dp && c000 && ir[4];                      // shift amount in a register
    assign d_ls   = ir[27:26] == 2'b01 && !(ir[25] && ir[4]);
    assign d_lm   = ir[27:25] == 3'b100;
    assign d_b    = ir[27:25] == 3'b101;
    assign d_swi  = ir[27:24] == 4'hF;
    assign d_und  = !(d_mul || d_swp || d_mrs || d_msr || d_dp || d_ls || d_lm || d_b || d_swi);
endmodule
