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
    // Anonymous structures to workaround compiler member-count bugs
    struct {
        VL_IN8(clk,0,0);
        VL_IN8(rst,0,0);
        VL_IN8(in_v,0,0);
        VL_IN8(in_rm,0,0);
        VL_IN8(in_dn,0,0);
        VL_OUT8(out_v,0,0);
        VL_OUT8(out_flags,5,0);
        VL_OUT8(ready,0,0);
        CData/*0:0*/ sh4_fpu_dot__DOT__v1;
        CData/*0:0*/ sh4_fpu_dot__DOT__rm1;
        CData/*0:0*/ sh4_fpu_dot__DOT__sp_v;
        CData/*5:0*/ sh4_fpu_dot__DOT__sp_fl;
        CData/*0:0*/ sh4_fpu_dot__DOT__v2;
        CData/*0:0*/ sh4_fpu_dot__DOT__sp2;
        CData/*0:0*/ sh4_fpu_dot__DOT__rm2;
        CData/*5:0*/ sh4_fpu_dot__DOT__spfl2;
        CData/*0:0*/ sh4_fpu_dot__DOT__v3;
        CData/*0:0*/ sh4_fpu_dot__DOT__sp3;
        CData/*0:0*/ sh4_fpu_dot__DOT__rm3;
        CData/*5:0*/ sh4_fpu_dot__DOT__spfl3;
        CData/*0:0*/ sh4_fpu_dot__DOT__v4;
        CData/*0:0*/ sh4_fpu_dot__DOT__sp4;
        CData/*0:0*/ sh4_fpu_dot__DOT__rm4;
        CData/*5:0*/ sh4_fpu_dot__DOT__spfl4;
        CData/*0:0*/ sh4_fpu_dot__DOT__v5;
        CData/*0:0*/ sh4_fpu_dot__DOT__sp5;
        CData/*0:0*/ sh4_fpu_dot__DOT__rm5;
        CData/*5:0*/ sh4_fpu_dot__DOT__spfl5;
        CData/*0:0*/ sh4_fpu_dot__DOT__v6;
        CData/*0:0*/ sh4_fpu_dot__DOT__sp6;
        CData/*0:0*/ sh4_fpu_dot__DOT__rm6;
        CData/*5:0*/ sh4_fpu_dot__DOT__spfl6;
        CData/*0:0*/ sh4_fpu_dot__DOT__v7;
        CData/*0:0*/ sh4_fpu_dot__DOT__sp7;
        CData/*0:0*/ sh4_fpu_dot__DOT__rm7;
        CData/*5:0*/ sh4_fpu_dot__DOT__spfl7;
        CData/*0:0*/ sh4_fpu_dot__DOT__v8;
        CData/*0:0*/ sh4_fpu_dot__DOT__sp8;
        CData/*0:0*/ sh4_fpu_dot__DOT__rm8;
        CData/*0:0*/ sh4_fpu_dot__DOT__s8;
        CData/*0:0*/ sh4_fpu_dot__DOT__z8;
        CData/*5:0*/ sh4_fpu_dot__DOT__spfl8;
        CData/*0:0*/ sh4_fpu_dot__DOT__v9;
        CData/*0:0*/ sh4_fpu_dot__DOT__sp9;
        CData/*0:0*/ sh4_fpu_dot__DOT__rm9;
        CData/*0:0*/ sh4_fpu_dot__DOT__s9;
        CData/*0:0*/ sh4_fpu_dot__DOT__z9;
        CData/*5:0*/ sh4_fpu_dot__DOT__spfl9;
        CData/*5:0*/ sh4_fpu_dot__DOT__lz9;
        CData/*5:0*/ sh4_fpu_dot__DOT__lzc;
        CData/*0:0*/ sh4_fpu_dot__DOT__v10;
        CData/*0:0*/ sh4_fpu_dot__DOT__sp10;
        CData/*0:0*/ sh4_fpu_dot__DOT__rm10;
        CData/*0:0*/ sh4_fpu_dot__DOT__s10;
        CData/*0:0*/ sh4_fpu_dot__DOT__z10;
        CData/*5:0*/ sh4_fpu_dot__DOT__spfl10;
        CData/*0:0*/ __VstlFirstIteration;
        CData/*0:0*/ __VicoFirstIteration;
        CData/*0:0*/ __Vtrigprevexpr___TOP__clk__0;
        CData/*0:0*/ __VactContinue;
        SData/*9:0*/ sh4_fpu_dot__DOT__emax4;
        SData/*9:0*/ sh4_fpu_dot__DOT__emx;
        SData/*9:0*/ sh4_fpu_dot__DOT__emax5;
        SData/*9:0*/ sh4_fpu_dot__DOT__emax6;
    };
    struct {
        SData/*9:0*/ sh4_fpu_dot__DOT__emax7;
        SData/*9:0*/ sh4_fpu_dot__DOT__emax8;
        SData/*9:0*/ sh4_fpu_dot__DOT__emax9;
        SData/*9:0*/ sh4_fpu_dot__DOT__ex10;
        VL_INW(in_x,127,0,4);
        VL_INW(in_y,127,0,4);
        VL_OUT(out_res,31,0);
        IData/*31:0*/ sh4_fpu_dot__DOT__sp_res;
        IData/*31:0*/ sh4_fpu_dot__DOT__spres2;
        IData/*31:0*/ sh4_fpu_dot__DOT__spres3;
        IData/*31:0*/ sh4_fpu_dot__DOT__spres4;
        IData/*31:0*/ sh4_fpu_dot__DOT__spres5;
        IData/*31:0*/ sh4_fpu_dot__DOT__spres6;
        IData/*31:0*/ sh4_fpu_dot__DOT__spres7;
        IData/*31:0*/ sh4_fpu_dot__DOT__spres8;
        IData/*31:0*/ sh4_fpu_dot__DOT__spres9;
        IData/*31:0*/ sh4_fpu_dot__DOT__spres10;
        IData/*31:0*/ __VactIterCount;
        QData/*53:0*/ sh4_fpu_dot__DOT__s01;
        QData/*53:0*/ sh4_fpu_dot__DOT__s23;
        QData/*53:0*/ sh4_fpu_dot__DOT__sum7;
        QData/*53:0*/ sh4_fpu_dot__DOT__mg8;
        QData/*53:0*/ sh4_fpu_dot__DOT__mg9;
        QData/*53:0*/ sh4_fpu_dot__DOT__mag10;
        QData/*37:0*/ sh4_fpu_dot__DOT__rp;
        VlUnpacked<IData/*31:0*/, 4> sh4_fpu_dot__DOT__x;
        VlUnpacked<IData/*31:0*/, 4> sh4_fpu_dot__DOT__y;
        VlUnpacked<CData/*2:0*/, 4> sh4_fpu_dot__DOT__kx;
        VlUnpacked<CData/*2:0*/, 4> sh4_fpu_dot__DOT__ky;
        VlUnpacked<CData/*2:0*/, 4> sh4_fpu_dot__DOT__kx1;
        VlUnpacked<CData/*2:0*/, 4> sh4_fpu_dot__DOT__ky1;
        VlUnpacked<CData/*0:0*/, 4> sh4_fpu_dot__DOT__sg1;
        VlUnpacked<IData/*23:0*/, 4> sh4_fpu_dot__DOT__mx1;
        VlUnpacked<IData/*23:0*/, 4> sh4_fpu_dot__DOT__my1;
        VlUnpacked<SData/*9:0*/, 4> sh4_fpu_dot__DOT__ep1;
        VlUnpacked<CData/*0:0*/, 4> sh4_fpu_dot__DOT__ps1;
        VlUnpacked<CData/*0:0*/, 4> sh4_fpu_dot__DOT__pz1;
        VlUnpacked<CData/*0:0*/, 4> sh4_fpu_dot__DOT__pinf;
        VlUnpacked<QData/*47:0*/, 4> sh4_fpu_dot__DOT__pm2;
        VlUnpacked<SData/*9:0*/, 4> sh4_fpu_dot__DOT__ep2;
        VlUnpacked<CData/*0:0*/, 4> sh4_fpu_dot__DOT__ps2;
        VlUnpacked<CData/*0:0*/, 4> sh4_fpu_dot__DOT__pz2;
        VlUnpacked<QData/*47:0*/, 4> sh4_fpu_dot__DOT__pn3;
        VlUnpacked<SData/*9:0*/, 4> sh4_fpu_dot__DOT__en3;
        VlUnpacked<CData/*0:0*/, 4> sh4_fpu_dot__DOT__ps3;
        VlUnpacked<CData/*0:0*/, 4> sh4_fpu_dot__DOT__pz3;
        VlUnpacked<QData/*47:0*/, 4> sh4_fpu_dot__DOT__pn4;
        VlUnpacked<SData/*9:0*/, 4> sh4_fpu_dot__DOT__en4;
        VlUnpacked<CData/*0:0*/, 4> sh4_fpu_dot__DOT__ps4;
        VlUnpacked<CData/*0:0*/, 4> sh4_fpu_dot__DOT__pz4;
        VlUnpacked<QData/*51:0*/, 4> sh4_fpu_dot__DOT__al5;
        VlUnpacked<CData/*0:0*/, 4> sh4_fpu_dot__DOT__ps5;
        VlUnpacked<QData/*51:0*/, 4> sh4_fpu_dot__DOT__al_c;
        VlUnpacked<SData/*9:0*/, 4> sh4_fpu_dot__DOT__sh;
        VlUnpacked<QData/*53:0*/, 4> sh4_fpu_dot__DOT__t;
    };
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
