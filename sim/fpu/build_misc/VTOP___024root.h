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
    VL_IN8(in_op,1,0);
    VL_IN8(in_rm,0,0);
    VL_IN8(in_dn,0,0);
    VL_OUT8(out_v,0,0);
    VL_OUT8(out_flags,5,0);
    VL_OUT8(out_t,0,0);
    CData/*0:0*/ sh4_fpu_misc__DOT__v1;
    CData/*0:0*/ sh4_fpu_misc__DOT__fs1;
    CData/*0:0*/ sh4_fpu_misc__DOT__rm1;
    CData/*1:0*/ sh4_fpu_misc__DOT__op1;
    CData/*2:0*/ sh4_fpu_misc__DOT__cls1;
    CData/*0:0*/ sh4_fpu_misc__DOT__t1;
    CData/*5:0*/ sh4_fpu_misc__DOT__fl1;
    CData/*0:0*/ sh4_fpu_misc__DOT__a_nan;
    CData/*0:0*/ sh4_fpu_misc__DOT__b_nan;
    CData/*0:0*/ sh4_fpu_misc__DOT__a_snan;
    CData/*0:0*/ sh4_fpu_misc__DOT__b_snan;
    CData/*0:0*/ sh4_fpu_misc__DOT__eq;
    CData/*0:0*/ sh4_fpu_misc__DOT__gt;
    CData/*0:0*/ sh4_fpu_misc__DOT__v2;
    CData/*0:0*/ sh4_fpu_misc__DOT__fs2;
    CData/*0:0*/ sh4_fpu_misc__DOT__rm2;
    CData/*1:0*/ sh4_fpu_misc__DOT__op2;
    CData/*5:0*/ sh4_fpu_misc__DOT__lz2;
    CData/*2:0*/ sh4_fpu_misc__DOT__cls2;
    CData/*0:0*/ sh4_fpu_misc__DOT__t2;
    CData/*5:0*/ sh4_fpu_misc__DOT__fl2;
    CData/*0:0*/ sh4_fpu_misc__DOT__a_zero2;
    CData/*5:0*/ sh4_fpu_misc__DOT__lzc;
    CData/*0:0*/ sh4_fpu_misc__DOT__v3;
    CData/*0:0*/ sh4_fpu_misc__DOT__fs3;
    CData/*0:0*/ sh4_fpu_misc__DOT__rm3;
    CData/*1:0*/ sh4_fpu_misc__DOT__op3;
    CData/*5:0*/ sh4_fpu_misc__DOT__lz3;
    CData/*5:0*/ sh4_fpu_misc__DOT__fl3;
    CData/*5:0*/ sh4_fpu_misc__DOT__tfl3;
    CData/*0:0*/ sh4_fpu_misc__DOT__t3;
    CData/*0:0*/ sh4_fpu_misc__DOT__a_zero3;
    CData/*5:0*/ sh4_fpu_misc__DOT__t_fl;
    CData/*0:0*/ __VstlFirstIteration;
    CData/*0:0*/ __VicoFirstIteration;
    CData/*0:0*/ __Vtrigprevexpr___TOP__clk__0;
    CData/*0:0*/ __VactContinue;
    VL_IN(in_a,31,0);
    VL_IN(in_b,31,0);
    VL_OUT(out_res,31,0);
    IData/*31:0*/ sh4_fpu_misc__DOT__mag1;
    IData/*31:0*/ sh4_fpu_misc__DOT__a1;
    IData/*31:0*/ sh4_fpu_misc__DOT__mag2;
    IData/*31:0*/ sh4_fpu_misc__DOT__mi2;
    IData/*31:0*/ sh4_fpu_misc__DOT__sh3;
    IData/*31:0*/ sh4_fpu_misc__DOT__tr3;
    IData/*31:0*/ sh4_fpu_misc__DOT__t_res;
    IData/*31:0*/ __VactIterCount;
    QData/*37:0*/ sh4_fpu_misc__DOT__rp_f;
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
