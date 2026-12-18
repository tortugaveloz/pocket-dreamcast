// aica_chan.sv : the AICA's 64 channels on one time-shared data path (docs/aica.md section 3).
//   Each sample (tick) the engine steps through the channels: address generator with pitch LFO, PCM / ADPCM fetch from
//   sound memory, linear interpolation, low-pass filter, both envelopes, level and sends. One multiplier, one shifter,
//   one adder; the channel registers and the channels' state are block RAM, one word a channel.
//   The data path is cut for 100 MHz: the multiplier's operands and product, the shift amount, the adder's two operands
//   (t and yr) and the level's and the envelopes' numbers are all registers, so an operation is spread over the states
//   that follow one another (load the operands, add, use), and the comments of the sequence say which is which.
//   The reference is sim/aica/aica_model.h: same numbers bit for bit (sim/aica/tb_chan.cpp).
module aica_chan (
    input  logic        clk,
    input  logic        rst,
    input  logic        tick,                   // one clock a sample
    // writes of the channel registers (register 0-17 of channel rw_ch)
    input  logic        rw_we,
    input  logic [5:0]  rw_ch,
    input  logic [4:0]  rw_reg,
    input  logic [1:0]  rw_be,
    input  logic [15:0] rw_data,
    input  logic [3:0]  mvol,
    input  logic        mono,
    // the output mixer's sums of the effect outputs and the CD: a sample's own sums start from them
    input  logic signed [20:0] fx_l,
    input  logic signed [20:0] fx_r,
    // sound memory, 16-bit words: req is held until ack, the data is taken in ack's clock
    output logic        mem_req,
    output logic [19:0] mem_addr,
    input  logic        mem_ack,
    input  logic [15:0] mem_data,
    // the sample
    output logic        smp_valid,
    output logic [15:0] out_l,
    output logic [15:0] out_r,
    // sends to the effects' inputs: one a channel with a send level, to be summed outside
    output logic        mix_we,
    output logic [3:0]  mix_sel,
    output logic [20:0] mix_val,
    // the key-on bit (KYONB) of the channel kb_ch as the registers read it back (cleared when the channel ends by itself)
    input  logic [5:0]  kb_ch,
    output logic        kb_q,
    // the monitored channel's state as its last sample left it
    input  logic [5:0]  mon_ch,
    input  logic        mon_clr,                // the loop flag was read
    output logic        mon_lp,
    output logic        mon_act,
    output logic [1:0]  mon_sgc,
    output logic [9:0]  mon_eg,
    output logic [1:0]  mon_fs,
    output logic [12:0] mon_feg,
    output logic [15:0] mon_ca
);
    typedef enum logic [5:0] {
        IDLE, C0, C1, C2, C3, C4, C5, C6, C7, C8, C9, C10, C11, CLS, CAD, CM0, CM1, CM2, CM3, CIL, CI0, CI1, CI2, CI3,
        A0, A1, A2, A3, ANX, D0, D1, D2, D3, D4, D5, F0, F1, F2, F3, F4, F5, V1, V2, V3, V4, V5, E1, E2, E3, E4,
        CEND, CCL, NX, FIN0, FIN1, FIN2, FIN3, FIN4, FIN5, FIN6, FIN7, RSTS
    } st_t;
    st_t st;
    logic [5:0] ch;
    wire  [5:0] ra = st == NX ? ch + 6'd1 : ch;

    // ---- the channel registers: 18 x 16 bits a channel, written by bytes; two registers a RAM word
    logic [17:0][15:0] R;
    genvar j;
    // (one RAM of 9 x 4 byte lanes: the registers of a channel that nothing reads are not built, and the lanes of the others share M10K blocks)
    wire [35:0] reg_be;
    generate
        for (j = 0; j < 9; j = j + 1) begin : g_reg
            assign reg_be[4*j +: 4] = {4{rw_we}} & {{2{rw_reg == 5'(2 * j + 1)}}, {2{rw_reg == 5'(2 * j)}}} & {rw_be, rw_be};
        end
    endgenerate
    logic [287:0] reg_q;
    aica_ramw #(36) u_regs (.clk, .ra, .q(reg_q), .be(reg_be), .wa(rw_ch), .d({9{rw_data, rw_data}}));
    generate
        for (j = 0; j < 9; j = j + 1) begin : g_regq
            assign {R[2 * j + 1], R[2 * j]} = reg_q[32 * j +: 32];
        end
    endgenerate
    wire        loop = R[0][9];
    logic       kyonb, kcl_r;                                      // KYONB as the driver wrote it, until the voice ends (below, after `dead`)

`ifndef NO_CUTS
    wire        noise = 1'b0;                                      // no noise voices (docs/audio-cuts.md): the noise bit is read as 0
`else
    wire        noise = R[0][10];
`endif
    wire [1:0]  fmt = R[0][8:7];
    wire [22:0] sa = {R[0][6:0], R[1]};
    wire [15:0] lsa = R[2], lea = R[3];
    wire [4:0]  dl = R[5][9:5];
    wire [3:0]  krs = R[5][13:10], oct = R[6][14:11];
    wire        lpslnk = R[5][14], lfore = R[7][15];
    wire [10:0] fns = R[6][10:0];
    wire [1:0]  pws = R[7][9:8], aws = R[7][4:3];
    `ifndef NO_CUTS
    wire [2:0]  pd = 3'd0, ad = 3'd0;                              // no pitch or amplitude LFO (docs/audio-cuts.md): the depths read as 0
`else
    wire [2:0]  pd = R[7][7:5], ad = R[7][2:0];
`endif
    wire [3:0]  il = R[8][7:4], disdl = R[9][11:8];
    wire [4:0]  pan = R[9][4:0], qres = R[10][4:0];
    wire        voff = R[10][6];
`ifndef NO_CUTS
    wire        lpoff = 1'b1;                                      // no low-pass filter (docs/audio-cuts.md): every channel is as if its filter were off
`else
    wire        lpoff = R[10][5];
`endif

    // ---- the channels' state
    logic [17:0] lq, fracq;  logic [15:0] posq, prevq, curq, lcurq;  logic [14:0] adsq, lstepq;
    logic [13:0] eq;         logic [14:0] gq;                        logic [31:0] yq;
    logic        w_l, w_frac, w_pos, w_prev, w_cur, w_ads, w_lcur, w_lstep, w_e, w_g, w_y;
    logic [17:0] d_l, d_frac;  logic [15:0] d_prev, d_cur;  logic [14:0] d_ads;  logic [13:0] d_e;  logic [14:0] d_g;
    logic [31:0] d_y;
    logic [15:0] tc16;
    logic [14:0] tcst;
    logic        adp;
    logic signed [26:0] t;
    // the state of the channels: one RAM of byte lanes, a write enable a field's lanes (the fields nothing reads, the filter's with the cuts, are not built)
    //   lanes: l 0-2, frac 3-5, pos 6-7, prev 8-9, cur 10-11, ads 12-13, lcur 14-15, lstep 16-17, e 18-19, g 20-21, y 22-25
    localparam logic [26*8-1:0] ST_INIT = {32'd0, 16'h6000, 16'h0fff, 16'd127, 16'd0, 16'd0, 16'd0, 16'd0, 16'd0, 24'd0, 24'd0};
    wire [26*8-1:0] st_q;
    wire [25:0]  st_be = {{4{w_y}}, {2{w_g}}, {2{w_e}}, {2{w_lstep}}, {2{w_lcur}}, {2{w_ads}}, {2{w_cur}}, {2{w_prev}}, {2{w_pos}}, {3{w_frac}}, {3{w_l}}};
    wire [26*8-1:0] st_d = {d_y, 1'b0, d_g, 2'b0, d_e, 1'b0, tcst, tc16, 1'b0, d_ads, d_cur, d_prev, t[15:0], 6'b0, d_frac, 6'b0, d_l};
    aica_ramw #(26, ST_INIT) u_st (.clk, .ra, .q(st_q), .be(st_be), .wa(ch), .d(st_d));
    assign lq = st_q[0 +: 18];  assign fracq = st_q[24 +: 18];  assign posq = st_q[48 +: 16];  assign prevq = st_q[64 +: 16];
    assign curq = st_q[80 +: 16];  assign adsq = st_q[96 +: 15];  assign lcurq = st_q[112 +: 16];  assign lstepq = st_q[128 +: 15];
    assign eq = st_q[144 +: 14];  assign gq = st_q[160 +: 15];  assign yq = st_q[176 +: 32];
    wire        act_q = eq[13], lp_q = eq[12];
    wire [7:0]  lph = lq[17:10];
    wire [15:0] y1q = yq[31:16], y2q = yq[15:0];

    // ---- per sample and per channel flags
    logic        tick_pend, kx_pend, kx_now, clr_pend;
    logic [14:0] cnt;
    logic [16:0] lfsr;
    logic        kon_r, koff_r, wrapped, ended, ge_lsa, eq_lsa, advz, adv1, nib, ab0, fneg, fzero, reached, ovs, satr;
    logic [2:0]  acnt;
    logic [3:0]  nq;
    logic [15:0] md;
    logic signed [22:0] accl, accr;
    wire kon_c  = kx_now && kyonb && (!act_q || eq[11:10] == 2'd3);
    wire koff_c = kx_now && !kyonb && act_q;
    wire mon_me = ch == mon_ch;

    // both envelopes as the channel's step starts (C0), a key event applied: registers from C1 on
    logic [1:0]  e_st, e_fs;
    logic [9:0]  e_eg;
    logic [12:0] e_feg;
    wire [1:0]  e_st1 = lpslnk && e_st == 2'd0 && ge_lsa ? 2'd1 : e_st;
    wire [12:0] tgt   = R[4'd12 + 4'(e_fs)][12:0];

    // ---- LFO
    logic [9:0] ldiv;
    always_comb case (R[7][14:10])
        5'd0: ldiv = 10'd1020; 5'd1: ldiv = 10'd892; 5'd2: ldiv = 10'd764; 5'd3: ldiv = 10'd636;
        5'd4: ldiv = 10'd508;  5'd5: ldiv = 10'd444; 5'd6: ldiv = 10'd380; 5'd7: ldiv = 10'd316;
        5'd8: ldiv = 10'd252;  5'd9: ldiv = 10'd220; 5'd10: ldiv = 10'd188; 5'd11: ldiv = 10'd156;
        5'd12: ldiv = 10'd124; 5'd13: ldiv = 10'd108; 5'd14: ldiv = 10'd92; 5'd15: ldiv = 10'd76;
        5'd16: ldiv = 10'd60;  5'd17: ldiv = 10'd52; 5'd18: ldiv = 10'd44; 5'd19: ldiv = 10'd36;
        5'd20: ldiv = 10'd28;  5'd21: ldiv = 10'd24; 5'd22: ldiv = 10'd20; 5'd23: ldiv = 10'd16;
        5'd24: ldiv = 10'd12;  5'd25: ldiv = 10'd10; 5'd26: ldiv = 10'd8;  5'd27: ldiv = 10'd6;
        5'd28: ldiv = 10'd4;   5'd29: ldiv = 10'd3;  5'd30: ldiv = 10'd2;  default: ldiv = 10'd1;
    endcase
    wire [9:0] lcnt1 = lq[9:0] + 10'd1;
    logic      lhit;                                       // of the channel being read, a clock later (used at NX)
    always_ff @(posedge clk) lhit <= lcnt1 >= ldiv;
    wire [7:0] lpx   = lph + 8'd64;
    wire [7:0] ptri  = (lpx[7] ? ~{lpx[6:0], 1'b0} : {lpx[6:0], 1'b0}) ^ 8'h80;
    wire [7:0] atri  = lph[7] ? ~{lph[6:0], 1'b0} : {lph[6:0], 1'b0};
    logic [7:0] pw, aw;
`ifndef NO_CUTS
    always_comb begin pw = 8'd0; aw = 8'd0; end
`else
    always_comb begin
        case (pws) 2'd0: pw = lph; 2'd1: pw = {lph[7], {7{~lph[7]}}}; 2'd2: pw = ptri; default: pw = lfsr[7:0]; endcase
        case (aws) 2'd0: aw = lph; 2'd1: aw = {8{lph[7]}};            2'd2: aw = atri; default: aw = lfsr[7:0]; endcase
    end
`endif

    // ---- level: envelope + total level + amplitude LFO, as exponent and mantissa. Free-running registers: every
    //      input is steady from C1 on and the first use (F4, V1) comes more than four clocks later
    wire [8:0]  alfo  = ad == 3'd0 ? 9'd0 : {aw, 1'b0} >> (3'd7 - ad);
    wire [3:0]  pl    = mono || pan[4] ? 4'd0 : pan[3:0];
    wire [3:0]  pr    = mono || !pan[4] ? 4'd0 : pan[3:0];
    logic [8:0]  alfo_r;
    logic [11:0] tls_r;
    logic [9:0]  att;
    logic [5:0]  shb, shm;
    wire  [11:0] att_s = tls_r + 12'(alfo_r);
    always_ff @(posedge clk) begin
        alfo_r <= alfo;
        tls_r  <= 12'(e_eg) + {R[10][15:8], 2'b00};
        att    <= voff ? 10'd0 : |att_s[11:10] ? 10'h3ff : att_s[9:0];
        shb    <= 6'd7 + 6'(att[9:6]) + 6'(4'd15 - disdl);
        shm    <= 6'd18 + 6'(att[9:6]) - 6'(il);
    end
    wire [6:0]  mant  = {1'b1, ~att[5:0]};
    wire [5:0]  shl   = shb + 6'(pl);
    wire [5:0]  shr   = shb + 6'(pr);

    // ---- the envelopes' step: the effective rate of the selected rate field and whether it steps at this sample,
    //      in three registered stages (rate, effective rate, step); rsel picks the filter envelope's rate field
    logic [4:0] rate, rate_r;
    logic       rsel;
    always_comb begin
        if (rsel) case (e_fs) 2'd0: rate = R[16][12:8]; 2'd1: rate = R[16][4:0]; 2'd2: rate = R[17][12:8]; default: rate = R[17][4:0]; endcase
        else      case (e_st1) 2'd0: rate = R[4][4:0];  2'd1: rate = R[4][10:6]; 2'd2: rate = R[4][15:11]; default: rate = R[5][4:0];  endcase
    end
    logic signed [7:0] rs;
    logic signed [5:0] ko_r;
    logic signed [6:0] rsum;
    logic [5:0] er, er_r;
    logic       stp_vc, stp_v;
    logic [2:0] stp_lgc, stp_lg;
    logic [3:0] esh;
    logic [2:0] eslot;
    logic       fast;
    always_comb begin
        rsum = 7'(ko_r) + $signed({2'b0, rate_r});
        rs = krs == 4'hf ? {2'b0, rate_r, 1'b0} : {rsum, fns[9]};
        er = rate_r == 5'd0 || rs < 0 ? 6'd0 : rs > 8'sh3c ? 6'h3c : rs[5:0];
        esh = 4'd12 - er_r[5:2];
        eslot = 3'(cnt >> esh);
        fast = 1'b0;
        stp_lgc = 3'd0;
        if (er_r < 6'd2) stp_vc = 1'b0;
        else if (er_r < 6'h30)
            stp_vc = (cnt[11:0] & ~(12'hfff << esh)) == 12'd0 &&
                     (!eslot[0] || (eslot == 3'd7 && er_r[1:0] >= 2'd1) || (eslot == 3'd3 && er_r[1:0] >= 2'd2) || (eslot == 3'd5 && er_r[1:0] == 2'd3));
        else begin
            stp_vc = !cnt[0];
            fast = (er_r[1:0] == 2'd1 && cnt[2:1] == 2'd0) || (er_r[1:0] == 2'd2 && !cnt[1]) || (er_r[1:0] == 2'd3 && cnt[2:1] != 2'd3);
            stp_lgc = 3'(er_r[3:2]) + 3'(fast);
        end
    end
    always_ff @(posedge clk) begin
        ko_r <= $signed({2'b0, krs}) + $signed({{2{oct[3]}}, oct});
        rate_r <= rate; er_r <= er; stp_v <= stp_vc; stp_lg <= stp_lgc;
    end

    // the amplitude envelope's step, a register stage (eg_r, st_r) and then the decay level and the end
    logic [10:0] eg_a, eg_s, eg_r;
    logic [1:0]  st_s, st_r, st_n;
    logic        dead;
    always_comb begin
        eg_a = {1'b0, e_eg} + ~{1'b0, e_eg >> (3'd4 - stp_lg)};
        eg_s = {1'b0, e_eg};
        st_s = e_st1;
        if (stp_v) begin
            if (e_st1 == 2'd0) begin
                eg_s = eg_a;
                if (eg_a[10] || eg_a == 11'd0) begin eg_s = 11'd0; st_s = 2'd1; end
            end else eg_s = {1'b0, e_eg} + (11'd1 << stp_lg);
        end
        st_n = st_r == 2'd1 && eg_r[10:5] >= {1'b0, dl} ? 2'd2 : st_r;
        dead = eg_r[10] || eg_r[9:6] == 4'hf;
    end
    always_ff @(posedge clk) begin eg_r <= eg_s; st_r <= st_s; end
    wire lp_n = wrapped || (lp_q && !(clr_pend && mon_me));

    // KYONB: the bit as the driver wrote it, cleared by the channel itself when its voice ends (the sample ran out without a loop,
    // or the amplitude envelope reached its end), as the original does: a driver that read it back (to key a voice off by writing the
    // register back with KYONEX) or that writes KYONEX for another channel does not key an ended voice on again. Two copies of one bit a
    // channel: one read by the engine, one by the register bus. The write of the bus has the port.
    wire        kb_set = rw_we && rw_reg == 5'd0 && rw_be[1];
    wire        kb_end = (st == E1 && dead) || st == CEND || (st == NX && kcl_r);       // the voice of channel ch has ended (a second try at NX)
    wire        kb_we  = kb_set || kb_end;
    wire  [5:0] kb_wa  = kb_set ? rw_ch : ch;
    wire        kb_d   = kb_set && rw_data[14];
    aica_ram #(1) u_kb  (.clk, .ra, .q(kyonb), .we(kb_we), .wa(kb_wa), .d(kb_d));
    aica_ram #(1) u_kb2 (.clk, .ra(kb_ch), .q(kb_q), .we(kb_we), .wa(kb_wa), .d(kb_d));
    always_ff @(posedge clk) kcl_r <= st == E1 ? dead : st == CEND ? 1'b1 : st == NX ? 1'b0 : kcl_r;


    // ---- the data path. The adder: res = x + yr or x - yr, x being t, 0, t saturated to 20 bits (ADPCM's pitch) or
    //      t's 9 top bits; its result goes to t, to the multiplier or to an accumulator. t is also loaded as it is
    //      (lx) and yr is loaded every time from a source, mostly the product shifted right by shn.
    typedef enum logic [3:0] {X_0, X_SA, X_CUR, X_POS, X_Y1, X_ACCL, X_ACCR, X_FEG, X_V} x_t;
    typedef enum logic [3:0] {Y_SH, Y_FRAC, Y_POS, Y_LEA, Y_LSA, Y_C, Y_PREV, Y_Y1, Y_Y2, Y_TGT, Y_STP, Y_TSH, Y_ADS, Y_V} y_t;
    typedef enum logic [1:0] {XM_T, XM_0, XM_SAT, XM_HI} xm_t;
    typedef enum logic [1:0] {A_RES, A_FNS, A_MP, A_T16} a_t;
    typedef enum logic [3:0] {B_OH, B_PW, B_FRAC, B_M9, B_Q, B_MANT, B_N, B_TAB, B_ONE} b_t;
    x_t xs;  y_t ys;  xm_t xm;  a_t am;  b_t bs;
    logic sub, lt, lx, ly, la, lb, lacl, lacr, ymute;
    logic [5:0] shn;
    logic [1:0] yc;
    logic signed [26:0] ma;
    logic signed [18:0] mb;
    logic signed [35:0] mp;
    logic signed [45:0] mfull;
    assign mfull = ma * mb;
    logic signed [26:0] x, yr, xv, yv, sh, res;
    logic [3:0] nib_c;
    logic [9:0] adtab;
    wire [7:0]  mbyte = ab0 ? md[15:8] : md[7:0];
    wire [15:0] v = fmt == 2'd0 ? (noise ? lfsr[15:0] : md) : fmt == 2'd1 ? {noise ? lfsr[7:0] : mbyte, 8'd0} : 16'd0;
    assign nib_c = noise ? lfsr[3:0] : nib ? mbyte[7:4] : mbyte[3:0];
    always_comb case (nq[2:0])
        3'd4: adtab = 10'd307; 3'd5: adtab = 10'd409; 3'd6: adtab = 10'd512; 3'd7: adtab = 10'd614; default: adtab = 10'd230;
    endcase
    assign sh = 27'(mp >>> shn);
    always_comb begin
        case (xs)
            X_SA:   xv = 27'(sa);
            X_CUR:  xv = 27'(signed'(curq));
            X_POS:  xv = 27'(posq);
`ifdef NO_CUTS
            X_Y1:   xv = 27'(signed'(y1q));
`endif
            X_ACCL: xv = 27'(accl);
            X_ACCR: xv = 27'(accr);
`ifdef NO_CUTS
            X_FEG:  xv = 27'(e_feg);
`endif
            X_V:    xv = 27'(signed'(v));
            default: xv = '0;
        endcase
        case (ys)
            Y_SH:   yv = ymute ? '0 : sh;
            Y_FRAC: yv = 27'(fracq);
            Y_POS:  yv = 27'(posq);
            Y_LEA:  yv = 27'(lea);
            Y_LSA:  yv = 27'(lsa);
            Y_C:    yv = 27'(yc);
            Y_PREV: yv = 27'(signed'(prevq));
`ifdef NO_CUTS
            Y_Y1:   yv = 27'(signed'(y1q));
            Y_Y2:   yv = 27'(signed'(y2q));
            Y_TGT:  yv = 27'(tgt);
            Y_STP:  yv = stp_v ? 27'd1 << stp_lg : '0;
`endif
            Y_TSH:  yv = fmt == 2'd0 ? {t[25:0], 1'b0} : fmt == 2'd2 ? {1'b0, t[26:1]} : t;
            Y_ADS:  yv = 27'(adsq);
            Y_V:    yv = 27'(signed'(v));
            default: yv = '0;
        endcase
        case (xm)
            XM_0:   x = '0;
            XM_SAT: x = satr ? 27'h0fffff : t;
            XM_HI:  x = 27'(t[26:18]);
            default: x = t;
        endcase
        res = sub ? x - yr : x + yr;
    end
    // the clamps (16 bits for samples, 127..24576 for the ADPCM step) work on the accumulator, a stage after the adder
    assign tc16 = !t[26] && |t[25:15] ? 16'h7fff : t[26] && !(&t[25:15]) ? 16'h8000 : t[15:0];
    assign tcst = t < 27'sd127 ? 15'd127 : t > 27'sd24576 ? 15'd24576 : t[14:0];
    always_ff @(posedge clk) begin
        if (lt) begin t <= res; satr <= fmt == 2'd2 && |res[26:20]; end
        else if (lx) t <= xv;
        if (ly) yr <= yv;
        if (la) case (am)
            A_FNS:  ma <= 27'(fns ^ 11'h400);
            A_MP:   ma <= mp[26:0];
`ifdef NO_CUTS
            A_T16:  ma <= 27'($signed(tc16));
`endif
            default: ma <= res;
        endcase
        if (lb) case (bs)
            B_OH:   mb <= 19'd1 << (oct ^ 4'h8);
            B_PW:   mb <= 19'(signed'(pw));
            B_FRAC: mb <= {1'b0, fracq};
`ifdef NO_CUTS
            B_M9:   mb <= {11'd1, e_feg[7:0]};
            B_Q:    mb <= 19'(qres);
`endif
            B_ONE:  mb <= 19'd1;
            B_MANT: mb <= 19'(mant);
            B_N:    mb <= 19'({nib_c[2:0], 1'b1});
            default: mb <= 19'(adtab);
        endcase
        mp <= mfull[35:0];
    end
    assign mem_addr = t[20:1];
    assign mix_sel = R[8][3:0];
    assign mix_val = yr[20:0];
    wire mem_need = !noise && fmt != 2'd3;
    wire mem_go = !mem_need || mem_ack;
    wire [1:0] fs_n = e_fs + 2'(reached && !e_fs[1]);
    wire [8:0] thi = t[26:18];

    // ---- the sequence. In the comments: t, y = the adder's operands as loaded by the states before
    st_t nx;
    always_comb begin
        xs = X_0; ys = Y_SH; xm = XM_T; am = A_RES; bs = B_OH; sub = 0;
        lt = 0; lx = 0; ly = 0; la = 0; lb = 0; lacl = 0; lacr = 0; ymute = 0; yc = 2'd1; rsel = 0;
        w_l = 0; w_frac = 0; w_pos = 0; w_prev = 0; w_cur = 0; w_ads = 0; w_lcur = 0; w_lstep = 0; w_e = 0; w_g = 0; w_y = 0;
        d_l = wrapped && !ended && lfore ? 18'd0 : {lph + 8'(lhit), lhit ? 10'd0 : lcnt1};
        d_frac = t[17:0]; d_prev = v; d_cur = v; d_ads = tcst;
        d_e = {!dead, lp_n, st_n, dead ? 10'h3ff : eg_r[9:0]};
        d_g = {fs_n, ovs ? tgt : t[12:0]};
        d_y = {tc16, y1q};
        mem_req = 0; mix_we = 0;
        nx = st;
        case (st)
            IDLE: if (tick_pend) nx = C0;
            // pitch: the step (FNS at its octave) through the multiplier, the pitch LFO's part, the fraction
            C0: begin
                if (!(act_q || kon_c)) nx = clr_pend && mon_me ? CCL : NX;
                else if (kon_c) begin
                    lx = 1; ly = 1; ys = Y_LSA;                                         // position 0
                    w_frac = 1; d_frac = '0; w_prev = 1; d_prev = '0; w_cur = 1; d_cur = '0; w_ads = 1; d_ads = 15'd127;
                    w_y = 1; d_y = '0;
                    nx = CLS;
                end else begin la = 1; am = A_FNS; lb = 1; bs = B_OH; nx = C1; end
            end
            C1: nx = C2;
`ifndef NO_CUTS
            C2: begin ly = 1; nx = C3; end                                              // y = the step (no LFO: no step x LFO wave)
            C3: begin xm = XM_0; lt = 1; ly = 1; ys = Y_FRAC; nx = C6; end
`else
            C2: begin ly = 1; la = 1; am = A_MP; lb = 1; bs = B_PW; nx = C3; end       // y = the step; step x LFO wave
            C3: begin xm = XM_0; lt = 1; if (pd != 3'd0) nx = C4; else begin ly = 1; ys = Y_FRAC; nx = C6; end end
            C4: begin ly = 1; nx = C5; end                                              // y = the LFO's part
            C5: begin lt = 1; ly = 1; ys = Y_FRAC; nx = C6; end
`endif
            C6: begin xm = XM_SAT; lt = 1; ly = 1; ys = Y_POS; nx = C7; end             // t = fraction + step
            C7: begin                                                                   // t = position + whole part
                w_frac = 1; lt = 1; ly = 1;
                if (adp) begin xm = XM_0; ys = thi == 9'd0 ? Y_LSA : Y_C; nx = thi == 9'd0 ? CLS : A0; end
                else begin
                    xm = XM_HI; ys = thi == 9'd0 ? Y_LSA : Y_LEA;
                    if (thi == 9'd1) begin w_prev = 1; d_prev = curq; end
                    nx = thi == 9'd0 ? CLS : C8;
                end
            end
            // the loop: past LEA goes back to LSA + the excess (and to LSA if that is past LEA again)
            C8: begin sub = 1; ly = 1; ys = Y_LSA; if (!res[26]) begin lt = loop; nx = loop ? C9 : CEND; end else nx = CLS; end
            C9: begin lt = 1; ly = 1; ys = Y_LEA; nx = C10; end
            C10: begin sub = 1; ly = 1; ys = Y_LSA; nx = !res[26] ? C11 : CLS; end
            C11: begin xm = XM_0; lt = 1; nx = CLS; end
            // t = the position, y = LSA. Then the sample's address, or straight to the interpolation
            CLS: begin
                w_pos = 1; sub = 1; lx = 1; ly = 1;
                if (kon_r || !advz) begin xs = X_SA; ys = Y_TSH; nx = CAD; end
                else begin xs = X_CUR; ys = Y_PREV; nx = CI0; end
            end
            CAD: begin lt = 1; ly = 1; ys = Y_C; yc = fmt == 2'd0 ? 2'd2 : 2'd1; nx = CM0; end
            CM0: begin
                mem_req = mem_need;
                if (mem_go) begin
                    if (fmt == 2'd2) begin lx = 1; xs = X_CUR; ly = 1; ys = Y_ADS; nx = D0; end
                    else nx = CM1;
                end
            end
            CM1: begin                                                                  // PCM: the sample, and the one before
                w_cur = 1;                                                              // it when more than one was skipped
                if (!kon_r && !adv1) begin sub = 1; lt = 1; nx = CM2; end
                else begin lx = 1; xs = X_V; ly = 1; ys = Y_PREV; nx = CI0; end
            end
            CM2: begin mem_req = mem_need; if (mem_go) nx = CM3; end
            CM3: begin w_prev = 1; lx = 1; xs = X_CUR; ly = 1; ys = Y_V; nx = CI0; end
            // interpolation: t = this sample, y = the one before; out = before + (this - before) * fraction
            CIL: begin lx = 1; xs = X_CUR; ly = 1; ys = Y_PREV; nx = CI0; end
            CI0: begin sub = 1; la = 1; lb = 1; bs = B_FRAC; nx = CI1; end
            CI1: begin xm = XM_0; lt = 1; nx = CI2; end
            CI2: begin ly = 1; nx = CI3; end
`ifndef NO_CUTS
            CI3: begin lt = 1; la = 1; ly = 1; lb = 1; bs = B_MANT; nx = V1; end
`else
            CI3: begin lt = 1; la = 1; ly = 1; ys = Y_Y1; if (lpoff) begin lb = 1; bs = B_MANT; nx = V1; end else nx = F0; end
`endif
            // ADPCM: one decoder step for each sample the position advances. t = the position, y = 1
            A0: begin w_prev = 1; d_prev = curq; lt = 1; ly = 1; ys = Y_LEA; nx = A1; end
            A1: begin sub = 1; ly = 1; ys = Y_LSA; nx = res[26] ? CLS : loop ? A2 : CEND; end
            A2: begin xm = XM_0; lt = 1; w_cur = 1; d_cur = lcurq; w_ads = 1; d_ads = lstepq; nx = A3; end
            A3: begin w_pos = 1; ly = 1; ys = Y_C; nx = acnt == 3'd1 ? CIL : A0; end
            ANX: begin
                lx = 1; ly = 1;
                if (acnt == 3'd1) begin xs = X_CUR; ys = Y_PREV; nx = CI0; end
                else begin xs = X_POS; ys = Y_C; nx = A0; end
            end
            D0: begin xm = XM_0; la = 1; lb = 1; bs = B_N; nx = D1; end                 // t = the decoder's value, y = its step
            D1: begin lb = 1; bs = B_TAB; nx = D2; end
            D2: begin ly = 1; nx = D3; end
            D3: begin sub = nq[3]; lt = 1; ly = 1; nx = D4; end
            D4: begin w_cur = 1; d_cur = tc16; w_lcur = eq_lsa; xm = XM_0; lt = 1; nx = D5; end
            D5: begin w_ads = 1; w_lstep = eq_lsa; nx = ANX; end
`ifdef NO_CUTS
            // the filter: y1 + f * (in - y1) + q * (y1 - y2). t = in, y = y1
            F0: begin sub = 1; la = 1; lb = 1; bs = B_M9; lx = 1; xs = X_Y1; ly = 1; ys = Y_Y2; nx = F1; end
            F1: begin sub = 1; la = 1; lb = 1; bs = B_Q; nx = F2; end
            F2: begin ly = 1; nx = F3; end
            F3: begin lt = 1; ly = 1; nx = F4; end
            F4: begin lt = 1; nx = F5; end
            F5: begin la = 1; am = A_T16; lb = 1; bs = B_MANT; nx = V1; end
`endif
            // level and sends: the product shifted three ways
            V1: begin w_y = !lpoff; nx = V2; end
            V2: begin ly = 1; ymute = disdl == 4'd0 || pl == 4'd15; lx = 1; xs = X_ACCL; nx = V3; end
`ifndef NO_CUTS
            V3: begin lacl = 1; ly = 1; ymute = disdl == 4'd0 || pr == 4'd15; lx = 1; xs = X_ACCR; nx = V4; end    // no filter envelope: its rate is not looked at (rsel stays 0)
`else
            V3: begin lacl = 1; ly = 1; ymute = disdl == 4'd0 || pr == 4'd15; lx = 1; xs = X_ACCR; rsel = 1; nx = V4; end
`endif
`ifndef NO_CUTS
            V4: begin lacr = 1; ly = 1; nx = V5; end
            V5: begin mix_we = il != 4'd0; nx = E1; end
            E1: begin w_e = 1; nx = NX; end                                             // the amplitude's envelope is ready in eg_r
`else
            V4: begin lacr = 1; ly = 1; lx = 1; xs = X_FEG; nx = V5; end
            V5: begin mix_we = il != 4'd0; ly = 1; ys = Y_TGT; nx = E1; end
            // the envelopes: the amplitude's is ready in eg_r; the filter's steps towards its target. t = it, y = target
            E1: begin w_e = 1; sub = 1; ly = 1; ys = Y_STP; nx = E2; end
            E2: begin sub = !fneg; lt = !fzero; ly = 1; ys = Y_TGT; nx = fzero ? E4 : E3; end
            E3: begin sub = 1; nx = E4; end
            E4: begin w_g = 1; nx = NX; end
`endif
            CEND: begin w_e = 1; d_e = {1'b0, 1'b1, e_st, 10'h3ff}; w_g = 1; d_g = {e_fs, e_feg}; nx = NX; end
            CCL: begin w_e = 1; d_e = {1'b0, 1'b0, eq[11:0]}; nx = NX; end
            NX: begin w_l = 1; nx = ch == 6'd63 ? FIN0 : C0; end
            // the two sums leave through the multiplier (times 1) and the shifter, so that the shifter has one source: the left
            // sum into t and the multiplier, the right one while the left is shifted, then each clamped from t into its output
            FIN0: begin lx = 1; xs = X_ACCL; ly = 1; ymute = 1; nx = FIN1; end          // t = left sum, y = 0
            FIN1: begin la = 1; lb = 1; bs = B_ONE; nx = FIN2; end                       // multiplier: left sum x 1
            FIN2: begin lx = 1; xs = X_ACCR; ly = 1; ymute = 1; nx = FIN3; end          // t = right sum, y = 0
            FIN3: begin la = 1; lb = 1; bs = B_ONE; ly = 1; nx = FIN4; end              // multiplier: right sum x 1; y = the left sum shifted
            FIN4: begin xm = XM_0; lt = 1; nx = FIN5; end                                // t = the left sum shifted
            FIN5: begin ly = 1; nx = FIN6; end                                           // y = the right sum shifted
            FIN6: begin xm = XM_0; lt = 1; nx = FIN7; end                                // t = the right sum shifted
            FIN7: nx = IDLE;
            RSTS: begin w_e = 1; d_e = 14'h0fff; w_g = 1; d_g = 15'h6000; nx = ch == 6'd63 ? IDLE : RSTS; end
            default: nx = IDLE;
        endcase
    end

    always_ff @(posedge clk) begin
        st <= nx;
        smp_valid <= 1'b0;
        if (tick) tick_pend <= 1'b1;
        if (rw_we && rw_reg == 5'd0 && rw_be[1] && rw_data[15]) kx_pend <= 1'b1;
        if (mon_clr) clr_pend <= 1'b1;
        if (lacl) accl <= res[22:0];
        if (lacr) accr <= res[22:0];
        case (st)                                           // the shift of the state that follows
            C1: shn <= 6'd0;
`ifdef NO_CUTS
            C3: shn <= 6'd17 - 6'(pd);
`endif
            CI1: shn <= 6'd18;
            D1: shn <= 6'd3;
            D2: shn <= 6'd8;
`ifdef NO_CUTS
            F1: shn <= 6'd9 + 6'(e_feg[12:8] ^ 5'h1f);
            F2: shn <= 6'd5;
`endif
            V1: shn <= shl;
            V2: shn <= shr;
            V3: shn <= shm;
            NX: shn <= 6'd15 - 6'(mvol);
            default: ;
        endcase
        case (st)
            IDLE: if (tick_pend) begin
                tick_pend <= tick;
                kx_now <= kx_pend;
                kx_pend <= rw_we && rw_reg == 5'd0 && rw_be[1] && rw_data[15];
                accl <= 23'(fx_l); accr <= 23'(fx_r);
            end
            C0: begin
                lfsr <= {lfsr[0] ^ lfsr[3], lfsr[16:1]};
                kon_r <= kon_c; koff_r <= koff_c; wrapped <= 1'b0; ended <= 1'b0; ge_lsa <= 1'b0; eq_lsa <= 1'b0;
                advz <= 1'b0; adv1 <= 1'b0; acnt <= 3'd1; adp <= fmt == 2'd2;
                e_st  <= kon_c ? 2'd0 : koff_c ? 2'd3 : eq[11:10];
                e_eg  <= kon_c ? 10'h280 : eq[9:0];
                e_fs  <= kon_c ? 2'd0 : koff_c ? 2'd3 : gq[14:13];
                e_feg <= kon_c ? R[11][12:0] : gq[12:0];
                if (mon_me) begin
                    mon_lp <= lp_q; mon_act <= act_q; mon_sgc <= eq[11:10]; mon_eg <= eq[9:0];
`ifndef NO_CUTS
                    mon_fs <= 2'd0; mon_feg <= 13'd0; mon_ca <= posq;
`else
                    mon_fs <= gq[14:13]; mon_feg <= gq[12:0]; mon_ca <= posq;
`endif
                end
            end
            C7: begin advz <= thi == 9'd0; adv1 <= thi == 9'd1; acnt <= t[20:18]; end
            C8, A1: if (!res[26]) wrapped <= 1'b1;
            CLS: begin ge_lsa <= !res[26]; eq_lsa <= res == '0; nib <= t[0]; end
            CM0, CM2: begin ab0 <= t[0]; if (mem_ack) md <= mem_data; end
            A2: begin ge_lsa <= 1'b1; eq_lsa <= 1'b0; end
            A3, ANX: acnt <= acnt - 3'd1;
            D0: nq <= nib_c;
            E1: begin fneg <= res[26]; fzero <= res == '0; if (mon_me) clr_pend <= mon_clr; end
`ifdef NO_CUTS
            E2: begin reached <= 1'b1; ovs <= 1'b0; end
            E3: begin reached <= res == '0 || res[26] != fneg; ovs <= res != '0 && res[26] != fneg; end
`endif
            CEND: begin ended <= 1'b1; if (mon_me) clr_pend <= mon_clr; end
            CCL: clr_pend <= mon_clr;
            NX: ch <= ch + 6'd1;
            FIN5: out_l <= mvol == 4'd0 ? 16'd0 : tc16;
            FIN7: begin out_r <= mvol == 4'd0 ? 16'd0 : tc16; smp_valid <= 1'b1; cnt <= cnt + 15'd1; end
            RSTS: ch <= ch + 6'd1;
            default: ;
        endcase
        if (rst) begin
            st <= RSTS; ch <= '0; tick_pend <= 1'b0; kx_pend <= 1'b0; kx_now <= 1'b0; clr_pend <= 1'b0; cnt <= '0;
            lfsr <= 17'd1; smp_valid <= 1'b0; out_l <= '0; out_r <= '0;
        end
    end
endmodule
