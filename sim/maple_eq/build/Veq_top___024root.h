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
        VL_IN8(p_addr,7,2);
        VL_IN8(p_be,3,0);
        VL_IN8(pad_lt,7,0);
        VL_IN8(pad_rt,7,0);
        VL_IN8(pad_jx,7,0);
        VL_IN8(pad_jy,7,0);
        VL_IN8(pad_j2x,7,0);
        VL_IN8(pad_j2y,7,0);
        VL_OUT8(a_rd_req,0,0);
        VL_IN8(a_rd_ready,0,0);
        VL_IN8(a_rd_valid,0,0);
        VL_OUT8(a_wr_req,0,0);
        VL_OUT8(a_wr_be,7,0);
        VL_IN8(a_wr_ready,0,0);
        VL_OUT8(a_irq,0,0);
        VL_OUT8(b_rd_req,0,0);
        VL_IN8(b_rd_ready,0,0);
        VL_IN8(b_rd_valid,0,0);
        VL_OUT8(b_wr_req,0,0);
        VL_OUT8(b_wr_be,7,0);
        VL_IN8(b_wr_ready,0,0);
        VL_OUT8(b_irq,0,0);
        CData/*0:0*/ eq_top__DOT__ua__DOT__tsel;
        CData/*0:0*/ eq_top__DOT__ua__DOT__ena;
        CData/*0:0*/ eq_top__DOT__ua__DOT__busy;
        CData/*0:0*/ eq_top__DOT__ua__DOT__abort;
        CData/*0:0*/ eq_top__DOT__ua__DOT__start;
        CData/*0:0*/ eq_top__DOT__ua__DOT__wr;
        CData/*3:0*/ eq_top__DOT__ua__DOT__st;
        CData/*7:0*/ eq_top__DOT__ua__DOT__plen;
        CData/*7:0*/ eq_top__DOT__ua__DOT__port;
        CData/*0:0*/ eq_top__DOT__ua__DOT__last;
        CData/*7:0*/ eq_top__DOT__ua__DOT__r_code;
        CData/*7:0*/ eq_top__DOT__ua__DOT__r_dst;
        CData/*7:0*/ eq_top__DOT__ua__DOT__r_src;
        CData/*7:0*/ eq_top__DOT__ua__DOT__r_len;
        CData/*1:0*/ eq_top__DOT__ua__DOT__r_kind;
        CData/*4:0*/ eq_top__DOT__ua__DOT__beat;
        CData/*0:0*/ eq_top__DOT__ua__DOT__rq;
        CData/*0:0*/ eq_top__DOT__ua__DOT__rw_wait;
        CData/*0:0*/ eq_top__DOT__ua__DOT__rds;
        CData/*0:0*/ eq_top__DOT__ua__DOT__rdone;
        CData/*5:0*/ eq_top__DOT__ua__DOT__nwords;
        CData/*0:0*/ eq_top__DOT__ua__DOT__present;
        CData/*0:0*/ eq_top__DOT__ub__DOT__tsel;
        CData/*0:0*/ eq_top__DOT__ub__DOT__ena;
        CData/*0:0*/ eq_top__DOT__ub__DOT__busy;
        CData/*0:0*/ eq_top__DOT__ub__DOT__abort;
        CData/*0:0*/ eq_top__DOT__ub__DOT__start;
        CData/*6:0*/ eq_top__DOT__ub__DOT__ra;
        CData/*3:0*/ eq_top__DOT__ub__DOT__st;
        CData/*3:0*/ eq_top__DOT__ub__DOT__wret;
        CData/*7:0*/ eq_top__DOT__ub__DOT__plen;
        CData/*0:0*/ eq_top__DOT__ub__DOT__portz;
        CData/*0:0*/ eq_top__DOT__ub__DOT__last;
        CData/*3:0*/ eq_top__DOT__ub__DOT__fn;
        CData/*7:0*/ eq_top__DOT__ub__DOT__r_code;
        CData/*7:0*/ eq_top__DOT__ub__DOT__r_len;
        CData/*2:0*/ eq_top__DOT__ub__DOT__r_kind;
        CData/*7:0*/ eq_top__DOT__ub__DOT__wi;
    };
    struct {
        CData/*6:0*/ eq_top__DOT__ub__DOT__rbase;
        CData/*0:0*/ eq_top__DOT__ub__DOT__fmt_ok;
        CData/*5:0*/ eq_top__DOT__ub__DOT__bw_k;
        CData/*0:0*/ eq_top__DOT__ub__DOT__rq;
        CData/*0:0*/ eq_top__DOT__ub__DOT__rw_wait;
        CData/*0:0*/ eq_top__DOT__ub__DOT__rv;
        CData/*2:0*/ eq_top__DOT__ub__DOT__wsrc;
        CData/*0:0*/ eq_top__DOT__ub__DOT__wq;
        CData/*0:0*/ eq_top__DOT__ub__DOT__present;
        CData/*0:0*/ eq_top__DOT__ub__DOT__card;
        CData/*7:0*/ eq_top__DOT__ub__DOT__blk;
        CData/*1:0*/ eq_top__DOT__ub__DOT__phase;
        CData/*7:0*/ eq_top__DOT__ub__DOT__a_code;
        CData/*7:0*/ eq_top__DOT__ub__DOT__a_len;
        CData/*2:0*/ eq_top__DOT__ub__DOT__a_kind;
        CData/*6:0*/ eq_top__DOT__ub__DOT__a_rb;
        CData/*0:0*/ eq_top__DOT__ub__DOT__a_bw;
        CData/*0:0*/ eq_top__DOT__ub__DOT__w_card;
        CData/*2:0*/ eq_top__DOT__ub__DOT__w_src;
        CData/*7:0*/ __Vfunc_eq_top__DOT__ua__DOT__di_byte__5__Vfuncout;
        CData/*7:0*/ __Vfunc_eq_top__DOT__ua__DOT__di_byte__6__Vfuncout;
        CData/*7:0*/ __Vfunc_eq_top__DOT__ua__DOT__di_byte__7__Vfuncout;
        CData/*7:0*/ __Vfunc_eq_top__DOT__ua__DOT__di_byte__8__Vfuncout;
        CData/*7:0*/ __Vfunc_eq_top__DOT__ua__DOT__di_byte__11__Vfuncout;
        CData/*7:0*/ __Vfunc_eq_top__DOT__ua__DOT__di_byte__12__Vfuncout;
        CData/*7:0*/ __Vfunc_eq_top__DOT__ua__DOT__di_byte__13__Vfuncout;
        CData/*7:0*/ __Vfunc_eq_top__DOT__ua__DOT__di_byte__14__Vfuncout;
        CData/*0:0*/ __VstlFirstIteration;
        CData/*0:0*/ __VicoFirstIteration;
        CData/*0:0*/ __Vtrigprevexpr___TOP__clk__0;
        CData/*0:0*/ __VactContinue;
        VL_IN16(pad_btn,15,0);
        SData/*14:0*/ eq_top__DOT__ub__DOT__cbase;
        SData/*10:0*/ eq_top__DOT__ub__DOT__fb;
        SData/*14:0*/ eq_top__DOT__ub__DOT__bw_a;
        VL_IN(p_wdata,31,0);
        VL_OUT(a_rd_addr,23,3);
        VL_OUT(a_wr_addr,23,3);
        VL_OUT(b_rd_addr,23,3);
        VL_OUT(b_wr_addr,23,3);
        VL_OUT(a_rdata,31,0);
        VL_OUT(b_rdata,31,0);
        IData/*26:0*/ eq_top__DOT__ua__DOT__dma_addr;
        IData/*31:0*/ eq_top__DOT__ua__DOT__speed;
        IData/*31:0*/ eq_top__DOT__ua__DOT__prot;
        IData/*31:0*/ eq_top__DOT__ua__DOT__dma_new;
        IData/*26:0*/ eq_top__DOT__ua__DOT__ptr;
        IData/*26:0*/ eq_top__DOT__ua__DOT__recv;
        IData/*31:0*/ eq_top__DOT__ua__DOT__hdr;
        IData/*31:0*/ eq_top__DOT__ua__DOT__par0;
        IData/*31:0*/ eq_top__DOT__ua__DOT__cond1;
        IData/*31:0*/ eq_top__DOT__ua__DOT__cond2;
        IData/*26:0*/ eq_top__DOT__ua__DOT__raddr;
        IData/*31:0*/ eq_top__DOT__ua__DOT__rword;
        IData/*26:0*/ eq_top__DOT__ub__DOT__dma_addr;
        IData/*31:0*/ eq_top__DOT__ub__DOT__speed;
        IData/*31:0*/ eq_top__DOT__ub__DOT__prot;
        IData/*31:0*/ eq_top__DOT__ub__DOT__dma_new;
        IData/*31:0*/ eq_top__DOT__ub__DOT__rq_rom;
        IData/*21:0*/ eq_top__DOT__ub__DOT__ptr;
        IData/*21:0*/ eq_top__DOT__ub__DOT__recv;
        IData/*23:0*/ eq_top__DOT__ub__DOT__hdr;
        IData/*31:0*/ eq_top__DOT__ub__DOT__par1;
        IData/*21:0*/ eq_top__DOT__ub__DOT__raddr;
    };
    struct {
        IData/*31:0*/ eq_top__DOT__ub__DOT__rword;
        IData/*21:0*/ eq_top__DOT__ub__DOT__w_a;
        IData/*21:0*/ eq_top__DOT__ub__DOT__p_next;
        IData/*21:0*/ eq_top__DOT__ub__DOT__c_rd;
        IData/*21:0*/ eq_top__DOT__ub__DOT__c_wr;
        IData/*31:0*/ __Vfunc_eq_top__DOT__ua__DOT__ans_word__3__Vfuncout;
        IData/*31:0*/ __Vfunc_eq_top__DOT__ua__DOT__di_word__4__Vfuncout;
        IData/*31:0*/ __Vfunc_eq_top__DOT__ua__DOT__di_word__4__w;
        IData/*31:0*/ __Vfunc_eq_top__DOT__ua__DOT__di_byte__5__k;
        IData/*31:0*/ __Vfunc_eq_top__DOT__ua__DOT__di_byte__6__k;
        IData/*31:0*/ __Vfunc_eq_top__DOT__ua__DOT__di_byte__7__k;
        IData/*31:0*/ __Vfunc_eq_top__DOT__ua__DOT__di_byte__8__k;
        IData/*31:0*/ __Vfunc_eq_top__DOT__ua__DOT__ans_word__9__Vfuncout;
        IData/*31:0*/ __Vfunc_eq_top__DOT__ua__DOT__di_word__10__Vfuncout;
        IData/*31:0*/ __Vfunc_eq_top__DOT__ua__DOT__di_word__10__w;
        IData/*31:0*/ __Vfunc_eq_top__DOT__ua__DOT__di_byte__11__k;
        IData/*31:0*/ __Vfunc_eq_top__DOT__ua__DOT__di_byte__12__k;
        IData/*31:0*/ __Vfunc_eq_top__DOT__ua__DOT__di_byte__13__k;
        IData/*31:0*/ __Vfunc_eq_top__DOT__ua__DOT__di_byte__14__k;
        IData/*31:0*/ __VactIterCount;
        VL_IN64(a_rd_data,63,0);
        VL_OUT64(a_wr_data,63,0);
        VL_IN64(b_rd_data,63,0);
        VL_OUT64(b_wr_data,63,0);
        VlUnpacked<IData/*31:0*/, 128> eq_top__DOT__ub__DOT__rom;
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
