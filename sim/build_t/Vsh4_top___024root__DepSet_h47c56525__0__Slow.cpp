// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vsh4_top.h for the primary calling header

#include "Vsh4_top__pch.h"
#include "Vsh4_top__Syms.h"
#include "Vsh4_top___024root.h"

#ifdef VL_DEBUG
VL_ATTR_COLD void Vsh4_top___024root___dump_triggers__stl(Vsh4_top___024root* vlSelf);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vsh4_top___024root___eval_triggers__stl(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___eval_triggers__stl\n"); );
    // Body
    vlSelf->__VstlTriggered.set(0U, (IData)(vlSelf->__VstlFirstIteration));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vsh4_top___024root___dump_triggers__stl(vlSelf);
    }
#endif
}

extern const VlWide<9>/*287:0*/ Vsh4_top__ConstPool__CONST_h8599945e_0;

VL_ATTR_COLD void Vsh4_top___024root___stl_sequent__TOP__1(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___stl_sequent__TOP__1\n"); );
    // Init
    VlWide<9>/*257:0*/ sh4_top__DOT__core__DOT__d_ent;
    VL_ZERO_W(258, sh4_top__DOT__core__DOT__d_ent);
    VlWide<9>/*257:0*/ sh4_top__DOT__core__DOT__ib0_z;
    VL_ZERO_W(258, sh4_top__DOT__core__DOT__ib0_z);
    VlWide<9>/*257:0*/ sh4_top__DOT__core__DOT__ib0_y;
    VL_ZERO_W(258, sh4_top__DOT__core__DOT__ib0_y);
    VlWide<9>/*257:0*/ sh4_top__DOT__core__DOT__ib1_w1;
    VL_ZERO_W(258, sh4_top__DOT__core__DOT__ib1_w1);
    VlWide<9>/*257:0*/ sh4_top__DOT__core__DOT__ib1_w0;
    VL_ZERO_W(258, sh4_top__DOT__core__DOT__ib1_w0);
    VlWide<9>/*257:0*/ sh4_top__DOT__core__DOT__ib0_x;
    VL_ZERO_W(258, sh4_top__DOT__core__DOT__ib0_x);
    VlWide<5>/*151:0*/ sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu;
    VL_ZERO_W(152, sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu);
    CData/*2:0*/ __Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__Vfuncout = 0;
    VlWide<5>/*151:0*/ __Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__uu;
    VL_ZERO_W(152, __Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__uu);
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__pr;
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__pr = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__dbl;
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__dbl = 0;
    SData/*11:0*/ __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__Vfuncout = 0;
    VlWide<5>/*151:0*/ __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__u;
    VL_ZERO_W(152, __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__u);
    SData/*11:0*/ __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__mk;
    __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__mk = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__4__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__phys__4__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__4__r;
    __Vfunc_sh4_top__DOT__core__DOT__phys__4__r = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__4__bank;
    __Vfunc_sh4_top__DOT__core__DOT__phys__4__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__4__b;
    __Vfunc_sh4_top__DOT__core__DOT__phys__4__b = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__5__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__phys__5__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__5__r;
    __Vfunc_sh4_top__DOT__core__DOT__phys__5__r = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__5__bank;
    __Vfunc_sh4_top__DOT__core__DOT__phys__5__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__5__b;
    __Vfunc_sh4_top__DOT__core__DOT__phys__5__b = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__6__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__phys__6__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__6__r;
    __Vfunc_sh4_top__DOT__core__DOT__phys__6__r = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__6__bank;
    __Vfunc_sh4_top__DOT__core__DOT__phys__6__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__6__b;
    __Vfunc_sh4_top__DOT__core__DOT__phys__6__b = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__7__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__phys__7__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__7__r;
    __Vfunc_sh4_top__DOT__core__DOT__phys__7__r = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__7__bank;
    __Vfunc_sh4_top__DOT__core__DOT__phys__7__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__7__b;
    __Vfunc_sh4_top__DOT__core__DOT__phys__7__b = 0;
    VlWide<9>/*257:0*/ __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__Vfuncout;
    VL_ZERO_W(258, __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__Vfuncout);
    VlWide<9>/*257:0*/ __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__base;
    VL_ZERO_W(258, __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__base);
    VlWide<5>/*151:0*/ __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su;
    VL_ZERO_W(152, __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su);
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__sl;
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__sl = 0;
    CData/*2:0*/ __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__stp;
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__stp = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__bank;
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__pr;
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__pr = 0;
    VlWide<9>/*257:0*/ __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r;
    VL_ZERO_W(258, __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r);
    CData/*2:0*/ __Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__Vfuncout = 0;
    VlWide<5>/*151:0*/ __Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__uu;
    VL_ZERO_W(152, __Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__uu);
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__pr;
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__pr = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__dbl;
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__dbl = 0;
    SData/*11:0*/ __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__Vfuncout = 0;
    VlWide<5>/*151:0*/ __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__u;
    VL_ZERO_W(152, __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__u);
    SData/*11:0*/ __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__mk;
    __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__mk = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__11__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__phys__11__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__11__r;
    __Vfunc_sh4_top__DOT__core__DOT__phys__11__r = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__11__bank;
    __Vfunc_sh4_top__DOT__core__DOT__phys__11__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__11__b;
    __Vfunc_sh4_top__DOT__core__DOT__phys__11__b = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__12__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__phys__12__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__12__r;
    __Vfunc_sh4_top__DOT__core__DOT__phys__12__r = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__12__bank;
    __Vfunc_sh4_top__DOT__core__DOT__phys__12__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__12__b;
    __Vfunc_sh4_top__DOT__core__DOT__phys__12__b = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__13__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__phys__13__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__13__r;
    __Vfunc_sh4_top__DOT__core__DOT__phys__13__r = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__13__bank;
    __Vfunc_sh4_top__DOT__core__DOT__phys__13__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__13__b;
    __Vfunc_sh4_top__DOT__core__DOT__phys__13__b = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__14__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__phys__14__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__14__r;
    __Vfunc_sh4_top__DOT__core__DOT__phys__14__r = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__14__bank;
    __Vfunc_sh4_top__DOT__core__DOT__phys__14__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__14__b;
    __Vfunc_sh4_top__DOT__core__DOT__phys__14__b = 0;
    VlWide<9>/*257:0*/ __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__Vfuncout;
    VL_ZERO_W(258, __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__Vfuncout);
    VlWide<9>/*257:0*/ __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__base;
    VL_ZERO_W(258, __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__base);
    VlWide<5>/*151:0*/ __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su;
    VL_ZERO_W(152, __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su);
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__sl;
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__sl = 0;
    CData/*2:0*/ __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__stp;
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__stp = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__bank;
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__pr;
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__pr = 0;
    VlWide<9>/*257:0*/ __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r;
    VL_ZERO_W(258, __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r);
    CData/*2:0*/ __Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__Vfuncout = 0;
    VlWide<5>/*151:0*/ __Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__uu;
    VL_ZERO_W(152, __Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__uu);
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__pr;
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__pr = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__dbl;
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__dbl = 0;
    SData/*11:0*/ __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__Vfuncout = 0;
    VlWide<5>/*151:0*/ __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__u;
    VL_ZERO_W(152, __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__u);
    SData/*11:0*/ __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__mk;
    __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__mk = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__18__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__phys__18__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__18__r;
    __Vfunc_sh4_top__DOT__core__DOT__phys__18__r = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__18__bank;
    __Vfunc_sh4_top__DOT__core__DOT__phys__18__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__18__b;
    __Vfunc_sh4_top__DOT__core__DOT__phys__18__b = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__19__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__phys__19__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__19__r;
    __Vfunc_sh4_top__DOT__core__DOT__phys__19__r = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__19__bank;
    __Vfunc_sh4_top__DOT__core__DOT__phys__19__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__19__b;
    __Vfunc_sh4_top__DOT__core__DOT__phys__19__b = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__20__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__phys__20__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__20__r;
    __Vfunc_sh4_top__DOT__core__DOT__phys__20__r = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__20__bank;
    __Vfunc_sh4_top__DOT__core__DOT__phys__20__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__20__b;
    __Vfunc_sh4_top__DOT__core__DOT__phys__20__b = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__21__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__phys__21__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__21__r;
    __Vfunc_sh4_top__DOT__core__DOT__phys__21__r = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__21__bank;
    __Vfunc_sh4_top__DOT__core__DOT__phys__21__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__21__b;
    __Vfunc_sh4_top__DOT__core__DOT__phys__21__b = 0;
    // Body
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__pr 
        = (1U & (vlSelf->sh4_top__DOT__core__DOT__fpscr_o 
                 >> 0x13U));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__bank 
        = vlSelf->sh4_top__DOT__core__DOT__bk;
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__stp 
        = (7U & ((IData)(1U) + ((vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                 << 0x1fU) | (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                              >> 1U))));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__sl 
        = vlSymsp->TOP__sh4_top__DOT__core__DOT__decs.seq_last;
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[0U] 
        = vlSymsp->TOP__sh4_top__DOT__core__DOT__decs.__PVT__s[0U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[1U] 
        = vlSymsp->TOP__sh4_top__DOT__core__DOT__decs.__PVT__s[1U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[2U] 
        = vlSymsp->TOP__sh4_top__DOT__core__DOT__decs.__PVT__s[2U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[3U] 
        = vlSymsp->TOP__sh4_top__DOT__core__DOT__decs.__PVT__s[3U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[4U] 
        = vlSymsp->TOP__sh4_top__DOT__core__DOT__decs.__PVT__s[4U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__base[0U] 
        = vlSelf->sh4_top__DOT__core__DOT__ib0[0U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__base[1U] 
        = vlSelf->sh4_top__DOT__core__DOT__ib0[1U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__base[2U] 
        = vlSelf->sh4_top__DOT__core__DOT__ib0[2U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__base[3U] 
        = vlSelf->sh4_top__DOT__core__DOT__ib0[3U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__base[4U] 
        = vlSelf->sh4_top__DOT__core__DOT__ib0[4U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__base[5U] 
        = vlSelf->sh4_top__DOT__core__DOT__ib0[5U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__base[6U] 
        = vlSelf->sh4_top__DOT__core__DOT__ib0[6U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__base[7U] 
        = vlSelf->sh4_top__DOT__core__DOT__ib0[7U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__base[8U] 
        = vlSelf->sh4_top__DOT__core__DOT__ib0[8U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[0U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__base[0U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[1U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__base[1U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[2U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__base[2U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[3U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__base[3U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[4U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__base[4U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[5U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__base[5U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[6U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__base[6U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[7U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__base[7U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[8U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__base[8U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[0U] 
        = ((0x7fffffffU & __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[0U]) 
           | (__Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[0U] 
              << 0x1fU));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[1U] 
        = ((__Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[0U] 
            >> 1U) | (__Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[1U] 
                      << 0x1fU));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[2U] 
        = ((__Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[1U] 
            >> 1U) | (__Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[2U] 
                      << 0x1fU));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[3U] 
        = ((__Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[2U] 
            >> 1U) | (__Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[3U] 
                      << 0x1fU));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[4U] 
        = ((__Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[3U] 
            >> 1U) | (__Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[4U] 
                      << 0x1fU));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[5U] 
        = ((0xff800000U & __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[5U]) 
           | (__Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[4U] 
              >> 1U));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[0U] 
        = ((0xfffffff0U & __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[0U]) 
           | (((IData)(__Vfunc_sh4_top__DOT__core__DOT__mk_step__8__stp) 
               << 1U) | (IData)(__Vfunc_sh4_top__DOT__core__DOT__mk_step__8__sl)));
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__pr 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__pr;
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__uu[0U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[0U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__uu[1U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[1U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__uu[2U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[2U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__uu[3U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[3U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__uu[4U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[4U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__dbl 
        = ((IData)(__Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__pr) 
           & (((((((((1U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__uu[0U] 
                                      >> 0x11U))) | 
                     (2U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__uu[0U] 
                                      >> 0x11U)))) 
                    | (3U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__uu[0U] 
                                       >> 0x11U)))) 
                   | (4U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__uu[0U] 
                                      >> 0x11U)))) 
                  | (9U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__uu[0U] 
                                     >> 0x11U)))) | 
                 (5U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__uu[0U] 
                                  >> 0x11U)))) | (6U 
                                                  == 
                                                  (0x1fU 
                                                   & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__uu[0U] 
                                                      >> 0x11U)))) 
               | (8U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__uu[0U] 
                                  >> 0x11U)))) | (0x15U 
                                                  == 
                                                  (0x1fU 
                                                   & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__uu[0U] 
                                                      >> 0x11U)))));
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__Vfuncout 
        = ((((0xbU == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__uu[0U] 
                                >> 0x11U))) | (0xcU 
                                               == (0x1fU 
                                                   & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__uu[0U] 
                                                      >> 0x11U)))) 
            << 2U) | (((IData)(__Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__dbl) 
                       << 1U) | (0x19U == (0x1fU & 
                                           (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__uu[0U] 
                                            >> 0x11U)))));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[6U] 
        = ((0xffffe3ffU & __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[6U]) 
           | ((IData)(__Vfunc_sh4_top__DOT__core__DOT__mk_frf__9__Vfuncout) 
              << 0xaU));
    __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__u[0U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[0U];
    __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__u[1U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[1U];
    __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__u[2U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[2U];
    __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__u[3U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[3U];
    __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__u[4U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[4U];
    __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__mk = 0U;
    if ((0x400U & __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__u[1U])) {
        __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__mk 
            = (0xfffU & ((IData)(__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__mk) 
                         | ((IData)(1U) << (0xfU & 
                                            (__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__u[1U] 
                                             >> 0xcU)))));
    }
    if (((IData)((0U != (0xc000000U & __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__u[1U]))) 
         & ((5U == (7U & (__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__u[1U] 
                          >> 0x14U))) | (6U == (7U 
                                                & (__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__u[1U] 
                                                   >> 0x14U)))))) {
        __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__mk 
            = (2U | (IData)(__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__mk));
    }
    if ((IData)((0x9c0U == (0xbc0U & __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__u[4U])))) {
        __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__mk 
            = (0x200U | (IData)(__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__mk));
    }
    if ((IData)((0xa80U == (0xbc0U & __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__u[4U])))) {
        __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__mk 
            = (0x18U | (IData)(__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__mk));
    }
    if (((__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__u[0U] 
          >> 0x17U) & (((7U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__u[0U] 
                                         >> 0x11U))) 
                        | (0x14U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__u[0U] 
                                              >> 0x11U)))) 
                       | (0x13U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__u[0U] 
                                             >> 0x11U)))))) {
        __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__mk 
            = (0x400U | (IData)(__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__mk));
    }
    __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__Vfuncout 
        = __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__mk;
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[5U] 
        = ((0x3fffffffU & __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[5U]) 
           | ((IData)(__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__Vfuncout) 
              << 0x1eU));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[6U] 
        = ((0xfffffc00U & __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[6U]) 
           | ((IData)(__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__10__Vfuncout) 
              >> 2U));
    __Vfunc_sh4_top__DOT__core__DOT__phys__11__bank 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__bank;
    __Vfunc_sh4_top__DOT__core__DOT__phys__11__r = 
        (0x3fU & ((__Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[4U] 
                   << 1U) | (__Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[3U] 
                             >> 0x1fU)));
    __Vfunc_sh4_top__DOT__core__DOT__phys__11__b = 
        (1U & ((0x20U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__11__r))
                ? (~ (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__11__bank))
                : (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__11__bank)));
    __Vfunc_sh4_top__DOT__core__DOT__phys__11__Vfuncout 
        = (0x1fU & ((0x10U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__11__r))
                     ? ((IData)(0x18U) + (1U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__11__r)))
                     : ((8U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__11__r))
                         ? ((IData)(0x10U) + (7U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__11__r)))
                         : (((IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__11__b) 
                             << 3U) | (7U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__11__r))))));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[0U] 
        = ((0x83ffffffU & __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[0U]) 
           | ((IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__11__Vfuncout) 
              << 0x1aU));
    __Vfunc_sh4_top__DOT__core__DOT__phys__12__bank 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__bank;
    __Vfunc_sh4_top__DOT__core__DOT__phys__12__r = 
        (0x3fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[3U] 
                  >> 0x19U));
    __Vfunc_sh4_top__DOT__core__DOT__phys__12__b = 
        (1U & ((0x20U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__12__r))
                ? (~ (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__12__bank))
                : (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__12__bank)));
    __Vfunc_sh4_top__DOT__core__DOT__phys__12__Vfuncout 
        = (0x1fU & ((0x10U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__12__r))
                     ? ((IData)(0x18U) + (1U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__12__r)))
                     : ((8U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__12__r))
                         ? ((IData)(0x10U) + (7U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__12__r)))
                         : (((IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__12__b) 
                             << 3U) | (7U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__12__r))))));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[0U] 
        = ((0xfc1fffffU & __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[0U]) 
           | ((IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__12__Vfuncout) 
              << 0x15U));
    __Vfunc_sh4_top__DOT__core__DOT__phys__13__bank 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__bank;
    __Vfunc_sh4_top__DOT__core__DOT__phys__13__r = 
        (0x3fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[3U] 
                  >> 0x10U));
    __Vfunc_sh4_top__DOT__core__DOT__phys__13__b = 
        (1U & ((0x20U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__13__r))
                ? (~ (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__13__bank))
                : (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__13__bank)));
    __Vfunc_sh4_top__DOT__core__DOT__phys__13__Vfuncout 
        = (0x1fU & ((0x10U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__13__r))
                     ? ((IData)(0x18U) + (1U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__13__r)))
                     : ((8U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__13__r))
                         ? ((IData)(0x10U) + (7U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__13__r)))
                         : (((IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__13__b) 
                             << 3U) | (7U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__13__r))))));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[0U] 
        = ((0xffff07ffU & __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[0U]) 
           | ((IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__13__Vfuncout) 
              << 0xbU));
    __Vfunc_sh4_top__DOT__core__DOT__phys__14__bank 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__bank;
    __Vfunc_sh4_top__DOT__core__DOT__phys__14__r = 
        (0x3fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[3U] 
                  >> 9U));
    __Vfunc_sh4_top__DOT__core__DOT__phys__14__b = 
        (1U & ((0x20U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__14__r))
                ? (~ (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__14__bank))
                : (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__14__bank)));
    __Vfunc_sh4_top__DOT__core__DOT__phys__14__Vfuncout 
        = (0x1fU & ((0x10U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__14__r))
                     ? ((IData)(0x18U) + (1U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__14__r)))
                     : ((8U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__14__r))
                         ? ((IData)(0x10U) + (7U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__14__r)))
                         : (((IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__14__b) 
                             << 3U) | (7U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__14__r))))));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[0U] 
        = ((0xfffff83fU & __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[0U]) 
           | ((IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__14__Vfuncout) 
              << 6U));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[5U] 
        = ((0xe7ffffffU & __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[5U]) 
           | ((((5U == (7U & (__Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[1U] 
                              >> 0x14U))) | (6U == 
                                             (7U & 
                                              (__Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[1U] 
                                               >> 0x14U))))
                ? 1U : ((7U == (7U & (__Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[1U] 
                                      >> 0x14U))) ? 2U
                         : 0U)) << 0x1bU));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[5U] 
        = ((0xf8ffffffU & __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[5U]) 
           | (((0x400000U & __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[1U])
                ? ((0x100000U & __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[1U])
                    ? 1U : 2U) : ((0x200000U & __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[1U])
                                   ? ((0x100000U & 
                                       __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__su[1U])
                                       ? 1U : 3U) : 0U)) 
              << 0x18U));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__Vfuncout[0U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[0U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__Vfuncout[1U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[1U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__Vfuncout[2U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[2U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__Vfuncout[3U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[3U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__Vfuncout[4U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[4U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__Vfuncout[5U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[5U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__Vfuncout[6U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[6U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__Vfuncout[7U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[7U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__Vfuncout[8U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__r[8U];
    vlSelf->sh4_top__DOT__core__DOT__sx_ent[0U] = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__Vfuncout[0U];
    vlSelf->sh4_top__DOT__core__DOT__sx_ent[1U] = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__Vfuncout[1U];
    vlSelf->sh4_top__DOT__core__DOT__sx_ent[2U] = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__Vfuncout[2U];
    vlSelf->sh4_top__DOT__core__DOT__sx_ent[3U] = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__Vfuncout[3U];
    vlSelf->sh4_top__DOT__core__DOT__sx_ent[4U] = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__Vfuncout[4U];
    vlSelf->sh4_top__DOT__core__DOT__sx_ent[5U] = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__Vfuncout[5U];
    vlSelf->sh4_top__DOT__core__DOT__sx_ent[6U] = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__Vfuncout[6U];
    vlSelf->sh4_top__DOT__core__DOT__sx_ent[7U] = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__Vfuncout[7U];
    vlSelf->sh4_top__DOT__core__DOT__sx_ent[8U] = __Vfunc_sh4_top__DOT__core__DOT__mk_step__8__Vfuncout[8U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__pr 
        = (1U & (vlSelf->sh4_top__DOT__core__DOT__fpscr_o 
                 >> 0x13U));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__bank 
        = vlSelf->sh4_top__DOT__core__DOT__bk;
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__stp 
        = (7U & ((IData)(2U) + ((vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                 << 0x1fU) | (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                              >> 1U))));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__sl 
        = vlSymsp->TOP__sh4_top__DOT__core__DOT__decs2.seq_last;
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[0U] 
        = vlSymsp->TOP__sh4_top__DOT__core__DOT__decs2.__PVT__s[0U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[1U] 
        = vlSymsp->TOP__sh4_top__DOT__core__DOT__decs2.__PVT__s[1U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[2U] 
        = vlSymsp->TOP__sh4_top__DOT__core__DOT__decs2.__PVT__s[2U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[3U] 
        = vlSymsp->TOP__sh4_top__DOT__core__DOT__decs2.__PVT__s[3U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[4U] 
        = vlSymsp->TOP__sh4_top__DOT__core__DOT__decs2.__PVT__s[4U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__base[0U] 
        = vlSelf->sh4_top__DOT__core__DOT__ib0[0U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__base[1U] 
        = vlSelf->sh4_top__DOT__core__DOT__ib0[1U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__base[2U] 
        = vlSelf->sh4_top__DOT__core__DOT__ib0[2U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__base[3U] 
        = vlSelf->sh4_top__DOT__core__DOT__ib0[3U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__base[4U] 
        = vlSelf->sh4_top__DOT__core__DOT__ib0[4U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__base[5U] 
        = vlSelf->sh4_top__DOT__core__DOT__ib0[5U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__base[6U] 
        = vlSelf->sh4_top__DOT__core__DOT__ib0[6U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__base[7U] 
        = vlSelf->sh4_top__DOT__core__DOT__ib0[7U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__base[8U] 
        = vlSelf->sh4_top__DOT__core__DOT__ib0[8U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[0U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__base[0U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[1U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__base[1U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[2U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__base[2U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[3U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__base[3U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[4U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__base[4U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[5U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__base[5U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[6U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__base[6U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[7U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__base[7U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[8U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__base[8U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[0U] 
        = ((0x7fffffffU & __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[0U]) 
           | (__Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[0U] 
              << 0x1fU));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[1U] 
        = ((__Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[0U] 
            >> 1U) | (__Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[1U] 
                      << 0x1fU));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[2U] 
        = ((__Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[1U] 
            >> 1U) | (__Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[2U] 
                      << 0x1fU));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[3U] 
        = ((__Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[2U] 
            >> 1U) | (__Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[3U] 
                      << 0x1fU));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[4U] 
        = ((__Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[3U] 
            >> 1U) | (__Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[4U] 
                      << 0x1fU));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[5U] 
        = ((0xff800000U & __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[5U]) 
           | (__Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[4U] 
              >> 1U));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[0U] 
        = ((0xfffffff0U & __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[0U]) 
           | (((IData)(__Vfunc_sh4_top__DOT__core__DOT__mk_step__15__stp) 
               << 1U) | (IData)(__Vfunc_sh4_top__DOT__core__DOT__mk_step__15__sl)));
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__pr 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__pr;
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__uu[0U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[0U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__uu[1U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[1U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__uu[2U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[2U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__uu[3U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[3U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__uu[4U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[4U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__dbl 
        = ((IData)(__Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__pr) 
           & (((((((((1U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__uu[0U] 
                                      >> 0x11U))) | 
                     (2U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__uu[0U] 
                                      >> 0x11U)))) 
                    | (3U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__uu[0U] 
                                       >> 0x11U)))) 
                   | (4U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__uu[0U] 
                                      >> 0x11U)))) 
                  | (9U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__uu[0U] 
                                     >> 0x11U)))) | 
                 (5U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__uu[0U] 
                                  >> 0x11U)))) | (6U 
                                                  == 
                                                  (0x1fU 
                                                   & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__uu[0U] 
                                                      >> 0x11U)))) 
               | (8U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__uu[0U] 
                                  >> 0x11U)))) | (0x15U 
                                                  == 
                                                  (0x1fU 
                                                   & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__uu[0U] 
                                                      >> 0x11U)))));
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__Vfuncout 
        = ((((0xbU == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__uu[0U] 
                                >> 0x11U))) | (0xcU 
                                               == (0x1fU 
                                                   & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__uu[0U] 
                                                      >> 0x11U)))) 
            << 2U) | (((IData)(__Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__dbl) 
                       << 1U) | (0x19U == (0x1fU & 
                                           (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__uu[0U] 
                                            >> 0x11U)))));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[6U] 
        = ((0xffffe3ffU & __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[6U]) 
           | ((IData)(__Vfunc_sh4_top__DOT__core__DOT__mk_frf__16__Vfuncout) 
              << 0xaU));
    __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__u[0U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[0U];
    __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__u[1U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[1U];
    __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__u[2U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[2U];
    __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__u[3U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[3U];
    __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__u[4U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[4U];
    __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__mk = 0U;
    if ((0x400U & __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__u[1U])) {
        __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__mk 
            = (0xfffU & ((IData)(__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__mk) 
                         | ((IData)(1U) << (0xfU & 
                                            (__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__u[1U] 
                                             >> 0xcU)))));
    }
    if (((IData)((0U != (0xc000000U & __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__u[1U]))) 
         & ((5U == (7U & (__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__u[1U] 
                          >> 0x14U))) | (6U == (7U 
                                                & (__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__u[1U] 
                                                   >> 0x14U)))))) {
        __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__mk 
            = (2U | (IData)(__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__mk));
    }
    if ((IData)((0x9c0U == (0xbc0U & __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__u[4U])))) {
        __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__mk 
            = (0x200U | (IData)(__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__mk));
    }
    if ((IData)((0xa80U == (0xbc0U & __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__u[4U])))) {
        __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__mk 
            = (0x18U | (IData)(__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__mk));
    }
    if (((__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__u[0U] 
          >> 0x17U) & (((7U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__u[0U] 
                                         >> 0x11U))) 
                        | (0x14U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__u[0U] 
                                              >> 0x11U)))) 
                       | (0x13U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__u[0U] 
                                             >> 0x11U)))))) {
        __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__mk 
            = (0x400U | (IData)(__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__mk));
    }
    __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__Vfuncout 
        = __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__mk;
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[5U] 
        = ((0x3fffffffU & __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[5U]) 
           | ((IData)(__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__Vfuncout) 
              << 0x1eU));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[6U] 
        = ((0xfffffc00U & __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[6U]) 
           | ((IData)(__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__17__Vfuncout) 
              >> 2U));
    __Vfunc_sh4_top__DOT__core__DOT__phys__18__bank 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__bank;
    __Vfunc_sh4_top__DOT__core__DOT__phys__18__r = 
        (0x3fU & ((__Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[4U] 
                   << 1U) | (__Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[3U] 
                             >> 0x1fU)));
    __Vfunc_sh4_top__DOT__core__DOT__phys__18__b = 
        (1U & ((0x20U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__18__r))
                ? (~ (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__18__bank))
                : (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__18__bank)));
    __Vfunc_sh4_top__DOT__core__DOT__phys__18__Vfuncout 
        = (0x1fU & ((0x10U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__18__r))
                     ? ((IData)(0x18U) + (1U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__18__r)))
                     : ((8U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__18__r))
                         ? ((IData)(0x10U) + (7U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__18__r)))
                         : (((IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__18__b) 
                             << 3U) | (7U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__18__r))))));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[0U] 
        = ((0x83ffffffU & __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[0U]) 
           | ((IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__18__Vfuncout) 
              << 0x1aU));
    __Vfunc_sh4_top__DOT__core__DOT__phys__19__bank 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__bank;
    __Vfunc_sh4_top__DOT__core__DOT__phys__19__r = 
        (0x3fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[3U] 
                  >> 0x19U));
    __Vfunc_sh4_top__DOT__core__DOT__phys__19__b = 
        (1U & ((0x20U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__19__r))
                ? (~ (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__19__bank))
                : (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__19__bank)));
    __Vfunc_sh4_top__DOT__core__DOT__phys__19__Vfuncout 
        = (0x1fU & ((0x10U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__19__r))
                     ? ((IData)(0x18U) + (1U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__19__r)))
                     : ((8U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__19__r))
                         ? ((IData)(0x10U) + (7U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__19__r)))
                         : (((IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__19__b) 
                             << 3U) | (7U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__19__r))))));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[0U] 
        = ((0xfc1fffffU & __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[0U]) 
           | ((IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__19__Vfuncout) 
              << 0x15U));
    __Vfunc_sh4_top__DOT__core__DOT__phys__20__bank 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__bank;
    __Vfunc_sh4_top__DOT__core__DOT__phys__20__r = 
        (0x3fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[3U] 
                  >> 0x10U));
    __Vfunc_sh4_top__DOT__core__DOT__phys__20__b = 
        (1U & ((0x20U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__20__r))
                ? (~ (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__20__bank))
                : (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__20__bank)));
    __Vfunc_sh4_top__DOT__core__DOT__phys__20__Vfuncout 
        = (0x1fU & ((0x10U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__20__r))
                     ? ((IData)(0x18U) + (1U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__20__r)))
                     : ((8U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__20__r))
                         ? ((IData)(0x10U) + (7U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__20__r)))
                         : (((IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__20__b) 
                             << 3U) | (7U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__20__r))))));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[0U] 
        = ((0xffff07ffU & __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[0U]) 
           | ((IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__20__Vfuncout) 
              << 0xbU));
    __Vfunc_sh4_top__DOT__core__DOT__phys__21__bank 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__bank;
    __Vfunc_sh4_top__DOT__core__DOT__phys__21__r = 
        (0x3fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[3U] 
                  >> 9U));
    __Vfunc_sh4_top__DOT__core__DOT__phys__21__b = 
        (1U & ((0x20U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__21__r))
                ? (~ (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__21__bank))
                : (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__21__bank)));
    __Vfunc_sh4_top__DOT__core__DOT__phys__21__Vfuncout 
        = (0x1fU & ((0x10U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__21__r))
                     ? ((IData)(0x18U) + (1U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__21__r)))
                     : ((8U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__21__r))
                         ? ((IData)(0x10U) + (7U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__21__r)))
                         : (((IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__21__b) 
                             << 3U) | (7U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__21__r))))));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[0U] 
        = ((0xfffff83fU & __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[0U]) 
           | ((IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__21__Vfuncout) 
              << 6U));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[5U] 
        = ((0xe7ffffffU & __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[5U]) 
           | ((((5U == (7U & (__Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[1U] 
                              >> 0x14U))) | (6U == 
                                             (7U & 
                                              (__Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[1U] 
                                               >> 0x14U))))
                ? 1U : ((7U == (7U & (__Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[1U] 
                                      >> 0x14U))) ? 2U
                         : 0U)) << 0x1bU));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[5U] 
        = ((0xf8ffffffU & __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[5U]) 
           | (((0x400000U & __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[1U])
                ? ((0x100000U & __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[1U])
                    ? 1U : 2U) : ((0x200000U & __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[1U])
                                   ? ((0x100000U & 
                                       __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__su[1U])
                                       ? 1U : 3U) : 0U)) 
              << 0x18U));
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__Vfuncout[0U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[0U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__Vfuncout[1U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[1U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__Vfuncout[2U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[2U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__Vfuncout[3U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[3U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__Vfuncout[4U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[4U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__Vfuncout[5U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[5U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__Vfuncout[6U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[6U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__Vfuncout[7U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[7U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__Vfuncout[8U] 
        = __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__r[8U];
    vlSelf->sh4_top__DOT__core__DOT__sx2_ent[0U] = 
        __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__Vfuncout[0U];
    vlSelf->sh4_top__DOT__core__DOT__sx2_ent[1U] = 
        __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__Vfuncout[1U];
    vlSelf->sh4_top__DOT__core__DOT__sx2_ent[2U] = 
        __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__Vfuncout[2U];
    vlSelf->sh4_top__DOT__core__DOT__sx2_ent[3U] = 
        __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__Vfuncout[3U];
    vlSelf->sh4_top__DOT__core__DOT__sx2_ent[4U] = 
        __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__Vfuncout[4U];
    vlSelf->sh4_top__DOT__core__DOT__sx2_ent[5U] = 
        __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__Vfuncout[5U];
    vlSelf->sh4_top__DOT__core__DOT__sx2_ent[6U] = 
        __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__Vfuncout[6U];
    vlSelf->sh4_top__DOT__core__DOT__sx2_ent[7U] = 
        __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__Vfuncout[7U];
    vlSelf->sh4_top__DOT__core__DOT__sx2_ent[8U] = 
        __Vfunc_sh4_top__DOT__core__DOT__mk_step__15__Vfuncout[8U];
    vlSelf->sh4_top__DOT__core__DOT__d_seq = (1U & 
                                              ((vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.__PVT__d[4U] 
                                                >> 0x10U) 
                                               | (vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.__PVT__d[0U] 
                                                  & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__sz))));
    if (vlSelf->sh4_top__DOT__core__DOT__d_seq) {
        sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[0U] 
            = vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.__PVT__s[0U];
        sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[1U] 
            = vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.__PVT__s[1U];
        sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[2U] 
            = vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.__PVT__s[2U];
        sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[3U] 
            = vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.__PVT__s[3U];
        sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[4U] 
            = vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.__PVT__s[4U];
    } else {
        sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[0U] 
            = vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.__PVT__d[0U];
        sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[1U] 
            = vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.__PVT__d[1U];
        sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[2U] 
            = vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.__PVT__d[2U];
        sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[3U] 
            = vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.__PVT__d[3U];
        sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[4U] 
            = vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.__PVT__d[4U];
    }
    sh4_top__DOT__core__DOT__d_ent[0U] = Vsh4_top__ConstPool__CONST_h8599945e_0[0U];
    sh4_top__DOT__core__DOT__d_ent[1U] = Vsh4_top__ConstPool__CONST_h8599945e_0[1U];
    sh4_top__DOT__core__DOT__d_ent[2U] = Vsh4_top__ConstPool__CONST_h8599945e_0[2U];
    sh4_top__DOT__core__DOT__d_ent[3U] = Vsh4_top__ConstPool__CONST_h8599945e_0[3U];
    sh4_top__DOT__core__DOT__d_ent[4U] = Vsh4_top__ConstPool__CONST_h8599945e_0[4U];
    sh4_top__DOT__core__DOT__d_ent[5U] = Vsh4_top__ConstPool__CONST_h8599945e_0[5U];
    sh4_top__DOT__core__DOT__d_ent[6U] = Vsh4_top__ConstPool__CONST_h8599945e_0[6U];
    sh4_top__DOT__core__DOT__d_ent[7U] = Vsh4_top__ConstPool__CONST_h8599945e_0[7U];
    sh4_top__DOT__core__DOT__d_ent[8U] = Vsh4_top__ConstPool__CONST_h8599945e_0[8U];
    sh4_top__DOT__core__DOT__d_ent[6U] = ((0xffffU 
                                           & sh4_top__DOT__core__DOT__d_ent[6U]) 
                                          | ((IData)(
                                                     (0x2000000000000ULL 
                                                      | (((QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__dq_pc)) 
                                                          << 0x11U) 
                                                         | (QData)((IData)(
                                                                           (((IData)(vlSelf->sh4_top__DOT__core__DOT__dq_ir) 
                                                                             << 1U) 
                                                                            | (IData)(vlSelf->sh4_top__DOT__core__DOT__dq_pz))))))) 
                                             << 0x10U));
    sh4_top__DOT__core__DOT__d_ent[7U] = (((IData)(
                                                   (0x2000000000000ULL 
                                                    | (((QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__dq_pc)) 
                                                        << 0x11U) 
                                                       | (QData)((IData)(
                                                                         (((IData)(vlSelf->sh4_top__DOT__core__DOT__dq_ir) 
                                                                           << 1U) 
                                                                          | (IData)(vlSelf->sh4_top__DOT__core__DOT__dq_pz))))))) 
                                           >> 0x10U) 
                                          | ((IData)(
                                                     ((0x2000000000000ULL 
                                                       | (((QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__dq_pc)) 
                                                           << 0x11U) 
                                                          | (QData)((IData)(
                                                                            (((IData)(vlSelf->sh4_top__DOT__core__DOT__dq_ir) 
                                                                              << 1U) 
                                                                             | (IData)(vlSelf->sh4_top__DOT__core__DOT__dq_pz)))))) 
                                                      >> 0x20U)) 
                                             << 0x10U));
    sh4_top__DOT__core__DOT__d_ent[8U] = (3U & ((IData)(
                                                        ((0x2000000000000ULL 
                                                          | (((QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__dq_pc)) 
                                                              << 0x11U) 
                                                             | (QData)((IData)(
                                                                               (((IData)(vlSelf->sh4_top__DOT__core__DOT__dq_ir) 
                                                                                << 1U) 
                                                                                | (IData)(vlSelf->sh4_top__DOT__core__DOT__dq_pz)))))) 
                                                         >> 0x20U)) 
                                                >> 0x10U));
    sh4_top__DOT__core__DOT__d_ent[5U] = ((0xff7fffffU 
                                           & sh4_top__DOT__core__DOT__d_ent[5U]) 
                                          | ((IData)(vlSelf->sh4_top__DOT__core__DOT__dec_ds) 
                                             << 0x17U));
    sh4_top__DOT__core__DOT__d_ent[6U] = ((0xffff7fffU 
                                           & sh4_top__DOT__core__DOT__d_ent[6U]) 
                                          | (0x8000U 
                                             & ((0xff8000U 
                                                 & (vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.__PVT__d[4U] 
                                                    >> 8U)) 
                                                | (0x7ff8000U 
                                                   & (((IData)(vlSelf->sh4_top__DOT__core__DOT__dec_ds) 
                                                       << 0xfU) 
                                                      & (vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.__PVT__d[4U] 
                                                         >> 5U))))));
    sh4_top__DOT__core__DOT__d_ent[6U] = ((0xffff9fffU 
                                           & sh4_top__DOT__core__DOT__d_ent[6U]) 
                                          | (0x6000U 
                                             & (vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.__PVT__d[4U] 
                                                >> 8U)));
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__pr 
        = (1U & (vlSelf->sh4_top__DOT__core__DOT__fpscr_o 
                 >> 0x13U));
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__uu[0U] 
        = sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[0U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__uu[1U] 
        = sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[1U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__uu[2U] 
        = sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[2U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__uu[3U] 
        = sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[3U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__uu[4U] 
        = sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[4U];
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__dbl 
        = ((IData)(__Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__pr) 
           & (((((((((1U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__uu[0U] 
                                      >> 0x11U))) | 
                     (2U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__uu[0U] 
                                      >> 0x11U)))) 
                    | (3U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__uu[0U] 
                                       >> 0x11U)))) 
                   | (4U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__uu[0U] 
                                      >> 0x11U)))) 
                  | (9U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__uu[0U] 
                                     >> 0x11U)))) | 
                 (5U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__uu[0U] 
                                  >> 0x11U)))) | (6U 
                                                  == 
                                                  (0x1fU 
                                                   & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__uu[0U] 
                                                      >> 0x11U)))) 
               | (8U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__uu[0U] 
                                  >> 0x11U)))) | (0x15U 
                                                  == 
                                                  (0x1fU 
                                                   & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__uu[0U] 
                                                      >> 0x11U)))));
    __Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__Vfuncout 
        = ((((0xbU == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__uu[0U] 
                                >> 0x11U))) | (0xcU 
                                               == (0x1fU 
                                                   & (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__uu[0U] 
                                                      >> 0x11U)))) 
            << 2U) | (((IData)(__Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__dbl) 
                       << 1U) | (0x19U == (0x1fU & 
                                           (__Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__uu[0U] 
                                            >> 0x11U)))));
    sh4_top__DOT__core__DOT__d_ent[6U] = ((0xffffe3ffU 
                                           & sh4_top__DOT__core__DOT__d_ent[6U]) 
                                          | ((IData)(__Vfunc_sh4_top__DOT__core__DOT__mk_frf__0__Vfuncout) 
                                             << 0xaU));
    __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__u[0U] 
        = sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[0U];
    __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__u[1U] 
        = sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[1U];
    __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__u[2U] 
        = sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[2U];
    __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__u[3U] 
        = sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[3U];
    __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__u[4U] 
        = sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[4U];
    __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__mk = 0U;
    if ((0x400U & __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__u[1U])) {
        __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__mk 
            = (0xfffU & ((IData)(__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__mk) 
                         | ((IData)(1U) << (0xfU & 
                                            (__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__u[1U] 
                                             >> 0xcU)))));
    }
    if (((IData)((0U != (0xc000000U & __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__u[1U]))) 
         & ((5U == (7U & (__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__u[1U] 
                          >> 0x14U))) | (6U == (7U 
                                                & (__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__u[1U] 
                                                   >> 0x14U)))))) {
        __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__mk 
            = (2U | (IData)(__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__mk));
    }
    if ((IData)((0x9c0U == (0xbc0U & __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__u[4U])))) {
        __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__mk 
            = (0x200U | (IData)(__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__mk));
    }
    if ((IData)((0xa80U == (0xbc0U & __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__u[4U])))) {
        __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__mk 
            = (0x18U | (IData)(__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__mk));
    }
    if (((__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__u[0U] 
          >> 0x17U) & (((7U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__u[0U] 
                                         >> 0x11U))) 
                        | (0x14U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__u[0U] 
                                              >> 0x11U)))) 
                       | (0x13U == (0x1fU & (__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__u[0U] 
                                             >> 0x11U)))))) {
        __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__mk 
            = (0x400U | (IData)(__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__mk));
    }
    __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__Vfuncout 
        = __Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__mk;
    sh4_top__DOT__core__DOT__d_ent[5U] = ((0x3fffffffU 
                                           & sh4_top__DOT__core__DOT__d_ent[5U]) 
                                          | ((IData)(__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__Vfuncout) 
                                             << 0x1eU));
    sh4_top__DOT__core__DOT__d_ent[6U] = ((0xfffffc00U 
                                           & sh4_top__DOT__core__DOT__d_ent[6U]) 
                                          | ((IData)(__Vfunc_sh4_top__DOT__core__DOT__cr_rmask__1__Vfuncout) 
                                             >> 2U));
    VL_ASSIGNBIT_WI(0xbdU, sh4_top__DOT__core__DOT__d_ent, 
                    ((([&]() {
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__2__u[0U] 
                            = vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.__PVT__d[0U];
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__2__u[1U] 
                            = vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.__PVT__d[1U];
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__2__u[2U] 
                            = vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.__PVT__d[2U];
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__2__u[3U] 
                            = vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.__PVT__d[3U];
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__2__u[4U] 
                            = vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.__PVT__d[4U];
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__2__Vfuncout 
                            = (1U & (((IData)(((0U 
                                                != 
                                                (0x16U 
                                                 & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__2__u[1U])) 
                                               | ((0x800U 
                                                   == 
                                                   (0xf800U 
                                                    & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__2__u[1U])) 
                                                  | (0xa80U 
                                                     == 
                                                     (0xbc0U 
                                                      & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__2__u[4U]))))) 
                                      | (IData)((0xb800U 
                                                 == 
                                                 (0xf800U 
                                                  & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__2__u[1U])))) 
                                     | ((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__2__u[0U] 
                                         >> 0x17U) 
                                        & ((0x16U == 
                                            (0x1fU 
                                             & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__2__u[0U] 
                                                >> 0x11U))) 
                                           | (0x17U 
                                              == (0x1fU 
                                                  & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__2__u[0U] 
                                                     >> 0x11U)))))));
                    }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__2__Vfuncout)) 
                      | ([&]() {
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__3__u[0U] 
                            = sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[0U];
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__3__u[1U] 
                            = sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[1U];
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__3__u[2U] 
                            = sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[2U];
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__3__u[3U] 
                            = sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[3U];
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__3__u[4U] 
                            = sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[4U];
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__3__Vfuncout 
                            = (1U & (((IData)(((0U 
                                                != 
                                                (0x16U 
                                                 & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__3__u[1U])) 
                                               | ((0x800U 
                                                   == 
                                                   (0xf800U 
                                                    & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__3__u[1U])) 
                                                  | (0xa80U 
                                                     == 
                                                     (0xbc0U 
                                                      & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__3__u[4U]))))) 
                                      | (IData)((0xb800U 
                                                 == 
                                                 (0xf800U 
                                                  & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__3__u[1U])))) 
                                     | ((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__3__u[0U] 
                                         >> 0x17U) 
                                        & ((0x16U == 
                                            (0x1fU 
                                             & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__3__u[0U] 
                                                >> 0x11U))) 
                                           | (0x17U 
                                              == (0x1fU 
                                                  & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__3__u[0U] 
                                                     >> 0x11U)))))));
                    }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__3__Vfuncout))) 
                     & (~ (vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.__PVT__d[4U] 
                           >> 0xbU))));
    sh4_top__DOT__core__DOT__d_ent[0U] = ((0x7fffffffU 
                                           & sh4_top__DOT__core__DOT__d_ent[0U]) 
                                          | (sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[0U] 
                                             << 0x1fU));
    sh4_top__DOT__core__DOT__d_ent[1U] = ((sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[0U] 
                                           >> 1U) | 
                                          (sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[1U] 
                                           << 0x1fU));
    sh4_top__DOT__core__DOT__d_ent[2U] = ((sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[1U] 
                                           >> 1U) | 
                                          (sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[2U] 
                                           << 0x1fU));
    sh4_top__DOT__core__DOT__d_ent[3U] = ((sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[2U] 
                                           >> 1U) | 
                                          (sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[3U] 
                                           << 0x1fU));
    sh4_top__DOT__core__DOT__d_ent[4U] = ((sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[3U] 
                                           >> 1U) | 
                                          (sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[4U] 
                                           << 0x1fU));
    sh4_top__DOT__core__DOT__d_ent[5U] = ((0xff800000U 
                                           & sh4_top__DOT__core__DOT__d_ent[5U]) 
                                          | (sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[4U] 
                                             >> 1U));
    __Vfunc_sh4_top__DOT__core__DOT__phys__4__bank 
        = vlSelf->sh4_top__DOT__core__DOT__bk;
    __Vfunc_sh4_top__DOT__core__DOT__phys__4__r = (0x3fU 
                                                   & ((sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[4U] 
                                                       << 1U) 
                                                      | (sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[3U] 
                                                         >> 0x1fU)));
    __Vfunc_sh4_top__DOT__core__DOT__phys__4__b = (1U 
                                                   & ((0x20U 
                                                       & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__4__r))
                                                       ? 
                                                      (~ (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__4__bank))
                                                       : (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__4__bank)));
    __Vfunc_sh4_top__DOT__core__DOT__phys__4__Vfuncout 
        = (0x1fU & ((0x10U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__4__r))
                     ? ((IData)(0x18U) + (1U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__4__r)))
                     : ((8U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__4__r))
                         ? ((IData)(0x10U) + (7U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__4__r)))
                         : (((IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__4__b) 
                             << 3U) | (7U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__4__r))))));
    sh4_top__DOT__core__DOT__d_ent[0U] = ((0x83ffffffU 
                                           & sh4_top__DOT__core__DOT__d_ent[0U]) 
                                          | ((IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__4__Vfuncout) 
                                             << 0x1aU));
    __Vfunc_sh4_top__DOT__core__DOT__phys__5__bank 
        = vlSelf->sh4_top__DOT__core__DOT__bk;
    __Vfunc_sh4_top__DOT__core__DOT__phys__5__r = (0x3fU 
                                                   & (sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[3U] 
                                                      >> 0x19U));
    __Vfunc_sh4_top__DOT__core__DOT__phys__5__b = (1U 
                                                   & ((0x20U 
                                                       & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__5__r))
                                                       ? 
                                                      (~ (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__5__bank))
                                                       : (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__5__bank)));
    __Vfunc_sh4_top__DOT__core__DOT__phys__5__Vfuncout 
        = (0x1fU & ((0x10U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__5__r))
                     ? ((IData)(0x18U) + (1U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__5__r)))
                     : ((8U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__5__r))
                         ? ((IData)(0x10U) + (7U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__5__r)))
                         : (((IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__5__b) 
                             << 3U) | (7U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__5__r))))));
    sh4_top__DOT__core__DOT__d_ent[0U] = ((0xfc00ffffU 
                                           & sh4_top__DOT__core__DOT__d_ent[0U]) 
                                          | (0xffff0000U 
                                             & (((IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__5__Vfuncout) 
                                                 << 0x15U) 
                                                | ((IData)(vlSelf->sh4_top__DOT__core__DOT____VdfgExtracted_h693cfd9c__0) 
                                                   << 0x10U))));
    __Vfunc_sh4_top__DOT__core__DOT__phys__6__bank 
        = vlSelf->sh4_top__DOT__core__DOT__bk;
    __Vfunc_sh4_top__DOT__core__DOT__phys__6__r = (0x3fU 
                                                   & (sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[3U] 
                                                      >> 0x10U));
    __Vfunc_sh4_top__DOT__core__DOT__phys__6__b = (1U 
                                                   & ((0x20U 
                                                       & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__6__r))
                                                       ? 
                                                      (~ (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__6__bank))
                                                       : (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__6__bank)));
    __Vfunc_sh4_top__DOT__core__DOT__phys__6__Vfuncout 
        = (0x1fU & ((0x10U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__6__r))
                     ? ((IData)(0x18U) + (1U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__6__r)))
                     : ((8U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__6__r))
                         ? ((IData)(0x10U) + (7U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__6__r)))
                         : (((IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__6__b) 
                             << 3U) | (7U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__6__r))))));
    sh4_top__DOT__core__DOT__d_ent[0U] = ((0xffff07ffU 
                                           & sh4_top__DOT__core__DOT__d_ent[0U]) 
                                          | ((IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__6__Vfuncout) 
                                             << 0xbU));
    __Vfunc_sh4_top__DOT__core__DOT__phys__7__bank 
        = vlSelf->sh4_top__DOT__core__DOT__bk;
    __Vfunc_sh4_top__DOT__core__DOT__phys__7__r = (0x3fU 
                                                   & (sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[3U] 
                                                      >> 9U));
    __Vfunc_sh4_top__DOT__core__DOT__phys__7__b = (1U 
                                                   & ((0x20U 
                                                       & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__7__r))
                                                       ? 
                                                      (~ (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__7__bank))
                                                       : (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__7__bank)));
    __Vfunc_sh4_top__DOT__core__DOT__phys__7__Vfuncout 
        = (0x1fU & ((0x10U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__7__r))
                     ? ((IData)(0x18U) + (1U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__7__r)))
                     : ((8U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__7__r))
                         ? ((IData)(0x10U) + (7U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__7__r)))
                         : (((IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__7__b) 
                             << 3U) | (7U & (IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__7__r))))));
    sh4_top__DOT__core__DOT__d_ent[0U] = ((0xfffff83fU 
                                           & sh4_top__DOT__core__DOT__d_ent[0U]) 
                                          | ((IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__7__Vfuncout) 
                                             << 6U));
    sh4_top__DOT__core__DOT__d_ent[0U] = ((0xffffffdfU 
                                           & sh4_top__DOT__core__DOT__d_ent[0U]) 
                                          | (0x3ffffe0U 
                                             & ((vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.__PVT__d[4U] 
                                                 >> 6U) 
                                                & ((((1U 
                                                      == 
                                                      (0xfU 
                                                       & (vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.__PVT__d[4U] 
                                                          >> 6U))) 
                                                     | (2U 
                                                        == 
                                                        (0xfU 
                                                         & (vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.__PVT__d[4U] 
                                                            >> 6U)))) 
                                                    << 5U) 
                                                   | (0x3fffffe0U 
                                                      & (((((3U 
                                                             == 
                                                             (0xfU 
                                                              & (vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.__PVT__d[4U] 
                                                                 >> 6U))) 
                                                            | (4U 
                                                               == 
                                                               (0xfU 
                                                                & (vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.__PVT__d[4U] 
                                                                   >> 6U)))) 
                                                           << 5U) 
                                                          & ((IData)(vlSelf->sh4_top__DOT__core__DOT__dq_ir) 
                                                             >> 2U)) 
                                                         & ((~ (IData)(
                                                                       (0x3fU 
                                                                        == 
                                                                        (0x3fU 
                                                                         & ((IData)(vlSelf->sh4_top__DOT__core__DOT__dq_ir) 
                                                                            >> 1U))))) 
                                                            << 5U)))))));
    sh4_top__DOT__core__DOT__d_ent[0U] = ((0xffffffe0U 
                                           & sh4_top__DOT__core__DOT__d_ent[0U]) 
                                          | (((IData)(vlSelf->sh4_top__DOT__core__DOT__d_seq) 
                                              << 4U) 
                                             | (((IData)(vlSelf->sh4_top__DOT__core__DOT__dec_step) 
                                                 << 1U) 
                                                | (1U 
                                                   & ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__d_seq)) 
                                                      | (IData)(vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.seq_last))))));
    sh4_top__DOT__core__DOT__d_ent[5U] = ((0xe7ffffffU 
                                           & sh4_top__DOT__core__DOT__d_ent[5U]) 
                                          | ((((5U 
                                                == 
                                                (7U 
                                                 & (sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[1U] 
                                                    >> 0x14U))) 
                                               | (6U 
                                                  == 
                                                  (7U 
                                                   & (sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[1U] 
                                                      >> 0x14U))))
                                               ? 1U
                                               : ((7U 
                                                   == 
                                                   (7U 
                                                    & (sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[1U] 
                                                       >> 0x14U)))
                                                   ? 2U
                                                   : 0U)) 
                                             << 0x1bU));
    sh4_top__DOT__core__DOT__d_ent[5U] = ((0xf8ffffffU 
                                           & sh4_top__DOT__core__DOT__d_ent[5U]) 
                                          | (((0x400000U 
                                               & sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[1U])
                                               ? ((0x100000U 
                                                   & sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[1U])
                                                   ? 1U
                                                   : 2U)
                                               : ((0x200000U 
                                                   & sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[1U])
                                                   ? 
                                                  ((0x100000U 
                                                    & sh4_top__DOT__core__DOT__unnamedblk1__DOT__uu[1U])
                                                    ? 1U
                                                    : 3U)
                                                   : 0U)) 
                                             << 0x18U));
    if (((IData)(vlSelf->sh4_top__DOT__core__DOT__dec_take) 
         & (vlSelf->sh4_top__DOT__core__DOT__ib1[8U] 
            >> 1U))) {
        sh4_top__DOT__core__DOT__ib1_w1[0U] = sh4_top__DOT__core__DOT__d_ent[0U];
        sh4_top__DOT__core__DOT__ib1_w1[1U] = sh4_top__DOT__core__DOT__d_ent[1U];
        sh4_top__DOT__core__DOT__ib1_w1[2U] = sh4_top__DOT__core__DOT__d_ent[2U];
        sh4_top__DOT__core__DOT__ib1_w1[3U] = sh4_top__DOT__core__DOT__d_ent[3U];
        sh4_top__DOT__core__DOT__ib1_w1[4U] = sh4_top__DOT__core__DOT__d_ent[4U];
        sh4_top__DOT__core__DOT__ib1_w1[5U] = sh4_top__DOT__core__DOT__d_ent[5U];
        sh4_top__DOT__core__DOT__ib1_w1[6U] = sh4_top__DOT__core__DOT__d_ent[6U];
        sh4_top__DOT__core__DOT__ib1_w1[7U] = sh4_top__DOT__core__DOT__d_ent[7U];
        sh4_top__DOT__core__DOT__ib1_w1[8U] = sh4_top__DOT__core__DOT__d_ent[8U];
    } else {
        sh4_top__DOT__core__DOT__ib1_w1[0U] = Vsh4_top__ConstPool__CONST_h8599945e_0[0U];
        sh4_top__DOT__core__DOT__ib1_w1[1U] = Vsh4_top__ConstPool__CONST_h8599945e_0[1U];
        sh4_top__DOT__core__DOT__ib1_w1[2U] = Vsh4_top__ConstPool__CONST_h8599945e_0[2U];
        sh4_top__DOT__core__DOT__ib1_w1[3U] = Vsh4_top__ConstPool__CONST_h8599945e_0[3U];
        sh4_top__DOT__core__DOT__ib1_w1[4U] = Vsh4_top__ConstPool__CONST_h8599945e_0[4U];
        sh4_top__DOT__core__DOT__ib1_w1[5U] = Vsh4_top__ConstPool__CONST_h8599945e_0[5U];
        sh4_top__DOT__core__DOT__ib1_w1[6U] = Vsh4_top__ConstPool__CONST_h8599945e_0[6U];
        sh4_top__DOT__core__DOT__ib1_w1[7U] = Vsh4_top__ConstPool__CONST_h8599945e_0[7U];
        sh4_top__DOT__core__DOT__ib1_w1[8U] = Vsh4_top__ConstPool__CONST_h8599945e_0[8U];
    }
    if (((IData)(vlSelf->sh4_top__DOT__core__DOT__dec_take) 
         & (vlSelf->sh4_top__DOT__core__DOT__ib0[8U] 
            >> 1U))) {
        sh4_top__DOT__core__DOT__ib1_w0[0U] = sh4_top__DOT__core__DOT__d_ent[0U];
        sh4_top__DOT__core__DOT__ib1_w0[1U] = sh4_top__DOT__core__DOT__d_ent[1U];
        sh4_top__DOT__core__DOT__ib1_w0[2U] = sh4_top__DOT__core__DOT__d_ent[2U];
        sh4_top__DOT__core__DOT__ib1_w0[3U] = sh4_top__DOT__core__DOT__d_ent[3U];
        sh4_top__DOT__core__DOT__ib1_w0[4U] = sh4_top__DOT__core__DOT__d_ent[4U];
        sh4_top__DOT__core__DOT__ib1_w0[5U] = sh4_top__DOT__core__DOT__d_ent[5U];
        sh4_top__DOT__core__DOT__ib1_w0[6U] = sh4_top__DOT__core__DOT__d_ent[6U];
        sh4_top__DOT__core__DOT__ib1_w0[7U] = sh4_top__DOT__core__DOT__d_ent[7U];
        sh4_top__DOT__core__DOT__ib1_w0[8U] = sh4_top__DOT__core__DOT__d_ent[8U];
    } else {
        sh4_top__DOT__core__DOT__ib1_w0[0U] = vlSelf->sh4_top__DOT__core__DOT__ib1[0U];
        sh4_top__DOT__core__DOT__ib1_w0[1U] = vlSelf->sh4_top__DOT__core__DOT__ib1[1U];
        sh4_top__DOT__core__DOT__ib1_w0[2U] = vlSelf->sh4_top__DOT__core__DOT__ib1[2U];
        sh4_top__DOT__core__DOT__ib1_w0[3U] = vlSelf->sh4_top__DOT__core__DOT__ib1[3U];
        sh4_top__DOT__core__DOT__ib1_w0[4U] = vlSelf->sh4_top__DOT__core__DOT__ib1[4U];
        sh4_top__DOT__core__DOT__ib1_w0[5U] = vlSelf->sh4_top__DOT__core__DOT__ib1[5U];
        sh4_top__DOT__core__DOT__ib1_w0[6U] = vlSelf->sh4_top__DOT__core__DOT__ib1[6U];
        sh4_top__DOT__core__DOT__ib1_w0[7U] = vlSelf->sh4_top__DOT__core__DOT__ib1[7U];
        sh4_top__DOT__core__DOT__ib1_w0[8U] = vlSelf->sh4_top__DOT__core__DOT__ib1[8U];
    }
    if (vlSelf->sh4_top__DOT__core__DOT__fe_redir) {
        sh4_top__DOT__core__DOT__ib1_w1[0U] = Vsh4_top__ConstPool__CONST_h8599945e_0[0U];
        sh4_top__DOT__core__DOT__ib1_w1[1U] = Vsh4_top__ConstPool__CONST_h8599945e_0[1U];
        sh4_top__DOT__core__DOT__ib1_w1[2U] = Vsh4_top__ConstPool__CONST_h8599945e_0[2U];
        sh4_top__DOT__core__DOT__ib1_w1[3U] = Vsh4_top__ConstPool__CONST_h8599945e_0[3U];
        sh4_top__DOT__core__DOT__ib1_w1[4U] = Vsh4_top__ConstPool__CONST_h8599945e_0[4U];
        sh4_top__DOT__core__DOT__ib1_w1[5U] = Vsh4_top__ConstPool__CONST_h8599945e_0[5U];
        sh4_top__DOT__core__DOT__ib1_w1[6U] = Vsh4_top__ConstPool__CONST_h8599945e_0[6U];
        sh4_top__DOT__core__DOT__ib1_w1[7U] = Vsh4_top__ConstPool__CONST_h8599945e_0[7U];
        sh4_top__DOT__core__DOT__ib1_w1[8U] = Vsh4_top__ConstPool__CONST_h8599945e_0[8U];
        sh4_top__DOT__core__DOT__ib1_w0[0U] = Vsh4_top__ConstPool__CONST_h8599945e_0[0U];
        sh4_top__DOT__core__DOT__ib1_w0[1U] = Vsh4_top__ConstPool__CONST_h8599945e_0[1U];
        sh4_top__DOT__core__DOT__ib1_w0[2U] = Vsh4_top__ConstPool__CONST_h8599945e_0[2U];
        sh4_top__DOT__core__DOT__ib1_w0[3U] = Vsh4_top__ConstPool__CONST_h8599945e_0[3U];
        sh4_top__DOT__core__DOT__ib1_w0[4U] = Vsh4_top__ConstPool__CONST_h8599945e_0[4U];
        sh4_top__DOT__core__DOT__ib1_w0[5U] = Vsh4_top__ConstPool__CONST_h8599945e_0[5U];
        sh4_top__DOT__core__DOT__ib1_w0[6U] = Vsh4_top__ConstPool__CONST_h8599945e_0[6U];
        sh4_top__DOT__core__DOT__ib1_w0[7U] = Vsh4_top__ConstPool__CONST_h8599945e_0[7U];
        sh4_top__DOT__core__DOT__ib1_w0[8U] = Vsh4_top__ConstPool__CONST_h8599945e_0[8U];
    }
    if (((IData)(vlSelf->sh4_top__DOT__core__DOT__iss) 
         & vlSelf->sh4_top__DOT__core__DOT__ib0[0U])) {
        vlSelf->sh4_top__DOT__core__DOT__ib1_n[0U] 
            = sh4_top__DOT__core__DOT__ib1_w1[0U];
        vlSelf->sh4_top__DOT__core__DOT__ib1_n[1U] 
            = sh4_top__DOT__core__DOT__ib1_w1[1U];
        vlSelf->sh4_top__DOT__core__DOT__ib1_n[2U] 
            = sh4_top__DOT__core__DOT__ib1_w1[2U];
        vlSelf->sh4_top__DOT__core__DOT__ib1_n[3U] 
            = sh4_top__DOT__core__DOT__ib1_w1[3U];
        vlSelf->sh4_top__DOT__core__DOT__ib1_n[4U] 
            = sh4_top__DOT__core__DOT__ib1_w1[4U];
        vlSelf->sh4_top__DOT__core__DOT__ib1_n[5U] 
            = sh4_top__DOT__core__DOT__ib1_w1[5U];
        vlSelf->sh4_top__DOT__core__DOT__ib1_n[6U] 
            = sh4_top__DOT__core__DOT__ib1_w1[6U];
        vlSelf->sh4_top__DOT__core__DOT__ib1_n[7U] 
            = sh4_top__DOT__core__DOT__ib1_w1[7U];
        vlSelf->sh4_top__DOT__core__DOT__ib1_n[8U] 
            = sh4_top__DOT__core__DOT__ib1_w1[8U];
    } else {
        vlSelf->sh4_top__DOT__core__DOT__ib1_n[0U] 
            = sh4_top__DOT__core__DOT__ib1_w0[0U];
        vlSelf->sh4_top__DOT__core__DOT__ib1_n[1U] 
            = sh4_top__DOT__core__DOT__ib1_w0[1U];
        vlSelf->sh4_top__DOT__core__DOT__ib1_n[2U] 
            = sh4_top__DOT__core__DOT__ib1_w0[2U];
        vlSelf->sh4_top__DOT__core__DOT__ib1_n[3U] 
            = sh4_top__DOT__core__DOT__ib1_w0[3U];
        vlSelf->sh4_top__DOT__core__DOT__ib1_n[4U] 
            = sh4_top__DOT__core__DOT__ib1_w0[4U];
        vlSelf->sh4_top__DOT__core__DOT__ib1_n[5U] 
            = sh4_top__DOT__core__DOT__ib1_w0[5U];
        vlSelf->sh4_top__DOT__core__DOT__ib1_n[6U] 
            = sh4_top__DOT__core__DOT__ib1_w0[6U];
        vlSelf->sh4_top__DOT__core__DOT__ib1_n[7U] 
            = sh4_top__DOT__core__DOT__ib1_w0[7U];
        vlSelf->sh4_top__DOT__core__DOT__ib1_n[8U] 
            = sh4_top__DOT__core__DOT__ib1_w0[8U];
    }
    if (((IData)(vlSelf->sh4_top__DOT__core__DOT__dec_take) 
         & (~ (vlSelf->sh4_top__DOT__core__DOT__ib1[8U] 
               >> 1U)))) {
        sh4_top__DOT__core__DOT__ib0_x[0U] = sh4_top__DOT__core__DOT__d_ent[0U];
        sh4_top__DOT__core__DOT__ib0_x[1U] = sh4_top__DOT__core__DOT__d_ent[1U];
        sh4_top__DOT__core__DOT__ib0_x[2U] = sh4_top__DOT__core__DOT__d_ent[2U];
        sh4_top__DOT__core__DOT__ib0_x[3U] = sh4_top__DOT__core__DOT__d_ent[3U];
        sh4_top__DOT__core__DOT__ib0_x[4U] = sh4_top__DOT__core__DOT__d_ent[4U];
        sh4_top__DOT__core__DOT__ib0_x[5U] = sh4_top__DOT__core__DOT__d_ent[5U];
        sh4_top__DOT__core__DOT__ib0_x[6U] = sh4_top__DOT__core__DOT__d_ent[6U];
        sh4_top__DOT__core__DOT__ib0_x[7U] = sh4_top__DOT__core__DOT__d_ent[7U];
        sh4_top__DOT__core__DOT__ib0_x[8U] = sh4_top__DOT__core__DOT__d_ent[8U];
    } else {
        sh4_top__DOT__core__DOT__ib0_x[0U] = vlSelf->sh4_top__DOT__core__DOT__ib1[0U];
        sh4_top__DOT__core__DOT__ib0_x[1U] = vlSelf->sh4_top__DOT__core__DOT__ib1[1U];
        sh4_top__DOT__core__DOT__ib0_x[2U] = vlSelf->sh4_top__DOT__core__DOT__ib1[2U];
        sh4_top__DOT__core__DOT__ib0_x[3U] = vlSelf->sh4_top__DOT__core__DOT__ib1[3U];
        sh4_top__DOT__core__DOT__ib0_x[4U] = vlSelf->sh4_top__DOT__core__DOT__ib1[4U];
        sh4_top__DOT__core__DOT__ib0_x[5U] = vlSelf->sh4_top__DOT__core__DOT__ib1[5U];
        sh4_top__DOT__core__DOT__ib0_x[6U] = vlSelf->sh4_top__DOT__core__DOT__ib1[6U];
        sh4_top__DOT__core__DOT__ib0_x[7U] = vlSelf->sh4_top__DOT__core__DOT__ib1[7U];
        sh4_top__DOT__core__DOT__ib0_x[8U] = vlSelf->sh4_top__DOT__core__DOT__ib1[8U];
    }
    if (((IData)(vlSelf->sh4_top__DOT__core__DOT__dec_take) 
         & (~ (vlSelf->sh4_top__DOT__core__DOT__ib0[8U] 
               >> 1U)))) {
        sh4_top__DOT__core__DOT__ib0_y[0U] = sh4_top__DOT__core__DOT__d_ent[0U];
        sh4_top__DOT__core__DOT__ib0_y[1U] = sh4_top__DOT__core__DOT__d_ent[1U];
        sh4_top__DOT__core__DOT__ib0_y[2U] = sh4_top__DOT__core__DOT__d_ent[2U];
        sh4_top__DOT__core__DOT__ib0_y[3U] = sh4_top__DOT__core__DOT__d_ent[3U];
        sh4_top__DOT__core__DOT__ib0_y[4U] = sh4_top__DOT__core__DOT__d_ent[4U];
        sh4_top__DOT__core__DOT__ib0_y[5U] = sh4_top__DOT__core__DOT__d_ent[5U];
        sh4_top__DOT__core__DOT__ib0_y[6U] = sh4_top__DOT__core__DOT__d_ent[6U];
        sh4_top__DOT__core__DOT__ib0_y[7U] = sh4_top__DOT__core__DOT__d_ent[7U];
        sh4_top__DOT__core__DOT__ib0_y[8U] = sh4_top__DOT__core__DOT__d_ent[8U];
    } else {
        sh4_top__DOT__core__DOT__ib0_y[0U] = vlSelf->sh4_top__DOT__core__DOT__ib0[0U];
        sh4_top__DOT__core__DOT__ib0_y[1U] = vlSelf->sh4_top__DOT__core__DOT__ib0[1U];
        sh4_top__DOT__core__DOT__ib0_y[2U] = vlSelf->sh4_top__DOT__core__DOT__ib0[2U];
        sh4_top__DOT__core__DOT__ib0_y[3U] = vlSelf->sh4_top__DOT__core__DOT__ib0[3U];
        sh4_top__DOT__core__DOT__ib0_y[4U] = vlSelf->sh4_top__DOT__core__DOT__ib0[4U];
        sh4_top__DOT__core__DOT__ib0_y[5U] = vlSelf->sh4_top__DOT__core__DOT__ib0[5U];
        sh4_top__DOT__core__DOT__ib0_y[6U] = vlSelf->sh4_top__DOT__core__DOT__ib0[6U];
        sh4_top__DOT__core__DOT__ib0_y[7U] = vlSelf->sh4_top__DOT__core__DOT__ib0[7U];
        sh4_top__DOT__core__DOT__ib0_y[8U] = vlSelf->sh4_top__DOT__core__DOT__ib0[8U];
    }
    if (vlSelf->sh4_top__DOT__core__DOT__fe_redir) {
        sh4_top__DOT__core__DOT__ib0_x[0U] = Vsh4_top__ConstPool__CONST_h8599945e_0[0U];
        sh4_top__DOT__core__DOT__ib0_x[1U] = Vsh4_top__ConstPool__CONST_h8599945e_0[1U];
        sh4_top__DOT__core__DOT__ib0_x[2U] = Vsh4_top__ConstPool__CONST_h8599945e_0[2U];
        sh4_top__DOT__core__DOT__ib0_x[3U] = Vsh4_top__ConstPool__CONST_h8599945e_0[3U];
        sh4_top__DOT__core__DOT__ib0_x[4U] = Vsh4_top__ConstPool__CONST_h8599945e_0[4U];
        sh4_top__DOT__core__DOT__ib0_x[5U] = Vsh4_top__ConstPool__CONST_h8599945e_0[5U];
        sh4_top__DOT__core__DOT__ib0_x[6U] = Vsh4_top__ConstPool__CONST_h8599945e_0[6U];
        sh4_top__DOT__core__DOT__ib0_x[7U] = Vsh4_top__ConstPool__CONST_h8599945e_0[7U];
        sh4_top__DOT__core__DOT__ib0_x[8U] = Vsh4_top__ConstPool__CONST_h8599945e_0[8U];
        if (vlSelf->sh4_top__DOT__core__DOT__k0) {
            sh4_top__DOT__core__DOT__ib0_y[0U] = vlSelf->sh4_top__DOT__core__DOT__ib0[0U];
            sh4_top__DOT__core__DOT__ib0_y[1U] = vlSelf->sh4_top__DOT__core__DOT__ib0[1U];
            sh4_top__DOT__core__DOT__ib0_y[2U] = vlSelf->sh4_top__DOT__core__DOT__ib0[2U];
            sh4_top__DOT__core__DOT__ib0_y[3U] = vlSelf->sh4_top__DOT__core__DOT__ib0[3U];
            sh4_top__DOT__core__DOT__ib0_y[4U] = vlSelf->sh4_top__DOT__core__DOT__ib0[4U];
            sh4_top__DOT__core__DOT__ib0_y[5U] = vlSelf->sh4_top__DOT__core__DOT__ib0[5U];
            sh4_top__DOT__core__DOT__ib0_y[6U] = vlSelf->sh4_top__DOT__core__DOT__ib0[6U];
            sh4_top__DOT__core__DOT__ib0_y[7U] = vlSelf->sh4_top__DOT__core__DOT__ib0[7U];
            sh4_top__DOT__core__DOT__ib0_y[8U] = vlSelf->sh4_top__DOT__core__DOT__ib0[8U];
        } else {
            sh4_top__DOT__core__DOT__ib0_y[0U] = Vsh4_top__ConstPool__CONST_h8599945e_0[0U];
            sh4_top__DOT__core__DOT__ib0_y[1U] = Vsh4_top__ConstPool__CONST_h8599945e_0[1U];
            sh4_top__DOT__core__DOT__ib0_y[2U] = Vsh4_top__ConstPool__CONST_h8599945e_0[2U];
            sh4_top__DOT__core__DOT__ib0_y[3U] = Vsh4_top__ConstPool__CONST_h8599945e_0[3U];
            sh4_top__DOT__core__DOT__ib0_y[4U] = Vsh4_top__ConstPool__CONST_h8599945e_0[4U];
            sh4_top__DOT__core__DOT__ib0_y[5U] = Vsh4_top__ConstPool__CONST_h8599945e_0[5U];
            sh4_top__DOT__core__DOT__ib0_y[6U] = Vsh4_top__ConstPool__CONST_h8599945e_0[6U];
            sh4_top__DOT__core__DOT__ib0_y[7U] = Vsh4_top__ConstPool__CONST_h8599945e_0[7U];
            sh4_top__DOT__core__DOT__ib0_y[8U] = Vsh4_top__ConstPool__CONST_h8599945e_0[8U];
        }
    }
    if ((1U & vlSelf->sh4_top__DOT__core__DOT__ib0[0U])) {
        sh4_top__DOT__core__DOT__ib0_z[0U] = sh4_top__DOT__core__DOT__ib0_x[0U];
        sh4_top__DOT__core__DOT__ib0_z[1U] = sh4_top__DOT__core__DOT__ib0_x[1U];
        sh4_top__DOT__core__DOT__ib0_z[2U] = sh4_top__DOT__core__DOT__ib0_x[2U];
        sh4_top__DOT__core__DOT__ib0_z[3U] = sh4_top__DOT__core__DOT__ib0_x[3U];
        sh4_top__DOT__core__DOT__ib0_z[4U] = sh4_top__DOT__core__DOT__ib0_x[4U];
        sh4_top__DOT__core__DOT__ib0_z[5U] = sh4_top__DOT__core__DOT__ib0_x[5U];
        sh4_top__DOT__core__DOT__ib0_z[6U] = sh4_top__DOT__core__DOT__ib0_x[6U];
        sh4_top__DOT__core__DOT__ib0_z[7U] = sh4_top__DOT__core__DOT__ib0_x[7U];
        sh4_top__DOT__core__DOT__ib0_z[8U] = sh4_top__DOT__core__DOT__ib0_x[8U];
    } else {
        sh4_top__DOT__core__DOT__ib0_z[0U] = vlSelf->sh4_top__DOT__core__DOT__nx[0U];
        sh4_top__DOT__core__DOT__ib0_z[1U] = vlSelf->sh4_top__DOT__core__DOT__nx[1U];
        sh4_top__DOT__core__DOT__ib0_z[2U] = vlSelf->sh4_top__DOT__core__DOT__nx[2U];
        sh4_top__DOT__core__DOT__ib0_z[3U] = vlSelf->sh4_top__DOT__core__DOT__nx[3U];
        sh4_top__DOT__core__DOT__ib0_z[4U] = vlSelf->sh4_top__DOT__core__DOT__nx[4U];
        sh4_top__DOT__core__DOT__ib0_z[5U] = vlSelf->sh4_top__DOT__core__DOT__nx[5U];
        sh4_top__DOT__core__DOT__ib0_z[6U] = vlSelf->sh4_top__DOT__core__DOT__nx[6U];
        sh4_top__DOT__core__DOT__ib0_z[7U] = vlSelf->sh4_top__DOT__core__DOT__nx[7U];
        sh4_top__DOT__core__DOT__ib0_z[8U] = vlSelf->sh4_top__DOT__core__DOT__nx[8U];
    }
    if (vlSelf->sh4_top__DOT__core__DOT__fe_redir) {
        if ((1U & vlSelf->sh4_top__DOT__core__DOT__ib0[0U])) {
            sh4_top__DOT__core__DOT__ib0_z[0U] = Vsh4_top__ConstPool__CONST_h8599945e_0[0U];
            sh4_top__DOT__core__DOT__ib0_z[1U] = Vsh4_top__ConstPool__CONST_h8599945e_0[1U];
            sh4_top__DOT__core__DOT__ib0_z[2U] = Vsh4_top__ConstPool__CONST_h8599945e_0[2U];
            sh4_top__DOT__core__DOT__ib0_z[3U] = Vsh4_top__ConstPool__CONST_h8599945e_0[3U];
            sh4_top__DOT__core__DOT__ib0_z[4U] = Vsh4_top__ConstPool__CONST_h8599945e_0[4U];
            sh4_top__DOT__core__DOT__ib0_z[5U] = Vsh4_top__ConstPool__CONST_h8599945e_0[5U];
            sh4_top__DOT__core__DOT__ib0_z[6U] = Vsh4_top__ConstPool__CONST_h8599945e_0[6U];
            sh4_top__DOT__core__DOT__ib0_z[7U] = Vsh4_top__ConstPool__CONST_h8599945e_0[7U];
            sh4_top__DOT__core__DOT__ib0_z[8U] = Vsh4_top__ConstPool__CONST_h8599945e_0[8U];
        } else if (vlSelf->sh4_top__DOT__core__DOT__k0) {
            sh4_top__DOT__core__DOT__ib0_z[0U] = vlSelf->sh4_top__DOT__core__DOT__nx[0U];
            sh4_top__DOT__core__DOT__ib0_z[1U] = vlSelf->sh4_top__DOT__core__DOT__nx[1U];
            sh4_top__DOT__core__DOT__ib0_z[2U] = vlSelf->sh4_top__DOT__core__DOT__nx[2U];
            sh4_top__DOT__core__DOT__ib0_z[3U] = vlSelf->sh4_top__DOT__core__DOT__nx[3U];
            sh4_top__DOT__core__DOT__ib0_z[4U] = vlSelf->sh4_top__DOT__core__DOT__nx[4U];
            sh4_top__DOT__core__DOT__ib0_z[5U] = vlSelf->sh4_top__DOT__core__DOT__nx[5U];
            sh4_top__DOT__core__DOT__ib0_z[6U] = vlSelf->sh4_top__DOT__core__DOT__nx[6U];
            sh4_top__DOT__core__DOT__ib0_z[7U] = vlSelf->sh4_top__DOT__core__DOT__nx[7U];
            sh4_top__DOT__core__DOT__ib0_z[8U] = vlSelf->sh4_top__DOT__core__DOT__nx[8U];
        } else {
            sh4_top__DOT__core__DOT__ib0_z[0U] = Vsh4_top__ConstPool__CONST_h8599945e_0[0U];
            sh4_top__DOT__core__DOT__ib0_z[1U] = Vsh4_top__ConstPool__CONST_h8599945e_0[1U];
            sh4_top__DOT__core__DOT__ib0_z[2U] = Vsh4_top__ConstPool__CONST_h8599945e_0[2U];
            sh4_top__DOT__core__DOT__ib0_z[3U] = Vsh4_top__ConstPool__CONST_h8599945e_0[3U];
            sh4_top__DOT__core__DOT__ib0_z[4U] = Vsh4_top__ConstPool__CONST_h8599945e_0[4U];
            sh4_top__DOT__core__DOT__ib0_z[5U] = Vsh4_top__ConstPool__CONST_h8599945e_0[5U];
            sh4_top__DOT__core__DOT__ib0_z[6U] = Vsh4_top__ConstPool__CONST_h8599945e_0[6U];
            sh4_top__DOT__core__DOT__ib0_z[7U] = Vsh4_top__ConstPool__CONST_h8599945e_0[7U];
            sh4_top__DOT__core__DOT__ib0_z[8U] = Vsh4_top__ConstPool__CONST_h8599945e_0[8U];
        }
    }
    if (vlSelf->sh4_top__DOT__core__DOT__iss) {
        vlSelf->sh4_top__DOT__core__DOT__ib0_n[0U] 
            = sh4_top__DOT__core__DOT__ib0_z[0U];
        vlSelf->sh4_top__DOT__core__DOT__ib0_n[1U] 
            = sh4_top__DOT__core__DOT__ib0_z[1U];
        vlSelf->sh4_top__DOT__core__DOT__ib0_n[2U] 
            = sh4_top__DOT__core__DOT__ib0_z[2U];
        vlSelf->sh4_top__DOT__core__DOT__ib0_n[3U] 
            = sh4_top__DOT__core__DOT__ib0_z[3U];
        vlSelf->sh4_top__DOT__core__DOT__ib0_n[4U] 
            = sh4_top__DOT__core__DOT__ib0_z[4U];
        vlSelf->sh4_top__DOT__core__DOT__ib0_n[5U] 
            = sh4_top__DOT__core__DOT__ib0_z[5U];
        vlSelf->sh4_top__DOT__core__DOT__ib0_n[6U] 
            = sh4_top__DOT__core__DOT__ib0_z[6U];
        vlSelf->sh4_top__DOT__core__DOT__ib0_n[7U] 
            = sh4_top__DOT__core__DOT__ib0_z[7U];
        vlSelf->sh4_top__DOT__core__DOT__ib0_n[8U] 
            = sh4_top__DOT__core__DOT__ib0_z[8U];
    } else {
        vlSelf->sh4_top__DOT__core__DOT__ib0_n[0U] 
            = sh4_top__DOT__core__DOT__ib0_y[0U];
        vlSelf->sh4_top__DOT__core__DOT__ib0_n[1U] 
            = sh4_top__DOT__core__DOT__ib0_y[1U];
        vlSelf->sh4_top__DOT__core__DOT__ib0_n[2U] 
            = sh4_top__DOT__core__DOT__ib0_y[2U];
        vlSelf->sh4_top__DOT__core__DOT__ib0_n[3U] 
            = sh4_top__DOT__core__DOT__ib0_y[3U];
        vlSelf->sh4_top__DOT__core__DOT__ib0_n[4U] 
            = sh4_top__DOT__core__DOT__ib0_y[4U];
        vlSelf->sh4_top__DOT__core__DOT__ib0_n[5U] 
            = sh4_top__DOT__core__DOT__ib0_y[5U];
        vlSelf->sh4_top__DOT__core__DOT__ib0_n[6U] 
            = sh4_top__DOT__core__DOT__ib0_y[6U];
        vlSelf->sh4_top__DOT__core__DOT__ib0_n[7U] 
            = sh4_top__DOT__core__DOT__ib0_y[7U];
        vlSelf->sh4_top__DOT__core__DOT__ib0_n[8U] 
            = sh4_top__DOT__core__DOT__ib0_y[8U];
    }
}

VL_ATTR_COLD void Vsh4_top___024root___stl_sequent__TOP__0(Vsh4_top___024root* vlSelf);
void Vsh4_top_sh4_decode___nba_sequent__TOP__sh4_top__DOT__core__DOT__decs__0(Vsh4_top_sh4_decode* vlSelf);
void Vsh4_top_sh4_decode___nba_sequent__TOP__sh4_top__DOT__core__DOT__decs2__0(Vsh4_top_sh4_decode* vlSelf);
void Vsh4_top_sh4_decode___nba_sequent__TOP__sh4_top__DOT__core__DOT__dec__0(Vsh4_top_sh4_decode* vlSelf);

VL_ATTR_COLD void Vsh4_top___024root___eval_stl(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___eval_stl\n"); );
    // Body
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vsh4_top___024root___stl_sequent__TOP__0(vlSelf);
        Vsh4_top_sh4_decode___nba_sequent__TOP__sh4_top__DOT__core__DOT__decs__0((&vlSymsp->TOP__sh4_top__DOT__core__DOT__decs));
        Vsh4_top_sh4_decode___nba_sequent__TOP__sh4_top__DOT__core__DOT__decs2__0((&vlSymsp->TOP__sh4_top__DOT__core__DOT__decs2));
        Vsh4_top_sh4_decode___nba_sequent__TOP__sh4_top__DOT__core__DOT__dec__0((&vlSymsp->TOP__sh4_top__DOT__core__DOT__dec));
        Vsh4_top___024root___stl_sequent__TOP__1(vlSelf);
    }
}
