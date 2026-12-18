// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Veq_top.h for the primary calling header

#ifndef VERILATED_VEQ_TOP___024ROOT_H_
#define VERILATED_VEQ_TOP___024ROOT_H_  // guard

#include "verilated.h"


class Veq_top__Syms;

class alignas(VL_CACHE_LINE_BYTES) Veq_top___024root final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    // Anonymous structures to workaround compiler member-count bugs
    struct {
        VL_IN8(clk,0,0);
        VL_IN8(rst,0,0);
        VL_IN8(p_sel,0,0);
        VL_IN8(p_we,0,0);
        VL_IN8(p_rdone,0,0);
        VL_IN8(p_be,3,0);
        VL_IN8(m_rd_ready,0,0);
        VL_IN8(m_rd_valid,0,0);
        VL_IN8(m_wr_ready,0,0);
        VL_IN8(disc_present,0,0);
        VL_IN8(disc_done,0,0);
        VL_OUT8(a_hit,0,0);
        VL_OUT8(b_hit,0,0);
        VL_OUT8(a_icmd,0,0);
        VL_OUT8(b_icmd,0,0);
        VL_OUT8(a_idma,0,0);
        VL_OUT8(b_idma,0,0);
        VL_OUT8(a_rreq,0,0);
        VL_OUT8(b_rreq,0,0);
        VL_OUT8(a_wreq,0,0);
        VL_OUT8(b_wreq,0,0);
        VL_OUT8(a_dreq,0,0);
        VL_OUT8(b_dreq,0,0);
        VL_OUT8(a_dcnt,6,0);
        VL_OUT8(b_dcnt,6,0);
        CData/*7:0*/ eq_top__DOT__a__DOT__status;
        CData/*7:0*/ eq_top__DOT__a__DOT__error;
        CData/*7:0*/ eq_top__DOT__a__DOT__ireason;
        CData/*7:0*/ eq_top__DOT__a__DOT__secnum;
        CData/*7:0*/ eq_top__DOT__a__DOT__feat;
        CData/*7:0*/ eq_top__DOT__a__DOT__drvsel;
        CData/*0:0*/ eq_top__DOT__a__DOT__nien;
        CData/*0:0*/ eq_top__DOT__a__DOT__intrq;
        CData/*0:0*/ eq_top__DOT__a__DOT__dma_dir;
        CData/*0:0*/ eq_top__DOT__a__DOT__dma_en;
        CData/*0:0*/ eq_top__DOT__a__DOT__dma_go;
        CData/*0:0*/ eq_top__DOT__a__DOT__dma_busy;
        CData/*0:0*/ eq_top__DOT__a__DOT__dfin;
        CData/*0:0*/ eq_top__DOT__a__DOT__dwt;
        CData/*7:0*/ eq_top__DOT__a__DOT__dtype;
        CData/*7:0*/ eq_top__DOT__a__DOT__ntoc;
        CData/*7:0*/ eq_top__DOT__a__DOT__nsess;
        CData/*0:0*/ eq_top__DOT__a__DOT__pres_q;
        CData/*0:0*/ eq_top__DOT__a__DOT__w_v;
        CData/*3:0*/ eq_top__DOT__a__DOT__w_be;
        CData/*0:0*/ eq_top__DOT__a__DOT__ff_we;
        CData/*0:0*/ eq_top__DOT__a__DOT__br_go;
        CData/*0:0*/ eq_top__DOT__a__DOT__br_busy;
        CData/*0:0*/ eq_top__DOT__a__DOT__br_v;
        CData/*4:0*/ eq_top__DOT__a__DOT__g;
        CData/*2:0*/ eq_top__DOT__a__DOT__pw;
        CData/*0:0*/ eq_top__DOT__a__DOT__dflag;
        CData/*7:0*/ eq_top__DOT__a__DOT__op;
        CData/*0:0*/ eq_top__DOT__a__DOT__k_sect;
        CData/*2:0*/ eq_top__DOT__a__DOT__kconst;
        CData/*0:0*/ eq_top__DOT__a__DOT__o_fin0;
        CData/*0:0*/ eq_top__DOT__a__DOT__o_71;
        CData/*0:0*/ eq_top__DOT__a__DOT__o_11;
        CData/*0:0*/ eq_top__DOT__a__DOT__o_12;
        CData/*0:0*/ eq_top__DOT__a__DOT__o_13;
        CData/*0:0*/ eq_top__DOT__a__DOT__o_14;
        CData/*0:0*/ eq_top__DOT__a__DOT__o_15;
        CData/*0:0*/ eq_top__DOT__a__DOT__o_20;
        CData/*0:0*/ eq_top__DOT__a__DOT__o_30;
    };
    struct {
        CData/*0:0*/ eq_top__DOT__a__DOT__o_40;
        CData/*0:0*/ eq_top__DOT__a__DOT__f_11a;
        CData/*0:0*/ eq_top__DOT__a__DOT__f_11b;
        CData/*0:0*/ eq_top__DOT__a__DOT__f_toc;
        CData/*0:0*/ eq_top__DOT__a__DOT__f_ses;
        CData/*0:0*/ eq_top__DOT__a__DOT__f_scd;
        CData/*0:0*/ eq_top__DOT__a__DOT__scd_f0;
        CData/*7:0*/ eq_top__DOT__a__DOT__nbytes;
        CData/*6:0*/ eq_top__DOT__a__DOT__fleft;
        CData/*2:0*/ eq_top__DOT__a__DOT__fw;
        CData/*1:0*/ eq_top__DOT__a__DOT__bw;
        CData/*0:0*/ eq_top__DOT__a__DOT__ses_st;
        CData/*0:0*/ eq_top__DOT__a__DOT__ses_beat;
        CData/*1:0*/ eq_top__DOT__a__DOT__soffb;
        CData/*6:0*/ eq_top__DOT__a__DOT__win_n;
        CData/*0:0*/ eq_top__DOT__a__DOT__nw;
        CData/*0:0*/ eq_top__DOT__a__DOT__inw_q;
        CData/*0:0*/ eq_top__DOT__a__DOT____VdfgExtracted_h594646f7__0;
        CData/*7:0*/ eq_top__DOT__b__DOT__status;
        CData/*7:0*/ eq_top__DOT__b__DOT__error;
        CData/*7:0*/ eq_top__DOT__b__DOT__ireason;
        CData/*7:0*/ eq_top__DOT__b__DOT__secnum;
        CData/*7:0*/ eq_top__DOT__b__DOT__feat;
        CData/*7:0*/ eq_top__DOT__b__DOT__drvsel;
        CData/*0:0*/ eq_top__DOT__b__DOT__nien;
        CData/*0:0*/ eq_top__DOT__b__DOT__intrq;
        CData/*0:0*/ eq_top__DOT__b__DOT__dma_dir;
        CData/*0:0*/ eq_top__DOT__b__DOT__dma_en;
        CData/*0:0*/ eq_top__DOT__b__DOT__dma_go;
        CData/*0:0*/ eq_top__DOT__b__DOT__dma_busy;
        CData/*0:0*/ eq_top__DOT__b__DOT__dfin;
        CData/*0:0*/ eq_top__DOT__b__DOT__dwt;
        CData/*7:0*/ eq_top__DOT__b__DOT__dtype;
        CData/*7:0*/ eq_top__DOT__b__DOT__ntoc;
        CData/*7:0*/ eq_top__DOT__b__DOT__nsess;
        CData/*0:0*/ eq_top__DOT__b__DOT__pres_q;
        CData/*0:0*/ eq_top__DOT__b__DOT__ff_we;
        CData/*0:0*/ eq_top__DOT__b__DOT__br_go;
        CData/*0:0*/ eq_top__DOT__b__DOT__br_busy;
        CData/*0:0*/ eq_top__DOT__b__DOT__br_v;
        CData/*4:0*/ eq_top__DOT__b__DOT__g;
        CData/*2:0*/ eq_top__DOT__b__DOT__pw;
        CData/*0:0*/ eq_top__DOT__b__DOT__dflag;
        CData/*7:0*/ eq_top__DOT__b__DOT__op;
        CData/*0:0*/ eq_top__DOT__b__DOT__k_sect;
        CData/*2:0*/ eq_top__DOT__b__DOT__kconst;
        CData/*0:0*/ eq_top__DOT__b__DOT__o_fin0;
        CData/*0:0*/ eq_top__DOT__b__DOT__o_71;
        CData/*0:0*/ eq_top__DOT__b__DOT__o_11;
        CData/*0:0*/ eq_top__DOT__b__DOT__o_12;
        CData/*0:0*/ eq_top__DOT__b__DOT__o_13;
        CData/*0:0*/ eq_top__DOT__b__DOT__o_14;
        CData/*0:0*/ eq_top__DOT__b__DOT__o_15;
        CData/*0:0*/ eq_top__DOT__b__DOT__o_20;
        CData/*0:0*/ eq_top__DOT__b__DOT__o_30;
        CData/*0:0*/ eq_top__DOT__b__DOT__o_40;
        CData/*0:0*/ eq_top__DOT__b__DOT__f_11a;
        CData/*0:0*/ eq_top__DOT__b__DOT__f_11b;
        CData/*0:0*/ eq_top__DOT__b__DOT__f_toc;
        CData/*0:0*/ eq_top__DOT__b__DOT__f_ses;
        CData/*0:0*/ eq_top__DOT__b__DOT__f_scd;
        CData/*0:0*/ eq_top__DOT__b__DOT__scd_f0;
        CData/*7:0*/ eq_top__DOT__b__DOT__nbytes;
        CData/*6:0*/ eq_top__DOT__b__DOT__fleft;
    };
    struct {
        CData/*2:0*/ eq_top__DOT__b__DOT__fw;
        CData/*1:0*/ eq_top__DOT__b__DOT__bw;
        CData/*0:0*/ eq_top__DOT__b__DOT__ses_st;
        CData/*0:0*/ eq_top__DOT__b__DOT__ses_beat;
        CData/*1:0*/ eq_top__DOT__b__DOT__soffb;
        CData/*6:0*/ eq_top__DOT__b__DOT__win_n;
        CData/*0:0*/ eq_top__DOT__b__DOT__nw;
        CData/*0:0*/ eq_top__DOT__b__DOT__inw_q;
        CData/*7:0*/ __Vfunc_eq_top__DOT__a__DOT__scdb__0__Vfuncout;
        CData/*0:0*/ __Vfunc_eq_top__DOT__a__DOT__scdb__0__f0;
        CData/*7:0*/ __Vfunc_eq_top__DOT__a__DOT__cbyte__1__Vfuncout;
        CData/*2:0*/ __Vfunc_eq_top__DOT__a__DOT__cbyte__1__k;
        CData/*2:0*/ __Vfunc_eq_top__DOT__a__DOT__cbyte__1__i;
        CData/*7:0*/ __Vfunc_eq_top__DOT__a__DOT__scdb__2__Vfuncout;
        CData/*0:0*/ __Vfunc_eq_top__DOT__a__DOT__scdb__2__f0;
        CData/*7:0*/ __Vfunc_eq_top__DOT__a__DOT__cbyte__3__Vfuncout;
        CData/*2:0*/ __Vfunc_eq_top__DOT__a__DOT__cbyte__3__k;
        CData/*2:0*/ __Vfunc_eq_top__DOT__a__DOT__cbyte__3__i;
        CData/*7:0*/ __Vfunc_eq_top__DOT__b__DOT__scdb__21__Vfuncout;
        CData/*0:0*/ __Vfunc_eq_top__DOT__b__DOT__scdb__21__f0;
        CData/*7:0*/ __Vfunc_eq_top__DOT__b__DOT__cbyte__22__Vfuncout;
        CData/*2:0*/ __Vfunc_eq_top__DOT__b__DOT__cbyte__22__k;
        CData/*2:0*/ __Vfunc_eq_top__DOT__b__DOT__cbyte__22__i;
        CData/*7:0*/ __Vfunc_eq_top__DOT__b__DOT__scdb__23__Vfuncout;
        CData/*0:0*/ __Vfunc_eq_top__DOT__b__DOT__scdb__23__f0;
        CData/*7:0*/ __Vfunc_eq_top__DOT__b__DOT__cbyte__24__Vfuncout;
        CData/*2:0*/ __Vfunc_eq_top__DOT__b__DOT__cbyte__24__k;
        CData/*2:0*/ __Vfunc_eq_top__DOT__b__DOT__cbyte__24__i;
        CData/*0:0*/ __VstlFirstIteration;
        CData/*0:0*/ __VicoFirstIteration;
        CData/*0:0*/ __Vtrigprevexpr___TOP__clk__0;
        CData/*0:0*/ __VactContinue;
        VL_IN16(p_addr,11,2);
        VL_IN16(p_raddr,11,2);
        SData/*15:0*/ eq_top__DOT__a__DOT__cyl;
        SData/*9:0*/ eq_top__DOT__a__DOT__w_a;
        SData/*8:0*/ eq_top__DOT__a__DOT__wp;
        SData/*8:0*/ eq_top__DOT__a__DOT__rp;
        SData/*8:0*/ eq_top__DOT__a__DOT__fl;
        SData/*15:0*/ eq_top__DOT__a__DOT__fq;
        SData/*15:0*/ eq_top__DOT__a__DOT__ff_wd;
        SData/*15:0*/ eq_top__DOT__a__DOT__scnt;
        SData/*8:0*/ eq_top__DOT__a__DOT__sbeat;
        SData/*8:0*/ eq_top__DOT__a__DOT__beats_s;
        SData/*15:0*/ eq_top__DOT__a__DOT__pcnt;
        SData/*15:0*/ eq_top__DOT__a__DOT____Vlvbound_h6dc1c0af__0;
        SData/*15:0*/ eq_top__DOT__b__DOT__cyl;
        SData/*8:0*/ eq_top__DOT__b__DOT__wp;
        SData/*8:0*/ eq_top__DOT__b__DOT__rp;
        SData/*8:0*/ eq_top__DOT__b__DOT__fl;
        SData/*15:0*/ eq_top__DOT__b__DOT__fq;
        SData/*15:0*/ eq_top__DOT__b__DOT__ff_wd;
        SData/*15:0*/ eq_top__DOT__b__DOT__scnt;
        SData/*8:0*/ eq_top__DOT__b__DOT__sbeat;
        SData/*8:0*/ eq_top__DOT__b__DOT__beats_s;
        SData/*15:0*/ eq_top__DOT__b__DOT__pcnt;
        SData/*15:0*/ eq_top__DOT__b__DOT____Vlvbound_h6dc1c0af__0;
        SData/*8:0*/ __Vfunc_eq_top__DOT__a__DOT__scdb__0__n;
        SData/*8:0*/ __Vfunc_eq_top__DOT__a__DOT__scdb__2__n;
        SData/*8:0*/ __Vfunc_eq_top__DOT__b__DOT__scdb__21__n;
        SData/*8:0*/ __Vfunc_eq_top__DOT__b__DOT__scdb__23__n;
        VL_IN(p_wdata,31,0);
        VL_OUT(a_rdata,31,0);
        VL_OUT(b_rdata,31,0);
    };
    struct {
        VL_OUT(a_raddr,23,3);
        VL_OUT(b_raddr,23,3);
        VL_OUT(a_waddr,23,3);
        VL_OUT(b_waddr,23,3);
        VL_OUT(a_dfad,23,0);
        VL_OUT(b_dfad,23,0);
        IData/*23:0*/ eq_top__DOT__a__DOT__dma_a;
        IData/*31:0*/ eq_top__DOT__a__DOT__dma_len;
        IData/*21:0*/ eq_top__DOT__a__DOT__gd_lend;
        IData/*31:0*/ eq_top__DOT__a__DOT__gd_shown;
        IData/*31:0*/ eq_top__DOT__a__DOT__w_data;
        IData/*20:0*/ eq_top__DOT__a__DOT__br_a;
        VlWide<3>/*95:0*/ eq_top__DOT__a__DOT__pkt;
        IData/*20:0*/ eq_top__DOT__a__DOT__fa;
        IData/*23:0*/ eq_top__DOT__a__DOT__fad;
        IData/*23:0*/ eq_top__DOT__a__DOT__win_lo;
        IData/*20:0*/ eq_top__DOT__a__DOT__dma_wa;
        IData/*23:0*/ eq_top__DOT__a__DOT__pfad;
        IData/*18:0*/ eq_top__DOT__a__DOT__rbase;
        IData/*20:0*/ eq_top__DOT__a__DOT__sect_b;
        IData/*23:0*/ eq_top__DOT__b__DOT__dma_a;
        IData/*31:0*/ eq_top__DOT__b__DOT__dma_len;
        IData/*21:0*/ eq_top__DOT__b__DOT__gd_lend;
        IData/*31:0*/ eq_top__DOT__b__DOT__gd_shown;
        IData/*20:0*/ eq_top__DOT__b__DOT__br_a;
        VlWide<3>/*95:0*/ eq_top__DOT__b__DOT__pkt;
        IData/*20:0*/ eq_top__DOT__b__DOT__fa;
        IData/*23:0*/ eq_top__DOT__b__DOT__fad;
        IData/*23:0*/ eq_top__DOT__b__DOT__win_lo;
        IData/*20:0*/ eq_top__DOT__b__DOT__dma_wa;
        IData/*23:0*/ eq_top__DOT__b__DOT__pfad;
        IData/*18:0*/ eq_top__DOT__b__DOT__rbase;
        IData/*20:0*/ eq_top__DOT__b__DOT__sect_b;
        IData/*31:0*/ __VactIterCount;
        VL_IN64(m_rd_data,63,0);
        VL_OUT64(a_wdata,63,0);
        VL_OUT64(b_wdata,63,0);
        QData/*63:0*/ eq_top__DOT__a__DOT__br_q;
        QData/*63:0*/ eq_top__DOT__b__DOT__br_q;
        VlUnpacked<SData/*15:0*/, 256> eq_top__DOT__a__DOT__ff;
        VlUnpacked<CData/*7:0*/, 12> eq_top__DOT__a__DOT__pb;
        VlUnpacked<SData/*15:0*/, 256> eq_top__DOT__b__DOT__ff;
        VlUnpacked<CData/*7:0*/, 12> eq_top__DOT__b__DOT__pb;
    };
    VlTriggerVec<1> __VstlTriggered;
    VlTriggerVec<1> __VicoTriggered;
    VlTriggerVec<1> __VactTriggered;
    VlTriggerVec<1> __VnbaTriggered;

    // INTERNAL VARIABLES
    Veq_top__Syms* const vlSymsp;

    // CONSTRUCTORS
    Veq_top___024root(Veq_top__Syms* symsp, const char* v__name);
    ~Veq_top___024root();
    VL_UNCOPYABLE(Veq_top___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
