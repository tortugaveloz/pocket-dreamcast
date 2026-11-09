// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See VTOP.h for the primary calling header

#ifndef VERILATED_VTOP___024ROOT_H_
#define VERILATED_VTOP___024ROOT_H_  // guard

#include "verilated.h"


class VTOP__Syms;

class alignas(VL_CACHE_LINE_BYTES) VTOP___024root final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    VL_IN8(clk,0,0);
    VL_IN8(rst,0,0);
    VL_IN8(in_v,0,0);
    VL_IN8(in_sqrt,0,0);
    VL_IN8(in_rm,0,0);
    VL_IN8(in_dn,0,0);
    VL_OUT8(busy,0,0);
    VL_OUT8(out_v,0,0);
    VL_OUT8(out_flags,5,0);
    CData/*0:0*/ sh4_fpu_divsqrt__DOT__sp_v;
    CData/*5:0*/ sh4_fpu_divsqrt__DOT__sp_fl;
    CData/*0:0*/ sh4_fpu_divsqrt__DOT__s_r;
    CData/*2:0*/ sh4_fpu_divsqrt__DOT__st;
    CData/*0:0*/ sh4_fpu_divsqrt__DOT__sq;
    CData/*0:0*/ sh4_fpu_divsqrt__DOT__rm_r;
    CData/*0:0*/ sh4_fpu_divsqrt__DOT__s_q;
    CData/*0:0*/ sh4_fpu_divsqrt__DOT__rem_nz;
    CData/*4:0*/ sh4_fpu_divsqrt__DOT__cnt;
    CData/*0:0*/ sh4_fpu_divsqrt__DOT__ge;
    CData/*0:0*/ sh4_fpu_divsqrt__DOT__guard;
    CData/*0:0*/ sh4_fpu_divsqrt__DOT__sticky;
    CData/*5:0*/ sh4_fpu_divsqrt__DOT__fl_r;
    CData/*5:0*/ sh4_fpu_divsqrt__DOT__fl_o;
    CData/*0:0*/ sh4_fpu_divsqrt__DOT__spec;
    CData/*0:0*/ __VstlFirstIteration;
    CData/*0:0*/ __VicoFirstIteration;
    CData/*0:0*/ __Vtrigprevexpr___TOP__clk__0;
    CData/*0:0*/ __VactContinue;
    SData/*9:0*/ sh4_fpu_divsqrt__DOT__ex_r;
    SData/*9:0*/ sh4_fpu_divsqrt__DOT__ex_f;
    VL_IN(in_a,31,0);
    VL_IN(in_b,31,0);
    VL_OUT(out_res,31,0);
    IData/*31:0*/ sh4_fpu_divsqrt__DOT__sp_res;
    IData/*27:0*/ sh4_fpu_divsqrt__DOT__rem;
    IData/*26:0*/ sh4_fpu_divsqrt__DOT__q;
    IData/*23:0*/ sh4_fpu_divsqrt__DOT__dv;
    IData/*25:0*/ sh4_fpu_divsqrt__DOT__root;
    IData/*27:0*/ sh4_fpu_divsqrt__DOT__trial;
    IData/*27:0*/ sh4_fpu_divsqrt__DOT__rem_n;
    IData/*26:0*/ sh4_fpu_divsqrt__DOT__q_n;
    IData/*25:0*/ sh4_fpu_divsqrt__DOT__root_n;
    IData/*23:0*/ sh4_fpu_divsqrt__DOT__m24;
    IData/*31:0*/ sh4_fpu_divsqrt__DOT__res_r;
    IData/*31:0*/ sh4_fpu_divsqrt__DOT__res_o;
    IData/*31:0*/ __VactIterCount;
    QData/*51:0*/ sh4_fpu_divsqrt__DOT__rad;
    QData/*37:0*/ sh4_fpu_divsqrt__DOT__rp;
    VlTriggerVec<1> __VstlTriggered;
    VlTriggerVec<1> __VicoTriggered;
    VlTriggerVec<1> __VactTriggered;
    VlTriggerVec<1> __VnbaTriggered;

    // INTERNAL VARIABLES
    VTOP__Syms* const vlSymsp;

    // CONSTRUCTORS
    VTOP___024root(VTOP__Syms* symsp, const char* v__name);
    ~VTOP___024root();
    VL_UNCOPYABLE(VTOP___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
