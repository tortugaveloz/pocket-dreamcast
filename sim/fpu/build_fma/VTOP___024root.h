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
        VL_IN8(in_op,1,0);
        VL_IN8(in_rm,0,0);
        VL_IN8(in_dn,0,0);
        VL_OUT8(out_v,0,0);
        VL_OUT8(out_flags,5,0);
        CData/*0:0*/ sh4_fpu_fma__DOT__has_c;
        CData/*2:0*/ sh4_fpu_fma__DOT__kc;
        CData/*0:0*/ sh4_fpu_fma__DOT__sp_v;
        CData/*5:0*/ sh4_fpu_fma__DOT__sp_fl;
        CData/*0:0*/ sh4_fpu_fma__DOT__sp_s;
        CData/*0:0*/ sh4_fpu_fma__DOT__sc_s;
        CData/*0:0*/ sh4_fpu_fma__DOT__v1;
        CData/*0:0*/ sh4_fpu_fma__DOT__sp1;
        CData/*0:0*/ sh4_fpu_fma__DOT__rm1;
        CData/*5:0*/ sh4_fpu_fma__DOT__spfl1;
        CData/*0:0*/ sh4_fpu_fma__DOT__s_p1;
        CData/*0:0*/ sh4_fpu_fma__DOT__s_c1;
        CData/*0:0*/ sh4_fpu_fma__DOT__cz1;
        CData/*7:0*/ sh4_fpu_fma__DOT__ec1;
        CData/*0:0*/ sh4_fpu_fma__DOT__v2;
        CData/*0:0*/ sh4_fpu_fma__DOT__sp2;
        CData/*0:0*/ sh4_fpu_fma__DOT__rm2;
        CData/*0:0*/ sh4_fpu_fma__DOT__s_p2;
        CData/*0:0*/ sh4_fpu_fma__DOT__s_c2;
        CData/*0:0*/ sh4_fpu_fma__DOT__cz2;
        CData/*5:0*/ sh4_fpu_fma__DOT__spfl2;
        CData/*7:0*/ sh4_fpu_fma__DOT__ec2;
        CData/*0:0*/ sh4_fpu_fma__DOT__v3a;
        CData/*0:0*/ sh4_fpu_fma__DOT__sp3a;
        CData/*0:0*/ sh4_fpu_fma__DOT__rm3a;
        CData/*0:0*/ sh4_fpu_fma__DOT__cz3a;
        CData/*0:0*/ sh4_fpu_fma__DOT__s_p3a;
        CData/*0:0*/ sh4_fpu_fma__DOT__s_c3a;
        CData/*5:0*/ sh4_fpu_fma__DOT__spfl3a;
        CData/*0:0*/ sh4_fpu_fma__DOT__v3;
        CData/*0:0*/ sh4_fpu_fma__DOT__sp3;
        CData/*0:0*/ sh4_fpu_fma__DOT__rm3;
        CData/*0:0*/ sh4_fpu_fma__DOT__cz3;
        CData/*0:0*/ sh4_fpu_fma__DOT__sw3;
        CData/*5:0*/ sh4_fpu_fma__DOT__spfl3;
        CData/*6:0*/ sh4_fpu_fma__DOT__d3;
        CData/*0:0*/ sh4_fpu_fma__DOT__s_p3;
        CData/*0:0*/ sh4_fpu_fma__DOT__s_c3;
        CData/*0:0*/ sh4_fpu_fma__DOT__swap;
        CData/*0:0*/ sh4_fpu_fma__DOT__v3b;
        CData/*0:0*/ sh4_fpu_fma__DOT__sp3b;
        CData/*0:0*/ sh4_fpu_fma__DOT__rm3b;
        CData/*0:0*/ sh4_fpu_fma__DOT__eff3b;
        CData/*0:0*/ sh4_fpu_fma__DOT__sl3b;
        CData/*5:0*/ sh4_fpu_fma__DOT__spfl3b;
        CData/*6:0*/ sh4_fpu_fma__DOT__d3b;
        CData/*0:0*/ sh4_fpu_fma__DOT__v4;
        CData/*0:0*/ sh4_fpu_fma__DOT__sp4;
        CData/*0:0*/ sh4_fpu_fma__DOT__rm4;
        CData/*0:0*/ sh4_fpu_fma__DOT__sl4;
        CData/*0:0*/ sh4_fpu_fma__DOT__eff4;
        CData/*5:0*/ sh4_fpu_fma__DOT__spfl4;
        CData/*0:0*/ sh4_fpu_fma__DOT__stk;
        CData/*0:0*/ sh4_fpu_fma__DOT__v4b;
        CData/*0:0*/ sh4_fpu_fma__DOT__sp4b;
        CData/*0:0*/ sh4_fpu_fma__DOT__rm4b;
    };
    struct {
        CData/*0:0*/ sh4_fpu_fma__DOT__sl4b;
        CData/*5:0*/ sh4_fpu_fma__DOT__spfl4b;
        CData/*0:0*/ sh4_fpu_fma__DOT__v5a;
        CData/*0:0*/ sh4_fpu_fma__DOT__sp5a;
        CData/*0:0*/ sh4_fpu_fma__DOT__rm5a;
        CData/*0:0*/ sh4_fpu_fma__DOT__sl5a;
        CData/*5:0*/ sh4_fpu_fma__DOT__spfl5a;
        CData/*6:0*/ sh4_fpu_fma__DOT__lz5a;
        CData/*6:0*/ sh4_fpu_fma__DOT__lz;
        CData/*0:0*/ sh4_fpu_fma__DOT__v5;
        CData/*0:0*/ sh4_fpu_fma__DOT__sp5;
        CData/*0:0*/ sh4_fpu_fma__DOT__rm5;
        CData/*0:0*/ sh4_fpu_fma__DOT__sl5;
        CData/*0:0*/ sh4_fpu_fma__DOT__zero5;
        CData/*5:0*/ sh4_fpu_fma__DOT__spfl5;
        CData/*0:0*/ sh4_fpu_fma__DOT__v6a;
        CData/*0:0*/ sh4_fpu_fma__DOT__sp6a;
        CData/*0:0*/ sh4_fpu_fma__DOT__rm6a;
        CData/*0:0*/ sh4_fpu_fma__DOT__sl6a;
        CData/*0:0*/ sh4_fpu_fma__DOT__zero6a;
        CData/*5:0*/ sh4_fpu_fma__DOT__spfl6a;
        CData/*0:0*/ sh4_fpu_fma__DOT__guard6a;
        CData/*0:0*/ sh4_fpu_fma__DOT__sticky6a;
        CData/*5:0*/ sh4_fpu_fma__DOT__fl6;
        CData/*2:0*/ __Vfunc_sh4_fpu_fma__DOT__kind__2__Vfuncout;
        CData/*0:0*/ __Vfunc_sh4_fpu_fma__DOT__kind__2__dn;
        CData/*7:0*/ __Vfunc_sh4_fpu_fma__DOT__kind__2__e;
        CData/*0:0*/ __VstlFirstIteration;
        CData/*0:0*/ __VicoFirstIteration;
        CData/*0:0*/ __Vtrigprevexpr___TOP__clk__0;
        CData/*0:0*/ __VactContinue;
        SData/*9:0*/ sh4_fpu_fma__DOT__ep1;
        SData/*9:0*/ sh4_fpu_fma__DOT__ep2;
        SData/*9:0*/ sh4_fpu_fma__DOT__ep3a;
        SData/*9:0*/ sh4_fpu_fma__DOT__ec3a;
        SData/*9:0*/ sh4_fpu_fma__DOT__ep3;
        SData/*9:0*/ sh4_fpu_fma__DOT__ec3;
        SData/*9:0*/ sh4_fpu_fma__DOT__dd;
        SData/*9:0*/ sh4_fpu_fma__DOT__el3b;
        SData/*9:0*/ sh4_fpu_fma__DOT__el4;
        SData/*9:0*/ sh4_fpu_fma__DOT__el4b;
        SData/*9:0*/ sh4_fpu_fma__DOT__el5a;
        SData/*9:0*/ sh4_fpu_fma__DOT__ex5;
        SData/*9:0*/ sh4_fpu_fma__DOT__ex6a;
        VL_IN(in_a,31,0);
        VL_IN(in_b,31,0);
        VL_IN(in_c,31,0);
        VL_OUT(out_res,31,0);
        IData/*31:0*/ sh4_fpu_fma__DOT__pa;
        IData/*31:0*/ sh4_fpu_fma__DOT__pb;
        IData/*31:0*/ sh4_fpu_fma__DOT__cc;
        IData/*31:0*/ sh4_fpu_fma__DOT__sp_res;
        IData/*31:0*/ sh4_fpu_fma__DOT__spres1;
        IData/*23:0*/ sh4_fpu_fma__DOT__ma1;
        IData/*23:0*/ sh4_fpu_fma__DOT__mb1;
        IData/*23:0*/ sh4_fpu_fma__DOT__mc1;
        IData/*31:0*/ sh4_fpu_fma__DOT__spres2;
        IData/*23:0*/ sh4_fpu_fma__DOT__mc2;
        IData/*31:0*/ sh4_fpu_fma__DOT__spres3a;
        IData/*31:0*/ sh4_fpu_fma__DOT__spres3;
        IData/*31:0*/ sh4_fpu_fma__DOT__spres3b;
        IData/*31:0*/ sh4_fpu_fma__DOT__spres4;
        VlWide<4>/*100:0*/ sh4_fpu_fma__DOT__ll4;
        VlWide<4>/*100:0*/ sh4_fpu_fma__DOT__ss4;
    };
    struct {
        VlWide<4>/*99:0*/ sh4_fpu_fma__DOT__ssh;
        IData/*31:0*/ sh4_fpu_fma__DOT__spres4b;
        VlWide<4>/*100:0*/ sh4_fpu_fma__DOT__d4b;
        IData/*31:0*/ sh4_fpu_fma__DOT__spres5a;
        VlWide<4>/*100:0*/ sh4_fpu_fma__DOT__d5a;
        IData/*31:0*/ sh4_fpu_fma__DOT__spres5;
        VlWide<4>/*100:0*/ sh4_fpu_fma__DOT__dn5;
        IData/*31:0*/ sh4_fpu_fma__DOT__spres6a;
        IData/*23:0*/ sh4_fpu_fma__DOT__m24_6a;
        IData/*31:0*/ sh4_fpu_fma__DOT__res6;
        IData/*31:0*/ __Vfunc_sh4_fpu_fma__DOT__kind__2__x;
        IData/*22:0*/ __Vfunc_sh4_fpu_fma__DOT__kind__2__f;
        IData/*31:0*/ __VactIterCount;
        QData/*47:0*/ sh4_fpu_fma__DOT__pm2;
        QData/*47:0*/ sh4_fpu_fma__DOT__pn3a;
        QData/*47:0*/ sh4_fpu_fma__DOT__cn3a;
        QData/*47:0*/ sh4_fpu_fma__DOT__pn3;
        QData/*47:0*/ sh4_fpu_fma__DOT__cn3;
        QData/*47:0*/ sh4_fpu_fma__DOT__l3b;
        QData/*47:0*/ sh4_fpu_fma__DOT__s3b;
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
