// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vsh4_top.h for the primary calling header

#include "Vsh4_top__pch.h"
#include "Vsh4_top__Syms.h"
#include "Vsh4_top___024root.h"

#ifdef VL_DEBUG
VL_ATTR_COLD void Vsh4_top___024root___dump_triggers__ico(Vsh4_top___024root* vlSelf);
#endif  // VL_DEBUG

void Vsh4_top___024root___eval_triggers__ico(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___eval_triggers__ico\n"); );
    // Body
    vlSelf->__VicoTriggered.set(0U, (IData)(vlSelf->__VicoFirstIteration));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vsh4_top___024root___dump_triggers__ico(vlSelf);
    }
#endif
}

extern const VlWide<9>/*287:0*/ Vsh4_top__ConstPool__CONST_h8599945e_0;

VL_INLINE_OPT void Vsh4_top___024root___ico_sequent__TOP__1(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___ico_sequent__TOP__1\n"); );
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
                                             | (1U 
                                                & ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__d_seq)) 
                                                   | (IData)(vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.seq_last)))));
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

void Vsh4_top___024root___ico_sequent__TOP__0(Vsh4_top___024root* vlSelf);
void Vsh4_top_sh4_decode___ico_sequent__TOP__sh4_top__DOT__core__DOT__decs__0(Vsh4_top_sh4_decode* vlSelf);
void Vsh4_top_sh4_decode___ico_sequent__TOP__sh4_top__DOT__core__DOT__decs2__0(Vsh4_top_sh4_decode* vlSelf);
void Vsh4_top_sh4_decode___ico_sequent__TOP__sh4_top__DOT__core__DOT__dec__0(Vsh4_top_sh4_decode* vlSelf);

void Vsh4_top___024root___eval_ico(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___eval_ico\n"); );
    // Body
    if ((1ULL & vlSelf->__VicoTriggered.word(0U))) {
        Vsh4_top___024root___ico_sequent__TOP__0(vlSelf);
        Vsh4_top_sh4_decode___ico_sequent__TOP__sh4_top__DOT__core__DOT__decs__0((&vlSymsp->TOP__sh4_top__DOT__core__DOT__decs));
        Vsh4_top_sh4_decode___ico_sequent__TOP__sh4_top__DOT__core__DOT__decs2__0((&vlSymsp->TOP__sh4_top__DOT__core__DOT__decs2));
        Vsh4_top_sh4_decode___ico_sequent__TOP__sh4_top__DOT__core__DOT__dec__0((&vlSymsp->TOP__sh4_top__DOT__core__DOT__dec));
        Vsh4_top___024root___ico_sequent__TOP__1(vlSelf);
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vsh4_top___024root___dump_triggers__act(Vsh4_top___024root* vlSelf);
#endif  // VL_DEBUG

void Vsh4_top___024root___eval_triggers__act(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___eval_triggers__act\n"); );
    // Body
    vlSelf->__VactTriggered.set(0U, ((IData)(vlSelf->clk) 
                                     & (~ (IData)(vlSelf->__Vtrigprevexpr___TOP__clk__0))));
    vlSelf->__Vtrigprevexpr___TOP__clk__0 = vlSelf->clk;
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vsh4_top___024root___dump_triggers__act(vlSelf);
    }
#endif
}

VL_INLINE_OPT void Vsh4_top___024root___nba_sequent__TOP__0(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___nba_sequent__TOP__0\n"); );
    // Init
    CData/*0:0*/ sh4_top__DOT____VdfgTmp_h54e68e0f__0;
    sh4_top__DOT____VdfgTmp_h54e68e0f__0 = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT____VdfgTmp_h66f2ac44__0;
    sh4_top__DOT__core__DOT____VdfgTmp_h66f2ac44__0 = 0;
    QData/*63:0*/ sh4_top__DOT__core__DOT__mulu__DOT__p64;
    sh4_top__DOT__core__DOT__mulu__DOT__p64 = 0;
    QData/*63:0*/ sh4_top__DOT__core__DOT__mulu__DOT__sum;
    sh4_top__DOT__core__DOT__mulu__DOT__sum = 0;
    VlWide<3>/*64:0*/ sh4_top__DOT__core__DOT__mulu__DOT__sum48;
    VL_ZERO_W(65, sh4_top__DOT__core__DOT__mulu__DOT__sum48);
    IData/*31:0*/ sh4_top__DOT__core__DOT__mulu__DOT__w_sum;
    sh4_top__DOT__core__DOT__mulu__DOT__w_sum = 0;
    QData/*32:0*/ sh4_top__DOT__core__DOT__mulu__DOT__w_ext;
    sh4_top__DOT__core__DOT__mulu__DOT__w_ext = 0;
    SData/*9:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dd_a;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dd_a = 0;
    SData/*9:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dd_b;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dd_b = 0;
    VlWide<4>/*99:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s100;
    VL_ZERO_W(100, sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s100);
    VlWide<4>/*99:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lost_mask;
    VL_ZERO_W(100, sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lost_mask);
    IData/*23:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__m24;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__m24 = 0;
    IData/*23:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__mr;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__mr = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__guard;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__guard = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sticky;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sticky = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__up;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__up = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__carry;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__carry = 0;
    SData/*9:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ex6;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ex6 = 0;
    IData/*31:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__unnamedblk1__DOT__i;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__unnamedblk1__DOT__i = 0;
    SData/*9:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__c0;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__c0 = 0;
    SData/*9:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__c1;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__c1 = 0;
    CData/*1:0*/ sh4_top__DOT__dc__DOT__sq_k;
    sh4_top__DOT__dc__DOT__sq_k = 0;
    IData/*19:0*/ __Vfunc_fp_ri__44__Vfuncout;
    __Vfunc_fp_ri__44__Vfuncout = 0;
    CData/*0:0*/ __Vfunc_fp_ri__44__is_st;
    __Vfunc_fp_ri__44__is_st = 0;
    CData/*0:0*/ __Vfunc_fp_ri__44__is_dbl;
    __Vfunc_fp_ri__44__is_dbl = 0;
    CData/*0:0*/ __Vfunc_fp_ri__44__is_vec;
    __Vfunc_fp_ri__44__is_vec = 0;
    CData/*4:0*/ __Vfunc_fp_ri__44__fn;
    __Vfunc_fp_ri__44__fn = 0;
    CData/*4:0*/ __Vfunc_fp_ri__44__fm;
    __Vfunc_fp_ri__44__fm = 0;
    CData/*1:0*/ __Vfunc_fp_ri__44__fvn;
    __Vfunc_fp_ri__44__fvn = 0;
    CData/*4:0*/ __Vfunc_fp_ri__44__r0;
    __Vfunc_fp_ri__44__r0 = 0;
    CData/*4:0*/ __Vfunc_fp_ri__44__r1;
    __Vfunc_fp_ri__44__r1 = 0;
    CData/*4:0*/ __Vfunc_fp_ri__44__r2;
    __Vfunc_fp_ri__44__r2 = 0;
    CData/*4:0*/ __Vfunc_fp_ri__44__r3;
    __Vfunc_fp_ri__44__r3 = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__45__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__phys__45__Vfuncout = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__45__bank;
    __Vfunc_sh4_top__DOT__core__DOT__phys__45__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__45__b;
    __Vfunc_sh4_top__DOT__core__DOT__phys__45__b = 0;
    CData/*5:0*/ __Vfunc_adder_ctl__46__Vfuncout;
    __Vfunc_adder_ctl__46__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_adder_ctl__46__op;
    __Vfunc_adder_ctl__46__op = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__60__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__60__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__60__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__60__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__60__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__60__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__61__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__61__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__61__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__61__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__61__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__61__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__62__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__62__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__62__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__62__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__62__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__62__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__63__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__63__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__63__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__63__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__63__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__63__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__64__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__64__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__64__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__64__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__64__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__64__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__65__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__65__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__65__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__65__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__65__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__65__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__66__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__66__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__66__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__66__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__66__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__66__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__67__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__67__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__67__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__67__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__67__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__67__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__68__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__68__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__68__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__68__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__68__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__68__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__69__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__69__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__69__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__69__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__69__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__69__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__70__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__70__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__70__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__70__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__70__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__70__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__71__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__71__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__71__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__71__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__71__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__71__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__72__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__72__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__72__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__72__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__72__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__72__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__73__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__73__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__73__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__73__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__73__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__73__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__74__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__74__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__74__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__74__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__74__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__74__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__75__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__75__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__75__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__75__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__75__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__75__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__76__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__76__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__76__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__76__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__76__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__76__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__77__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__77__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__77__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__77__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__77__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__77__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__78__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__78__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__78__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__78__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__78__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__78__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__79__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__79__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__79__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__79__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__79__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__79__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__80__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__80__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__80__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__80__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__80__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__80__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__81__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__81__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__81__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__81__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__81__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__81__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__82__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__82__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__82__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__82__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__82__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__82__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__83__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__83__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__83__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__83__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__83__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__83__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__84__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__84__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__84__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__84__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__84__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__84__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__85__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__85__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__85__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__85__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__85__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__85__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__86__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__86__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__86__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__86__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__86__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__86__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__87__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__87__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__87__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__87__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__87__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__87__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__88__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__88__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__88__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__88__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__88__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__88__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__89__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__89__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__89__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__89__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__89__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__89__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__90__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__90__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__90__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__90__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__90__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__90__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__91__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__91__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__91__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__91__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__91__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__91__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__92__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__92__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__92__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__92__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__92__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__92__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__93__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__93__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__93__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__93__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__93__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__93__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__94__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__94__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__94__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__94__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__94__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__94__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__95__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__95__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__95__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__95__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__95__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__95__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__96__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__96__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__96__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__96__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__96__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__96__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__97__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__97__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__97__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__97__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__97__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__97__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__98__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__98__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__98__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__98__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__98__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__98__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__99__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__99__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__99__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__99__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__99__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__99__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__100__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__100__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__100__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__100__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__100__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__100__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__101__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__101__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__101__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__101__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__101__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__101__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__102__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__102__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__102__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__102__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__102__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__102__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__103__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__103__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__103__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__103__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__103__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__103__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__104__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__104__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__104__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__104__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__104__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__104__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__105__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__105__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__105__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__105__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__105__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__105__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__106__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__106__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__106__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__106__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__106__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__106__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__107__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__107__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__107__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__107__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__107__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__107__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__108__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__108__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__108__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__108__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__108__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__108__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__109__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__109__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__109__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__109__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__109__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__109__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__110__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__110__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__110__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__110__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__110__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__110__frb = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__111__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__111__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__111__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__111__f = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__111__frb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__111__frb = 0;
    QData/*37:0*/ __Vfunc_rnd_pack__117__Vfuncout;
    __Vfunc_rnd_pack__117__Vfuncout = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__117__s;
    __Vfunc_rnd_pack__117__s = 0;
    SData/*9:0*/ __Vfunc_rnd_pack__117__ex;
    __Vfunc_rnd_pack__117__ex = 0;
    IData/*23:0*/ __Vfunc_rnd_pack__117__m24;
    __Vfunc_rnd_pack__117__m24 = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__117__guard;
    __Vfunc_rnd_pack__117__guard = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__117__sticky;
    __Vfunc_rnd_pack__117__sticky = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__117__rm;
    __Vfunc_rnd_pack__117__rm = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__117__up;
    __Vfunc_rnd_pack__117__up = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__117__carry;
    __Vfunc_rnd_pack__117__carry = 0;
    IData/*23:0*/ __Vfunc_rnd_pack__117__mr;
    __Vfunc_rnd_pack__117__mr = 0;
    SData/*9:0*/ __Vfunc_rnd_pack__117__e6;
    __Vfunc_rnd_pack__117__e6 = 0;
    CData/*5:0*/ __Vfunc_rnd_pack__117__fl;
    __Vfunc_rnd_pack__117__fl = 0;
    IData/*31:0*/ __Vfunc_rnd_pack__117__res;
    __Vfunc_rnd_pack__117__res = 0;
    QData/*37:0*/ __Vfunc_rnd_pack__118__Vfuncout;
    __Vfunc_rnd_pack__118__Vfuncout = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__118__s;
    __Vfunc_rnd_pack__118__s = 0;
    SData/*9:0*/ __Vfunc_rnd_pack__118__ex;
    __Vfunc_rnd_pack__118__ex = 0;
    IData/*23:0*/ __Vfunc_rnd_pack__118__m24;
    __Vfunc_rnd_pack__118__m24 = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__118__guard;
    __Vfunc_rnd_pack__118__guard = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__118__sticky;
    __Vfunc_rnd_pack__118__sticky = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__118__rm;
    __Vfunc_rnd_pack__118__rm = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__118__up;
    __Vfunc_rnd_pack__118__up = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__118__carry;
    __Vfunc_rnd_pack__118__carry = 0;
    IData/*23:0*/ __Vfunc_rnd_pack__118__mr;
    __Vfunc_rnd_pack__118__mr = 0;
    SData/*9:0*/ __Vfunc_rnd_pack__118__e6;
    __Vfunc_rnd_pack__118__e6 = 0;
    CData/*5:0*/ __Vfunc_rnd_pack__118__fl;
    __Vfunc_rnd_pack__118__fl = 0;
    IData/*31:0*/ __Vfunc_rnd_pack__118__res;
    __Vfunc_rnd_pack__118__res = 0;
    CData/*2:0*/ __Vfunc_kind__119__Vfuncout;
    __Vfunc_kind__119__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_kind__119__x;
    __Vfunc_kind__119__x = 0;
    CData/*0:0*/ __Vfunc_kind__119__dn;
    __Vfunc_kind__119__dn = 0;
    CData/*7:0*/ __Vfunc_kind__119__e;
    __Vfunc_kind__119__e = 0;
    IData/*22:0*/ __Vfunc_kind__119__f;
    __Vfunc_kind__119__f = 0;
    IData/*31:0*/ __Vfunc_kind__120__x;
    __Vfunc_kind__120__x = 0;
    CData/*0:0*/ __Vfunc_kind__120__dn;
    __Vfunc_kind__120__dn = 0;
    CData/*7:0*/ __Vfunc_kind__120__e;
    __Vfunc_kind__120__e = 0;
    IData/*22:0*/ __Vfunc_kind__120__f;
    __Vfunc_kind__120__f = 0;
    CData/*1:0*/ __Vdly__sh4_top__DOT__core__DOT__x_cnt;
    __Vdly__sh4_top__DOT__core__DOT__x_cnt = 0;
    IData/*31:0*/ __Vdly__sh4_top__DOT__core__DOT__fpc;
    __Vdly__sh4_top__DOT__core__DOT__fpc = 0;
    CData/*3:0*/ __Vdly__sh4_top__DOT__core__DOT__qh;
    __Vdly__sh4_top__DOT__core__DOT__qh = 0;
    CData/*3:0*/ __Vdly__sh4_top__DOT__core__DOT__qt;
    __Vdly__sh4_top__DOT__core__DOT__qt = 0;
    CData/*3:0*/ __Vdlyvdim0__sh4_top__DOT__core__DOT__q_h__v0;
    __Vdlyvdim0__sh4_top__DOT__core__DOT__q_h__v0 = 0;
    SData/*15:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__q_h__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__q_h__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__core__DOT__q_h__v0;
    __Vdlyvset__sh4_top__DOT__core__DOT__q_h__v0 = 0;
    CData/*3:0*/ __Vdlyvdim0__sh4_top__DOT__core__DOT__q_pz__v0;
    __Vdlyvdim0__sh4_top__DOT__core__DOT__q_pz__v0 = 0;
    CData/*3:0*/ __Vdlyvdim0__sh4_top__DOT__core__DOT__q_h__v1;
    __Vdlyvdim0__sh4_top__DOT__core__DOT__q_h__v1 = 0;
    SData/*15:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__q_h__v1;
    __Vdlyvval__sh4_top__DOT__core__DOT__q_h__v1 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__core__DOT__q_h__v1;
    __Vdlyvset__sh4_top__DOT__core__DOT__q_h__v1 = 0;
    CData/*3:0*/ __Vdlyvdim0__sh4_top__DOT__core__DOT__q_pz__v1;
    __Vdlyvdim0__sh4_top__DOT__core__DOT__q_pz__v1 = 0;
    CData/*3:0*/ __Vdlyvdim0__sh4_top__DOT__core__DOT__q_h__v2;
    __Vdlyvdim0__sh4_top__DOT__core__DOT__q_h__v2 = 0;
    SData/*15:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__q_h__v2;
    __Vdlyvval__sh4_top__DOT__core__DOT__q_h__v2 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__core__DOT__q_h__v2;
    __Vdlyvset__sh4_top__DOT__core__DOT__q_h__v2 = 0;
    CData/*3:0*/ __Vdlyvdim0__sh4_top__DOT__core__DOT__q_pz__v2;
    __Vdlyvdim0__sh4_top__DOT__core__DOT__q_pz__v2 = 0;
    CData/*3:0*/ __Vdlyvdim0__sh4_top__DOT__core__DOT__q_h__v3;
    __Vdlyvdim0__sh4_top__DOT__core__DOT__q_h__v3 = 0;
    SData/*15:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__q_h__v3;
    __Vdlyvval__sh4_top__DOT__core__DOT__q_h__v3 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__core__DOT__q_h__v3;
    __Vdlyvset__sh4_top__DOT__core__DOT__q_h__v3 = 0;
    CData/*3:0*/ __Vdlyvdim0__sh4_top__DOT__core__DOT__q_pz__v3;
    __Vdlyvdim0__sh4_top__DOT__core__DOT__q_pz__v3 = 0;
    CData/*3:0*/ __Vdlyvdim0__sh4_top__DOT__core__DOT__q_h__v4;
    __Vdlyvdim0__sh4_top__DOT__core__DOT__q_h__v4 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__core__DOT__q_h__v4;
    __Vdlyvset__sh4_top__DOT__core__DOT__q_h__v4 = 0;
    CData/*3:0*/ __Vdlyvdim0__sh4_top__DOT__core__DOT__q_pz__v4;
    __Vdlyvdim0__sh4_top__DOT__core__DOT__q_pz__v4 = 0;
    CData/*2:0*/ __Vdly__sh4_top__DOT__core__DOT__f_stale;
    __Vdly__sh4_top__DOT__core__DOT__f_stale = 0;
    CData/*0:0*/ __Vdly__sh4_top__DOT__core__DOT__pz_pend;
    __Vdly__sh4_top__DOT__core__DOT__pz_pend = 0;
    CData/*0:0*/ __Vdly__sh4_top__DOT__core__DOT__sr_bl;
    __Vdly__sh4_top__DOT__core__DOT__sr_bl = 0;
    CData/*0:0*/ __Vdly__sh4_top__DOT__core__DOT__sleep_q;
    __Vdly__sh4_top__DOT__core__DOT__sleep_q = 0;
    CData/*1:0*/ __Vdly__sh4_top__DOT__core__DOT__x_kind;
    __Vdly__sh4_top__DOT__core__DOT__x_kind = 0;
    SData/*11:0*/ __Vdly__sh4_top__DOT__core__DOT__x_code;
    __Vdly__sh4_top__DOT__core__DOT__x_code = 0;
    CData/*0:0*/ __Vdly__sh4_top__DOT__core__DOT__x_is_trapa;
    __Vdly__sh4_top__DOT__core__DOT__x_is_trapa = 0;
    CData/*7:0*/ __Vdly__sh4_top__DOT__core__DOT__x_tra;
    __Vdly__sh4_top__DOT__core__DOT__x_tra = 0;
    IData/*31:0*/ __Vdly__sh4_top__DOT__core__DOT__x_spcv;
    __Vdly__sh4_top__DOT__core__DOT__x_spcv = 0;
    CData/*0:0*/ __Vdly__sh4_top__DOT__core__DOT__x_has_tea;
    __Vdly__sh4_top__DOT__core__DOT__x_has_tea = 0;
    IData/*31:0*/ __Vdly__sh4_top__DOT__core__DOT__x_teav;
    __Vdly__sh4_top__DOT__core__DOT__x_teav = 0;
    IData/*28:0*/ __Vdly__sh4_top__DOT__core__DOT__fa;
    __Vdly__sh4_top__DOT__core__DOT__fa = 0;
    CData/*4:0*/ __Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0__v0;
    __Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0__v0 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0__v0;
    __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0__v0 = 0;
    CData/*4:0*/ __Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1__v0;
    __Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1__v0 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1__v0;
    __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1__v0 = 0;
    CData/*4:0*/ __Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0__v0;
    __Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0__v0 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0__v0;
    __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0__v0 = 0;
    CData/*4:0*/ __Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1__v0;
    __Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1__v0 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1__v0;
    __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1__v0 = 0;
    CData/*4:0*/ __Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0__v0;
    __Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0__v0 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0__v0;
    __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0__v0 = 0;
    CData/*4:0*/ __Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1__v0;
    __Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1__v0 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1__v0;
    __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1__v0 = 0;
    CData/*4:0*/ __Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0__v0;
    __Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0__v0 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0__v0;
    __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0__v0 = 0;
    CData/*4:0*/ __Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1__v0;
    __Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1__v0 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1__v0;
    __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1__v0 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q__v0 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q__v1;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q__v1 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q__v2;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q__v2 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q__v3;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q__v3 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr__v0 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr__v1;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr__v1 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr__v2;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr__v2 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr__v3;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr__v3 = 0;
    CData/*0:0*/ __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr = 0;
    CData/*0:0*/ __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__sz;
    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__sz = 0;
    CData/*4:0*/ __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__flagr;
    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__flagr = 0;
    CData/*3:0*/ __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st;
    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 0;
    CData/*2:0*/ __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__got;
    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__got = 0;
    CData/*2:0*/ __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__row;
    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__row = 0;
    CData/*0:0*/ __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ph;
    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ph = 0;
    IData/*31:0*/ __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpul;
    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpul = 0;
    CData/*1:0*/ __Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ft__v0;
    __Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ft__v0 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ft__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ft__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ft__v0;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ft__v0 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs__v0;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs__v0 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v0;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v0 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v1;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v1 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v1;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v1 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v2;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v2 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v3;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v3 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v4;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v4 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v4;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v4 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v5;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v5 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v5;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v5 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v6;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v6 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v7;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v7 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs__v1;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs__v1 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs__v1;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs__v1 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs__v2;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs__v2 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs__v3;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs__v3 = 0;
    CData/*4:0*/ __Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0__v0;
    __Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0__v0 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0__v0;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0__v0 = 0;
    CData/*4:0*/ __Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1__v0;
    __Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1__v0 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1__v0;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1__v0 = 0;
    CData/*4:0*/ __Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0__v0;
    __Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0__v0 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0__v0;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0__v0 = 0;
    CData/*4:0*/ __Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1__v0;
    __Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1__v0 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1__v0;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1__v0 = 0;
    CData/*4:0*/ __Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0__v0;
    __Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0__v0 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0__v0;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0__v0 = 0;
    CData/*4:0*/ __Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1__v0;
    __Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1__v0 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1__v0;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1__v0 = 0;
    CData/*4:0*/ __Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0__v0;
    __Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0__v0 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0__v0;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0__v0 = 0;
    CData/*4:0*/ __Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1__v0;
    __Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1__v0 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1__v0;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1__v0 = 0;
    CData/*2:0*/ __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__st;
    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__st = 0;
    CData/*4:0*/ __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__cnt;
    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__cnt = 0;
    CData/*2:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1__v0 = 0;
    CData/*2:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1__v1;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1__v1 = 0;
    CData/*2:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1__v2;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1__v2 = 0;
    CData/*2:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1__v3;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1__v3 = 0;
    CData/*2:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1__v0 = 0;
    CData/*2:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1__v1;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1__v1 = 0;
    CData/*2:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1__v2;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1__v2 = 0;
    CData/*2:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1__v3;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1__v3 = 0;
    IData/*23:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mx1__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mx1__v0 = 0;
    IData/*23:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mx1__v1;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mx1__v1 = 0;
    IData/*23:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mx1__v2;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mx1__v2 = 0;
    IData/*23:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mx1__v3;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mx1__v3 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1__v0 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1__v1;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1__v1 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1__v2;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1__v2 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1__v3;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1__v3 = 0;
    IData/*23:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__my1__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__my1__v0 = 0;
    IData/*23:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__my1__v1;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__my1__v1 = 0;
    IData/*23:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__my1__v2;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__my1__v2 = 0;
    IData/*23:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__my1__v3;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__my1__v3 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep1__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep1__v0 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep1__v1;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep1__v1 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep1__v2;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep1__v2 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep1__v3;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep1__v3 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep2__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep2__v0 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep2__v1;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep2__v1 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep2__v2;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep2__v2 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep2__v3;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep2__v3 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps2__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps2__v0 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps2__v1;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps2__v1 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps2__v2;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps2__v2 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps2__v3;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps2__v3 = 0;
    QData/*47:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2__v0 = 0;
    QData/*47:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2__v1;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2__v1 = 0;
    QData/*47:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2__v2;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2__v2 = 0;
    QData/*47:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2__v3;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2__v3 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz2__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz2__v0 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz2__v1;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz2__v1 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz2__v2;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz2__v2 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz2__v3;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz2__v3 = 0;
    QData/*47:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn3__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn3__v0 = 0;
    QData/*47:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn3__v1;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn3__v1 = 0;
    QData/*47:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn3__v2;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn3__v2 = 0;
    QData/*47:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn3__v3;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn3__v3 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3__v0 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3__v1;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3__v1 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3__v2;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3__v2 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3__v3;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3__v3 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps3__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps3__v0 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps3__v1;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps3__v1 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps3__v2;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps3__v2 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps3__v3;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps3__v3 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3__v0 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3__v1;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3__v1 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3__v2;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3__v2 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3__v3;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3__v3 = 0;
    QData/*47:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4__v0 = 0;
    QData/*47:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4__v1;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4__v1 = 0;
    QData/*47:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4__v2;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4__v2 = 0;
    QData/*47:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4__v3;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4__v3 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4__v0 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4__v1;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4__v1 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4__v2;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4__v2 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4__v3;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4__v3 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps4__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps4__v0 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps4__v1;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps4__v1 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps4__v2;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps4__v2 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps4__v3;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps4__v3 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4__v0 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4__v1;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4__v1 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4__v2;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4__v2 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4__v3;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4__v3 = 0;
    QData/*51:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5__v0 = 0;
    QData/*51:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5__v1;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5__v1 = 0;
    QData/*51:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5__v2;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5__v2 = 0;
    QData/*51:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5__v3;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5__v3 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps5__v0;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps5__v0 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps5__v1;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps5__v1 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps5__v2;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps5__v2 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps5__v3;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps5__v3 = 0;
    CData/*2:0*/ __Vdly__sh4_top__DOT__dc__DOT__wf_r;
    __Vdly__sh4_top__DOT__dc__DOT__wf_r = 0;
    CData/*3:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__sq__v0;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__sq__v0 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__sq__v0;
    __Vdlyvval__sh4_top__DOT__dc__DOT__sq__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__sq__v0;
    __Vdlyvset__sh4_top__DOT__dc__DOT__sq__v0 = 0;
    CData/*3:0*/ __Vdly__sh4_top__DOT__dc__DOT__wf_n;
    __Vdly__sh4_top__DOT__dc__DOT__wf_n = 0;
    CData/*0:0*/ __Vdly__sh4_top__DOT__dc__DOT__ub_w;
    __Vdly__sh4_top__DOT__dc__DOT__ub_w = 0;
    CData/*2:0*/ __Vdly__sh4_top__DOT__dc__DOT__sq_st;
    __Vdly__sh4_top__DOT__dc__DOT__sq_st = 0;
    CData/*0:0*/ __Vdly__sh4_top__DOT__dc__DOT__kind_fill;
    __Vdly__sh4_top__DOT__dc__DOT__kind_fill = 0;
    CData/*1:0*/ __Vdly__sh4_top__DOT__dc__DOT__beat;
    __Vdly__sh4_top__DOT__dc__DOT__beat = 0;
    SData/*8:0*/ __Vdly__sh4_top__DOT__dc__DOT__inv_cnt;
    __Vdly__sh4_top__DOT__dc__DOT__inv_cnt = 0;
    CData/*0:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__ub_d__v0;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__ub_d__v0 = 0;
    IData/*31:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__ub_d__v0;
    __Vdlyvval__sh4_top__DOT__dc__DOT__ub_d__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__ub_d__v0;
    __Vdlyvset__sh4_top__DOT__dc__DOT__ub_d__v0 = 0;
    CData/*0:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__ub_a__v0;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__ub_a__v0 = 0;
    IData/*26:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__ub_a__v0;
    __Vdlyvval__sh4_top__DOT__dc__DOT__ub_a__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__ub_a__v0;
    __Vdlyvset__sh4_top__DOT__dc__DOT__ub_a__v0 = 0;
    CData/*2:0*/ __Vdly__sh4_top__DOT__dc__DOT__wf_w;
    __Vdly__sh4_top__DOT__dc__DOT__wf_w = 0;
    CData/*2:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__wf__v0;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__wf__v0 = 0;
    QData/*62:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__wf__v0;
    __Vdlyvval__sh4_top__DOT__dc__DOT__wf__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__wf__v0;
    __Vdlyvset__sh4_top__DOT__dc__DOT__wf__v0 = 0;
    SData/*8:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v0;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v0 = 0;
    CData/*3:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v0;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v0;
    __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v0;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v0 = 0;
    SData/*8:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v1;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v1 = 0;
    CData/*3:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v1;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v1 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v1;
    __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v1 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v1;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v1 = 0;
    SData/*8:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v2;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v2 = 0;
    CData/*3:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v2;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v2 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v2;
    __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v2 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v2;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v2 = 0;
    SData/*8:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v3;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v3 = 0;
    CData/*3:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v3;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v3 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v3;
    __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v3 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v3;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v3 = 0;
    SData/*8:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v4;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v4 = 0;
    CData/*3:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v4;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v4 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v4;
    __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v4 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v4;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v4 = 0;
    SData/*8:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v5;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v5 = 0;
    CData/*3:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v5;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v5 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v5;
    __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v5 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v5;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v5 = 0;
    SData/*8:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v6;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v6 = 0;
    CData/*3:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v6;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v6 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v6;
    __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v6 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v6;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v6 = 0;
    SData/*8:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v7;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v7 = 0;
    CData/*3:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v7;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v7 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v7;
    __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v7 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v7;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v7 = 0;
    SData/*8:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v8;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v8 = 0;
    CData/*3:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v8;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v8 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v8;
    __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v8 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v8;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v8 = 0;
    SData/*8:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v9;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v9 = 0;
    CData/*3:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v9;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v9 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v9;
    __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v9 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v9;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v9 = 0;
    SData/*8:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v10;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v10 = 0;
    CData/*3:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v10;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v10 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v10;
    __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v10 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v10;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v10 = 0;
    SData/*8:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v11;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v11 = 0;
    CData/*3:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v11;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v11 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v11;
    __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v11 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v11;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v11 = 0;
    SData/*8:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v12;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v12 = 0;
    CData/*3:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v12;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v12 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v12;
    __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v12 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v12;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v12 = 0;
    SData/*8:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v13;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v13 = 0;
    CData/*3:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v13;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v13 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v13;
    __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v13 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v13;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v13 = 0;
    SData/*8:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v14;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v14 = 0;
    CData/*3:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v14;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v14 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v14;
    __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v14 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v14;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v14 = 0;
    SData/*8:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v15;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v15 = 0;
    CData/*3:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v15;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v15 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v15;
    __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v15 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v15;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v15 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v0;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v0 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v0;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v0;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v0;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v0 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v1;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v1 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v1;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v1 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v1;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v1 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v1;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v1 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v2;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v2 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v2;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v2 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v2;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v2 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v2;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v2 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v3;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v3 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v3;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v3 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v3;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v3 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v3;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v3 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v4;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v4 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v4;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v4 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v4;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v4 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v4;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v4 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v5;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v5 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v5;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v5 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v5;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v5 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v5;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v5 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v6;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v6 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v6;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v6 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v6;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v6 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v6;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v6 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v7;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v7 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v7;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v7 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v7;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v7 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v7;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v7 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v8;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v8 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v8;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v8 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v8;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v8 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v8;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v8 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v9;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v9 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v9;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v9 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v9;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v9 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v9;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v9 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v10;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v10 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v10;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v10 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v10;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v10 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v10;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v10 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v11;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v11 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v11;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v11 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v11;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v11 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v11;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v11 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v12;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v12 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v12;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v12 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v12;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v12 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v12;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v12 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v13;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v13 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v13;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v13 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v13;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v13 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v13;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v13 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v14;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v14 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v14;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v14 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v14;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v14 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v14;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v14 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v15;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v15 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v15;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v15 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v15;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v15 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v15;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v15 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v16;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v16 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v16;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v16 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v16;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v16 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v16;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v16 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v17;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v17 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v17;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v17 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v17;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v17 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v17;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v17 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v18;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v18 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v18;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v18 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v18;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v18 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v18;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v18 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v19;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v19 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v19;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v19 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v19;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v19 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v19;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v19 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v20;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v20 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v20;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v20 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v20;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v20 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v20;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v20 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v21;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v21 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v21;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v21 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v21;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v21 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v21;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v21 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v22;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v22 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v22;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v22 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v22;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v22 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v22;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v22 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v23;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v23 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v23;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v23 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v23;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v23 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v23;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v23 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v24;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v24 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v24;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v24 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v24;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v24 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v24;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v24 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v25;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v25 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v25;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v25 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v25;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v25 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v25;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v25 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v26;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v26 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v26;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v26 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v26;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v26 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v26;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v26 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v27;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v27 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v27;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v27 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v27;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v27 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v27;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v27 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v28;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v28 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v28;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v28 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v28;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v28 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v28;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v28 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v29;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v29 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v29;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v29 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v29;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v29 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v29;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v29 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v30;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v30 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v30;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v30 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v30;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v30 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v30;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v30 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v31;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v31 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v31;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v31 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v31;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v31 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v31;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v31 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v0;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v0 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v0;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v0;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v0;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v0 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v1;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v1 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v1;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v1 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v1;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v1 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v1;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v1 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v2;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v2 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v2;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v2 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v2;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v2 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v2;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v2 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v3;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v3 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v3;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v3 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v3;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v3 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v3;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v3 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v4;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v4 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v4;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v4 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v4;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v4 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v4;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v4 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v5;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v5 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v5;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v5 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v5;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v5 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v5;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v5 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v6;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v6 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v6;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v6 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v6;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v6 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v6;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v6 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v7;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v7 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v7;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v7 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v7;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v7 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v7;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v7 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v8;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v8 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v8;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v8 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v8;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v8 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v8;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v8 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v9;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v9 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v9;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v9 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v9;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v9 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v9;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v9 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v10;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v10 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v10;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v10 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v10;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v10 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v10;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v10 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v11;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v11 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v11;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v11 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v11;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v11 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v11;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v11 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v12;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v12 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v12;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v12 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v12;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v12 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v12;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v12 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v13;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v13 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v13;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v13 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v13;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v13 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v13;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v13 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v14;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v14 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v14;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v14 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v14;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v14 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v14;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v14 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v15;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v15 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v15;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v15 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v15;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v15 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v15;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v15 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v16;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v16 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v16;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v16 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v16;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v16 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v16;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v16 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v17;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v17 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v17;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v17 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v17;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v17 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v17;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v17 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v18;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v18 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v18;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v18 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v18;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v18 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v18;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v18 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v19;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v19 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v19;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v19 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v19;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v19 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v19;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v19 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v20;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v20 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v20;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v20 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v20;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v20 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v20;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v20 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v21;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v21 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v21;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v21 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v21;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v21 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v21;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v21 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v22;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v22 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v22;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v22 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v22;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v22 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v22;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v22 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v23;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v23 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v23;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v23 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v23;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v23 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v23;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v23 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v24;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v24 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v24;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v24 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v24;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v24 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v24;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v24 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v25;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v25 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v25;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v25 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v25;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v25 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v25;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v25 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v26;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v26 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v26;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v26 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v26;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v26 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v26;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v26 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v27;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v27 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v27;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v27 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v27;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v27 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v27;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v27 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v28;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v28 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v28;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v28 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v28;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v28 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v28;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v28 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v29;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v29 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v29;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v29 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v29;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v29 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v29;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v29 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v30;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v30 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v30;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v30 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v30;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v30 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v30;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v30 = 0;
    SData/*10:0*/ __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v31;
    __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v31 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v31;
    __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v31 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v31;
    __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v31 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v31;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v31 = 0;
    CData/*2:0*/ __Vdly__sh4_top__DOT__ic__DOT__st;
    __Vdly__sh4_top__DOT__ic__DOT__st = 0;
    CData/*0:0*/ __Vdly__sh4_top__DOT__ic__DOT__a_v;
    __Vdly__sh4_top__DOT__ic__DOT__a_v = 0;
    CData/*7:0*/ __Vdly__sh4_top__DOT__ic__DOT__inv_cnt;
    __Vdly__sh4_top__DOT__ic__DOT__inv_cnt = 0;
    CData/*1:0*/ __Vdly__sh4_top__DOT__ic__DOT__beat;
    __Vdly__sh4_top__DOT__ic__DOT__beat = 0;
    CData/*0:0*/ __Vdly__sh4_top__DOT__ic__DOT__a_fill;
    __Vdly__sh4_top__DOT__ic__DOT__a_fill = 0;
    CData/*0:0*/ __Vdly__sh4_top__DOT__ic__DOT__ici_pend;
    __Vdly__sh4_top__DOT__ic__DOT__ici_pend = 0;
    CData/*7:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v0;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v0 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v0;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v0;
    __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v0;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v0 = 0;
    CData/*7:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v1;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v1 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v1;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v1 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v1;
    __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v1 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v1;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v1 = 0;
    CData/*7:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v2;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v2 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v2;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v2 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v2;
    __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v2 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v2;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v2 = 0;
    CData/*7:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v3;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v3 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v3;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v3 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v3;
    __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v3 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v3;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v3 = 0;
    CData/*7:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v4;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v4 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v4;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v4 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v4;
    __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v4 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v4;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v4 = 0;
    CData/*7:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v5;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v5 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v5;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v5 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v5;
    __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v5 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v5;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v5 = 0;
    CData/*7:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v6;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v6 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v6;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v6 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v6;
    __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v6 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v6;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v6 = 0;
    CData/*7:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v7;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v7 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v7;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v7 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v7;
    __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v7 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v7;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v7 = 0;
    CData/*7:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v8;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v8 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v8;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v8 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v8;
    __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v8 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v8;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v8 = 0;
    CData/*7:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v9;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v9 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v9;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v9 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v9;
    __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v9 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v9;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v9 = 0;
    CData/*7:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v10;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v10 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v10;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v10 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v10;
    __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v10 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v10;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v10 = 0;
    CData/*7:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v11;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v11 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v11;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v11 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v11;
    __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v11 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v11;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v11 = 0;
    CData/*7:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v12;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v12 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v12;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v12 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v12;
    __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v12 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v12;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v12 = 0;
    CData/*7:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v13;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v13 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v13;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v13 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v13;
    __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v13 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v13;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v13 = 0;
    CData/*7:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v14;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v14 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v14;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v14 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v14;
    __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v14 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v14;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v14 = 0;
    CData/*7:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v15;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v15 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v15;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v15 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v15;
    __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v15 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v15;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v15 = 0;
    CData/*7:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v16;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v16 = 0;
    CData/*4:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v16;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v16 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v16;
    __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v16 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v16;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v16 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v0;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v0 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v0;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v0;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v0;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v0 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v1;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v1 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v1;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v1 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v1;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v1 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v1;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v1 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v2;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v2 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v2;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v2 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v2;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v2 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v2;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v2 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v3;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v3 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v3;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v3 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v3;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v3 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v3;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v3 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v4;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v4 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v4;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v4 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v4;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v4 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v4;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v4 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v5;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v5 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v5;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v5 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v5;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v5 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v5;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v5 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v6;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v6 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v6;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v6 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v6;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v6 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v6;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v6 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v7;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v7 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v7;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v7 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v7;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v7 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v7;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v7 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v8;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v8 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v8;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v8 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v8;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v8 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v8;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v8 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v9;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v9 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v9;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v9 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v9;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v9 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v9;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v9 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v10;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v10 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v10;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v10 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v10;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v10 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v10;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v10 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v11;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v11 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v11;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v11 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v11;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v11 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v11;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v11 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v12;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v12 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v12;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v12 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v12;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v12 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v12;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v12 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v13;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v13 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v13;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v13 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v13;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v13 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v13;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v13 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v14;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v14 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v14;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v14 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v14;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v14 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v14;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v14 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v15;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v15 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v15;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v15 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v15;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v15 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v15;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v15 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v16;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v16 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v16;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v16 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v16;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v16 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v16;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v16 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v17;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v17 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v17;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v17 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v17;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v17 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v17;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v17 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v18;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v18 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v18;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v18 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v18;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v18 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v18;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v18 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v19;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v19 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v19;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v19 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v19;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v19 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v19;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v19 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v20;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v20 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v20;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v20 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v20;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v20 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v20;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v20 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v21;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v21 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v21;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v21 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v21;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v21 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v21;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v21 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v22;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v22 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v22;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v22 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v22;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v22 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v22;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v22 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v23;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v23 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v23;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v23 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v23;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v23 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v23;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v23 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v24;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v24 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v24;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v24 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v24;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v24 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v24;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v24 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v25;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v25 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v25;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v25 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v25;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v25 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v25;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v25 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v26;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v26 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v26;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v26 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v26;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v26 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v26;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v26 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v27;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v27 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v27;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v27 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v27;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v27 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v27;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v27 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v28;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v28 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v28;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v28 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v28;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v28 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v28;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v28 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v29;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v29 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v29;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v29 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v29;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v29 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v29;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v29 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v30;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v30 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v30;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v30 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v30;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v30 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v30;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v30 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v31;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v31 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v31;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v31 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v31;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v31 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v31;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v31 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v32;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v32 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v32;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v32 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v32;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v32 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v32;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v32 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v33;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v33 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v33;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v33 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v33;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v33 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v33;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v33 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v34;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v34 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v34;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v34 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v34;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v34 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v34;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v34 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v35;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v35 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v35;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v35 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v35;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v35 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v35;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v35 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v36;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v36 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v36;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v36 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v36;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v36 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v36;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v36 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v37;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v37 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v37;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v37 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v37;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v37 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v37;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v37 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v38;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v38 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v38;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v38 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v38;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v38 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v38;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v38 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v39;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v39 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v39;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v39 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v39;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v39 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v39;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v39 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v40;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v40 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v40;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v40 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v40;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v40 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v40;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v40 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v41;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v41 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v41;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v41 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v41;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v41 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v41;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v41 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v42;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v42 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v42;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v42 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v42;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v42 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v42;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v42 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v43;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v43 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v43;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v43 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v43;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v43 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v43;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v43 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v44;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v44 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v44;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v44 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v44;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v44 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v44;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v44 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v45;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v45 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v45;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v45 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v45;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v45 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v45;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v45 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v46;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v46 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v46;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v46 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v46;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v46 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v46;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v46 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v47;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v47 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v47;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v47 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v47;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v47 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v47;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v47 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v48;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v48 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v48;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v48 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v48;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v48 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v48;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v48 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v49;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v49 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v49;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v49 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v49;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v49 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v49;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v49 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v50;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v50 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v50;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v50 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v50;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v50 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v50;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v50 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v51;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v51 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v51;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v51 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v51;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v51 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v51;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v51 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v52;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v52 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v52;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v52 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v52;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v52 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v52;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v52 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v53;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v53 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v53;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v53 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v53;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v53 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v53;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v53 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v54;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v54 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v54;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v54 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v54;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v54 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v54;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v54 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v55;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v55 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v55;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v55 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v55;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v55 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v55;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v55 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v56;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v56 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v56;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v56 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v56;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v56 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v56;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v56 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v57;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v57 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v57;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v57 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v57;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v57 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v57;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v57 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v58;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v58 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v58;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v58 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v58;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v58 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v58;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v58 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v59;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v59 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v59;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v59 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v59;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v59 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v59;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v59 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v60;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v60 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v60;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v60 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v60;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v60 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v60;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v60 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v61;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v61 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v61;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v61 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v61;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v61 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v61;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v61 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v62;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v62 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v62;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v62 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v62;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v62 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v62;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v62 = 0;
    SData/*9:0*/ __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v63;
    __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v63 = 0;
    CData/*5:0*/ __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v63;
    __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v63 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v63;
    __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v63 = 0;
    CData/*0:0*/ __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v63;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v63 = 0;
    VlWide<3>/*95:0*/ __Vtemp_6;
    VlWide<3>/*95:0*/ __Vtemp_7;
    VlWide<3>/*95:0*/ __Vtemp_8;
    VlWide<4>/*127:0*/ __Vtemp_13;
    VlWide<3>/*95:0*/ __Vtemp_16;
    VlWide<3>/*95:0*/ __Vtemp_17;
    VlWide<3>/*95:0*/ __Vtemp_19;
    VlWide<3>/*95:0*/ __Vtemp_20;
    VlWide<3>/*95:0*/ __Vtemp_21;
    VlWide<4>/*127:0*/ __Vtemp_25;
    VlWide<4>/*127:0*/ __Vtemp_26;
    VlWide<3>/*95:0*/ __Vtemp_28;
    VlWide<3>/*95:0*/ __Vtemp_29;
    VlWide<4>/*127:0*/ __Vtemp_36;
    VlWide<4>/*127:0*/ __Vtemp_38;
    VlWide<4>/*127:0*/ __Vtemp_39;
    // Body
    __Vdly__sh4_top__DOT__dc__DOT__wf_r = vlSelf->sh4_top__DOT__dc__DOT__wf_r;
    __Vdly__sh4_top__DOT__core__DOT__pz_pend = vlSelf->sh4_top__DOT__core__DOT__pz_pend;
    __Vdly__sh4_top__DOT__core__DOT__fa = vlSelf->sh4_top__DOT__core__DOT__fa;
    __Vdly__sh4_top__DOT__core__DOT__fpc = vlSelf->sh4_top__DOT__core__DOT__fpc;
    __Vdly__sh4_top__DOT__core__DOT__f_stale = vlSelf->sh4_top__DOT__core__DOT__f_stale;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v0 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v1 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v2 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v3 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v4 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v5 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v6 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v7 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v8 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v9 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v10 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v11 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v12 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v13 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v14 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v15 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v0 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v1 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v2 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v3 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v4 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v5 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v6 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v7 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v8 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v9 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v10 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v11 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v12 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v13 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v14 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v15 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v16 = 0U;
    __Vdly__sh4_top__DOT__core__DOT__x_cnt = vlSelf->sh4_top__DOT__core__DOT__x_cnt;
    __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0__v0 = 0U;
    __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1__v0 = 0U;
    __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0__v0 = 0U;
    __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0__v0 = 0U;
    __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0__v0 = 0U;
    __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1__v0 = 0U;
    __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1__v0 = 0U;
    __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1__v0 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v0 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v1 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v2 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v3 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v4 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v5 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v6 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v7 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v8 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v9 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v10 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v11 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v12 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v13 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v14 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v15 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v16 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v17 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v18 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v19 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v20 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v21 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v22 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v23 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v24 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v25 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v26 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v27 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v28 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v29 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v30 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v31 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v0 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v1 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v2 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v3 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v4 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v5 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v6 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v7 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v8 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v9 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v10 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v11 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v12 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v13 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v14 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v15 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v16 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v17 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v18 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v19 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v20 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v21 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v22 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v23 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v24 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v25 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v26 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v27 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v28 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v29 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v30 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v31 = 0U;
    vlSelf->__Vdly__sh4_top__DOT__core__DOT__rp_wait 
        = vlSelf->sh4_top__DOT__core__DOT__rp_wait;
    vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[0U] 
        = vlSelf->sh4_top__DOT__core__DOT__e[0U];
    vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[1U] 
        = vlSelf->sh4_top__DOT__core__DOT__e[1U];
    vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[2U] 
        = vlSelf->sh4_top__DOT__core__DOT__e[2U];
    vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[3U] 
        = vlSelf->sh4_top__DOT__core__DOT__e[3U];
    vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[4U] 
        = vlSelf->sh4_top__DOT__core__DOT__e[4U];
    vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[5U] 
        = vlSelf->sh4_top__DOT__core__DOT__e[5U];
    vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[6U] 
        = vlSelf->sh4_top__DOT__core__DOT__e[6U];
    vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[7U] 
        = vlSelf->sh4_top__DOT__core__DOT__e[7U];
    vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[8U] 
        = vlSelf->sh4_top__DOT__core__DOT__e[8U];
    vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[9U] 
        = vlSelf->sh4_top__DOT__core__DOT__e[9U];
    vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[0xaU] 
        = vlSelf->sh4_top__DOT__core__DOT__e[0xaU];
    __Vdly__sh4_top__DOT__dc__DOT__wf_w = vlSelf->sh4_top__DOT__dc__DOT__wf_w;
    __Vdlyvset__sh4_top__DOT__dc__DOT__wf__v0 = 0U;
    __Vdlyvset__sh4_top__DOT__dc__DOT__sq__v0 = 0U;
    __Vdly__sh4_top__DOT__ic__DOT__ici_pend = vlSelf->sh4_top__DOT__ic__DOT__ici_pend;
    __Vdly__sh4_top__DOT__ic__DOT__beat = vlSelf->sh4_top__DOT__ic__DOT__beat;
    __Vdly__sh4_top__DOT__ic__DOT__inv_cnt = vlSelf->sh4_top__DOT__ic__DOT__inv_cnt;
    __Vdly__sh4_top__DOT__ic__DOT__a_fill = vlSelf->sh4_top__DOT__ic__DOT__a_fill;
    __Vdly__sh4_top__DOT__ic__DOT__a_v = vlSelf->sh4_top__DOT__ic__DOT__a_v;
    __Vdly__sh4_top__DOT__ic__DOT__st = vlSelf->sh4_top__DOT__ic__DOT__st;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v0 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v1 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v2 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v3 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v4 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v5 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v6 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v7 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v8 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v9 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v10 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v11 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v12 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v13 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v14 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v15 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v16 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v17 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v18 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v19 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v20 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v21 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v22 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v23 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v24 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v25 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v26 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v27 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v28 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v29 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v30 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v31 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v32 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v33 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v34 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v35 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v36 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v37 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v38 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v39 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v40 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v41 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v42 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v43 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v44 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v45 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v46 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v47 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v48 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v49 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v50 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v51 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v52 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v53 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v54 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v55 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v56 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v57 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v58 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v59 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v60 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v61 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v62 = 0U;
    __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v63 = 0U;
    __Vdly__sh4_top__DOT__core__DOT__qt = vlSelf->sh4_top__DOT__core__DOT__qt;
    __Vdly__sh4_top__DOT__core__DOT__qh = vlSelf->sh4_top__DOT__core__DOT__qh;
    __Vdlyvset__sh4_top__DOT__core__DOT__q_h__v0 = 0U;
    __Vdlyvset__sh4_top__DOT__core__DOT__q_h__v1 = 0U;
    __Vdlyvset__sh4_top__DOT__core__DOT__q_h__v2 = 0U;
    __Vdlyvset__sh4_top__DOT__core__DOT__q_h__v3 = 0U;
    __Vdlyvset__sh4_top__DOT__core__DOT__q_h__v4 = 0U;
    __Vdly__sh4_top__DOT__dc__DOT__ub_w = vlSelf->sh4_top__DOT__dc__DOT__ub_w;
    __Vdly__sh4_top__DOT__dc__DOT__beat = vlSelf->sh4_top__DOT__dc__DOT__beat;
    __Vdly__sh4_top__DOT__dc__DOT__inv_cnt = vlSelf->sh4_top__DOT__dc__DOT__inv_cnt;
    __Vdlyvset__sh4_top__DOT__dc__DOT__ub_d__v0 = 0U;
    __Vdly__sh4_top__DOT__dc__DOT__kind_fill = vlSelf->sh4_top__DOT__dc__DOT__kind_fill;
    vlSelf->__Vdly__sh4_top__DOT__dc__DOT__st = vlSelf->sh4_top__DOT__dc__DOT__st;
    __Vdly__sh4_top__DOT__dc__DOT__wf_n = vlSelf->sh4_top__DOT__dc__DOT__wf_n;
    __Vdlyvset__sh4_top__DOT__dc__DOT__ub_a__v0 = 0U;
    __Vdly__sh4_top__DOT__dc__DOT__sq_st = vlSelf->sh4_top__DOT__dc__DOT__sq_st;
    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__got 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__got;
    vlSelf->__Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_v 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_v;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ft__v0 = 0U;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v0 = 0U;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v1 = 0U;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v4 = 0U;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v5 = 0U;
    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ph 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ph;
    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpul 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpul;
    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__row 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__row;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs__v0 = 0U;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs__v1 = 0U;
    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__flagr 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__flagr;
    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__sz 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__sz;
    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1__v0 = 0U;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0__v0 = 0U;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1__v0 = 0U;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0__v0 = 0U;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1__v0 = 0U;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0__v0 = 0U;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1__v0 = 0U;
    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0__v0 = 0U;
    __Vdly__sh4_top__DOT__core__DOT__x_teav = vlSelf->sh4_top__DOT__core__DOT__x_teav;
    __Vdly__sh4_top__DOT__core__DOT__x_has_tea = vlSelf->sh4_top__DOT__core__DOT__x_has_tea;
    __Vdly__sh4_top__DOT__core__DOT__x_spcv = vlSelf->sh4_top__DOT__core__DOT__x_spcv;
    __Vdly__sh4_top__DOT__core__DOT__x_tra = vlSelf->sh4_top__DOT__core__DOT__x_tra;
    __Vdly__sh4_top__DOT__core__DOT__x_is_trapa = vlSelf->sh4_top__DOT__core__DOT__x_is_trapa;
    __Vdly__sh4_top__DOT__core__DOT__x_code = vlSelf->sh4_top__DOT__core__DOT__x_code;
    __Vdly__sh4_top__DOT__core__DOT__sr_bl = vlSelf->sh4_top__DOT__core__DOT__sr_bl;
    __Vdly__sh4_top__DOT__core__DOT__sleep_q = vlSelf->sh4_top__DOT__core__DOT__sleep_q;
    __Vdly__sh4_top__DOT__core__DOT__x_kind = vlSelf->sh4_top__DOT__core__DOT__x_kind;
    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__cnt 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__cnt;
    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__st 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__st;
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps4__v0 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps3
        [0U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps4__v1 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps3
        [1U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps4__v2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps3
        [2U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps4__v3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps3
        [3U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps3__v0 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps2
        [0U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps3__v1 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps2
        [1U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps3__v2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps2
        [2U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps3__v3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps2
        [3U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep2__v0 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep1
        [0U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep2__v1 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep1
        [1U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep2__v2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep1
        [2U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep2__v3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep1
        [3U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn3__v0 
        = ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2
                          [0U] >> 0x2fU))) ? vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2
           [0U] : (0xfffffffffffeULL & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2
                                        [0U] << 1U)));
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn3__v1 
        = ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2
                          [1U] >> 0x2fU))) ? vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2
           [1U] : (0xfffffffffffeULL & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2
                                        [1U] << 1U)));
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn3__v2 
        = ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2
                          [2U] >> 0x2fU))) ? vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2
           [2U] : (0xfffffffffffeULL & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2
                                        [2U] << 1U)));
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn3__v3 
        = ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2
                          [3U] >> 0x2fU))) ? vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2
           [3U] : (0xfffffffffffeULL & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2
                                        [3U] << 1U)));
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2__v0 
        = (0xffffffffffffULL & ((QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mx1
                                                [0U])) 
                                * (QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__my1
                                                  [0U]))));
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2__v1 
        = (0xffffffffffffULL & ((QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mx1
                                                [1U])) 
                                * (QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__my1
                                                  [1U]))));
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2__v2 
        = (0xffffffffffffULL & ((QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mx1
                                                [2U])) 
                                * (QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__my1
                                                  [2U]))));
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2__v3 
        = (0xffffffffffffULL & ((QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mx1
                                                [3U])) 
                                * (QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__my1
                                                  [3U]))));
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__my1__v0 
        = (0x800000U | (0x7fffffU & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__y
                        [0U]));
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__my1__v1 
        = (0x800000U | (0x7fffffU & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__y
                        [1U]));
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__my1__v2 
        = (0x800000U | (0x7fffffU & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__y
                        [2U]));
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__my1__v3 
        = (0x800000U | (0x7fffffU & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__y
                        [3U]));
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mx1__v0 
        = (0x800000U | (0x7fffffU & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x
                        [0U]));
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mx1__v1 
        = (0x800000U | (0x7fffffU & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x
                        [1U]));
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mx1__v2 
        = (0x800000U | (0x7fffffU & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x
                        [2U]));
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mx1__v3 
        = (0x800000U | (0x7fffffU & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x
                        [3U]));
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps5__v0 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps4
        [0U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps5__v1 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps4
        [1U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps5__v2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps4
        [2U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps5__v3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps4
        [3U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps2__v0 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps1
        [0U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps2__v1 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps1
        [1U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps2__v2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps1
        [2U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps2__v3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps1
        [3U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5__v0 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al_c
        [0U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5__v1 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al_c
        [1U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5__v2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al_c
        [2U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5__v3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al_c
        [3U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz2__v0 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz1
        [0U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz2__v1 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz1
        [1U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz2__v2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz1
        [2U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz2__v3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz1
        [3U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep1__v0 
        = (0x3ffU & (((0xffU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x
                                [0U] >> 0x17U)) + (0xffU 
                                                   & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__y
                                                      [0U] 
                                                      >> 0x17U))) 
                     - (IData)(0x7fU)));
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep1__v1 
        = (0x3ffU & (((0xffU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x
                                [1U] >> 0x17U)) + (0xffU 
                                                   & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__y
                                                      [1U] 
                                                      >> 0x17U))) 
                     - (IData)(0x7fU)));
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep1__v2 
        = (0x3ffU & (((0xffU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x
                                [2U] >> 0x17U)) + (0xffU 
                                                   & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__y
                                                      [2U] 
                                                      >> 0x17U))) 
                     - (IData)(0x7fU)));
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep1__v3 
        = (0x3ffU & (((0xffU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x
                                [3U] >> 0x17U)) + (0xffU 
                                                   & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__y
                                                      [3U] 
                                                      >> 0x17U))) 
                     - (IData)(0x7fU)));
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4__v0 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn3
        [0U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4__v1 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn3
        [1U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4__v2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn3
        [2U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4__v3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn3
        [3U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3__v0 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz2
        [0U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3__v1 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz2
        [1U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3__v2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz2
        [2U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3__v3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz2
        [3U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4__v0 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3
        [0U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4__v1 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3
        [1U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4__v2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3
        [2U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4__v3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3
        [3U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4__v0 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3
        [0U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4__v1 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3
        [1U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4__v2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3
        [2U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4__v3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3
        [3U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3__v0 
        = (0x3ffU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep2
                     [0U] + (1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2
                                           [0U] >> 0x2fU)))));
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3__v1 
        = (0x3ffU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep2
                     [1U] + (1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2
                                           [1U] >> 0x2fU)))));
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3__v2 
        = (0x3ffU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep2
                     [2U] + (1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2
                                           [2U] >> 0x2fU)))));
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3__v3 
        = (0x3ffU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep2
                     [3U] + (1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2
                                           [3U] >> 0x2fU)))));
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q__v0 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr
        [0U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q__v1 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr
        [1U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q__v2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr
        [2U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q__v3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr
        [3U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1__v0 
        = ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x
            [0U] ^ vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__y
            [0U]) >> 0x1fU);
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1__v1 
        = ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x
            [1U] ^ vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__y
            [1U]) >> 0x1fU);
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1__v2 
        = ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x
            [2U] ^ vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__y
            [2U]) >> 0x1fU);
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1__v3 
        = ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x
            [3U] ^ vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__y
            [3U]) >> 0x1fU);
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1__v0 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx
        [0U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1__v1 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx
        [1U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1__v2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx
        [2U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1__v3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx
        [3U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1__v0 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky
        [0U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1__v1 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky
        [1U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1__v2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky
        [2U];
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1__v3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky
        [3U];
    if (vlSelf->sh4_top__DOT__dc__DOT__tag_we) {
        __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v0 
            = (1U & (IData)(vlSelf->sh4_top__DOT__dc__DOT__tag_wd));
        __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v0 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v0 = 0U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v0 
            = vlSelf->sh4_top__DOT__dc__DOT__tag_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v1 
            = (1U & ((IData)(vlSelf->sh4_top__DOT__dc__DOT__tag_wd) 
                     >> 1U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v1 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v1 = 1U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v1 
            = vlSelf->sh4_top__DOT__dc__DOT__tag_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v2 
            = (1U & ((IData)(vlSelf->sh4_top__DOT__dc__DOT__tag_wd) 
                     >> 2U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v2 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v2 = 2U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v2 
            = vlSelf->sh4_top__DOT__dc__DOT__tag_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v3 
            = (1U & ((IData)(vlSelf->sh4_top__DOT__dc__DOT__tag_wd) 
                     >> 3U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v3 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v3 = 3U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v3 
            = vlSelf->sh4_top__DOT__dc__DOT__tag_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v4 
            = (1U & ((IData)(vlSelf->sh4_top__DOT__dc__DOT__tag_wd) 
                     >> 4U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v4 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v4 = 4U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v4 
            = vlSelf->sh4_top__DOT__dc__DOT__tag_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v5 
            = (1U & ((IData)(vlSelf->sh4_top__DOT__dc__DOT__tag_wd) 
                     >> 5U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v5 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v5 = 5U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v5 
            = vlSelf->sh4_top__DOT__dc__DOT__tag_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v6 
            = (1U & ((IData)(vlSelf->sh4_top__DOT__dc__DOT__tag_wd) 
                     >> 6U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v6 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v6 = 6U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v6 
            = vlSelf->sh4_top__DOT__dc__DOT__tag_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v7 
            = (1U & ((IData)(vlSelf->sh4_top__DOT__dc__DOT__tag_wd) 
                     >> 7U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v7 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v7 = 7U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v7 
            = vlSelf->sh4_top__DOT__dc__DOT__tag_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v8 
            = (1U & ((IData)(vlSelf->sh4_top__DOT__dc__DOT__tag_wd) 
                     >> 8U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v8 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v8 = 8U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v8 
            = vlSelf->sh4_top__DOT__dc__DOT__tag_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v9 
            = (1U & ((IData)(vlSelf->sh4_top__DOT__dc__DOT__tag_wd) 
                     >> 9U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v9 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v9 = 9U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v9 
            = vlSelf->sh4_top__DOT__dc__DOT__tag_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v10 
            = (1U & ((IData)(vlSelf->sh4_top__DOT__dc__DOT__tag_wd) 
                     >> 0xaU));
        __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v10 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v10 = 0xaU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v10 
            = vlSelf->sh4_top__DOT__dc__DOT__tag_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v11 
            = (1U & ((IData)(vlSelf->sh4_top__DOT__dc__DOT__tag_wd) 
                     >> 0xbU));
        __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v11 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v11 = 0xbU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v11 
            = vlSelf->sh4_top__DOT__dc__DOT__tag_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v12 
            = (1U & ((IData)(vlSelf->sh4_top__DOT__dc__DOT__tag_wd) 
                     >> 0xcU));
        __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v12 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v12 = 0xcU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v12 
            = vlSelf->sh4_top__DOT__dc__DOT__tag_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v13 
            = (1U & ((IData)(vlSelf->sh4_top__DOT__dc__DOT__tag_wd) 
                     >> 0xdU));
        __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v13 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v13 = 0xdU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v13 
            = vlSelf->sh4_top__DOT__dc__DOT__tag_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v14 
            = (1U & ((IData)(vlSelf->sh4_top__DOT__dc__DOT__tag_wd) 
                     >> 0xeU));
        __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v14 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v14 = 0xeU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v14 
            = vlSelf->sh4_top__DOT__dc__DOT__tag_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v15 
            = (1U & ((IData)(vlSelf->sh4_top__DOT__dc__DOT__tag_wd) 
                     >> 0xfU));
        __Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v15 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v15 = 0xfU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v15 
            = vlSelf->sh4_top__DOT__dc__DOT__tag_wa;
    }
    if (vlSelf->sh4_top__DOT__ic__DOT__tag_we) {
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0 
            = (1U & vlSelf->sh4_top__DOT__ic__DOT__tag_wd);
        __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v0 
            = vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0;
        __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v0 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v0 = 0U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v0 
            = vlSelf->sh4_top__DOT__ic__DOT__tag_wa;
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0 
            = (1U & (vlSelf->sh4_top__DOT__ic__DOT__tag_wd 
                     >> 1U));
        __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v1 
            = vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0;
        __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v1 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v1 = 1U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v1 
            = vlSelf->sh4_top__DOT__ic__DOT__tag_wa;
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0 
            = (1U & (vlSelf->sh4_top__DOT__ic__DOT__tag_wd 
                     >> 2U));
        __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v2 
            = vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0;
        __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v2 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v2 = 2U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v2 
            = vlSelf->sh4_top__DOT__ic__DOT__tag_wa;
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0 
            = (1U & (vlSelf->sh4_top__DOT__ic__DOT__tag_wd 
                     >> 3U));
        __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v3 
            = vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0;
        __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v3 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v3 = 3U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v3 
            = vlSelf->sh4_top__DOT__ic__DOT__tag_wa;
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0 
            = (1U & (vlSelf->sh4_top__DOT__ic__DOT__tag_wd 
                     >> 4U));
        __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v4 
            = vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0;
        __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v4 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v4 = 4U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v4 
            = vlSelf->sh4_top__DOT__ic__DOT__tag_wa;
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0 
            = (1U & (vlSelf->sh4_top__DOT__ic__DOT__tag_wd 
                     >> 5U));
        __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v5 
            = vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0;
        __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v5 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v5 = 5U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v5 
            = vlSelf->sh4_top__DOT__ic__DOT__tag_wa;
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0 
            = (1U & (vlSelf->sh4_top__DOT__ic__DOT__tag_wd 
                     >> 6U));
        __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v6 
            = vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0;
        __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v6 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v6 = 6U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v6 
            = vlSelf->sh4_top__DOT__ic__DOT__tag_wa;
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0 
            = (1U & (vlSelf->sh4_top__DOT__ic__DOT__tag_wd 
                     >> 7U));
        __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v7 
            = vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0;
        __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v7 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v7 = 7U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v7 
            = vlSelf->sh4_top__DOT__ic__DOT__tag_wa;
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0 
            = (1U & (vlSelf->sh4_top__DOT__ic__DOT__tag_wd 
                     >> 8U));
        __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v8 
            = vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0;
        __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v8 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v8 = 8U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v8 
            = vlSelf->sh4_top__DOT__ic__DOT__tag_wa;
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0 
            = (1U & (vlSelf->sh4_top__DOT__ic__DOT__tag_wd 
                     >> 9U));
        __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v9 
            = vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0;
        __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v9 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v9 = 9U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v9 
            = vlSelf->sh4_top__DOT__ic__DOT__tag_wa;
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0 
            = (1U & (vlSelf->sh4_top__DOT__ic__DOT__tag_wd 
                     >> 0xaU));
        __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v10 
            = vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0;
        __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v10 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v10 = 0xaU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v10 
            = vlSelf->sh4_top__DOT__ic__DOT__tag_wa;
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0 
            = (1U & (vlSelf->sh4_top__DOT__ic__DOT__tag_wd 
                     >> 0xbU));
        __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v11 
            = vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0;
        __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v11 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v11 = 0xbU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v11 
            = vlSelf->sh4_top__DOT__ic__DOT__tag_wa;
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0 
            = (1U & (vlSelf->sh4_top__DOT__ic__DOT__tag_wd 
                     >> 0xcU));
        __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v12 
            = vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0;
        __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v12 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v12 = 0xcU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v12 
            = vlSelf->sh4_top__DOT__ic__DOT__tag_wa;
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0 
            = (1U & (vlSelf->sh4_top__DOT__ic__DOT__tag_wd 
                     >> 0xdU));
        __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v13 
            = vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0;
        __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v13 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v13 = 0xdU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v13 
            = vlSelf->sh4_top__DOT__ic__DOT__tag_wa;
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0 
            = (1U & (vlSelf->sh4_top__DOT__ic__DOT__tag_wd 
                     >> 0xeU));
        __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v14 
            = vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0;
        __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v14 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v14 = 0xeU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v14 
            = vlSelf->sh4_top__DOT__ic__DOT__tag_wa;
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0 
            = (1U & (vlSelf->sh4_top__DOT__ic__DOT__tag_wd 
                     >> 0xfU));
        __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v15 
            = vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0;
        __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v15 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v15 = 0xfU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v15 
            = vlSelf->sh4_top__DOT__ic__DOT__tag_wa;
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0 
            = (1U & (vlSelf->sh4_top__DOT__ic__DOT__tag_wd 
                     >> 0x10U));
        __Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v16 
            = vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0;
        __Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v16 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v16 = 0x10U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v16 
            = vlSelf->sh4_top__DOT__ic__DOT__tag_wa;
    }
    if (((IData)(vlSelf->sh4_top__DOT__dc__DOT__dw_en_od) 
         & (IData)(vlSelf->sh4_top__DOT__dc__DOT__dw_be_od))) {
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v0 
            = (1U & vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od);
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v0 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v0 = 0U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v0 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v1 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 1U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v1 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v1 = 1U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v1 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v2 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 2U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v2 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v2 = 2U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v2 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v3 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 3U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v3 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v3 = 3U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v3 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v4 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 4U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v4 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v4 = 4U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v4 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v5 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 5U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v5 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v5 = 5U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v5 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v6 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 6U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v6 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v6 = 6U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v6 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v7 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 7U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v7 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v7 = 7U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v7 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
    }
    if (((IData)(vlSelf->sh4_top__DOT__dc__DOT__dw_en_od) 
         & ((IData)(vlSelf->sh4_top__DOT__dc__DOT__dw_be_od) 
            >> 1U))) {
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v8 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 8U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v8 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v8 = 8U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v8 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v9 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 9U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v9 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v9 = 9U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v9 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v10 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 0xaU));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v10 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v10 = 0xaU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v10 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v11 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 0xbU));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v11 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v11 = 0xbU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v11 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v12 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 0xcU));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v12 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v12 = 0xcU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v12 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v13 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 0xdU));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v13 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v13 = 0xdU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v13 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v14 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 0xeU));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v14 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v14 = 0xeU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v14 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v15 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 0xfU));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v15 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v15 = 0xfU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v15 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
    }
    if (((IData)(vlSelf->sh4_top__DOT__dc__DOT__dw_en_od) 
         & ((IData)(vlSelf->sh4_top__DOT__dc__DOT__dw_be_od) 
            >> 2U))) {
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v16 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 0x10U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v16 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v16 = 0x10U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v16 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v17 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 0x11U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v17 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v17 = 0x11U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v17 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v18 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 0x12U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v18 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v18 = 0x12U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v18 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v19 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 0x13U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v19 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v19 = 0x13U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v19 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v20 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 0x14U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v20 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v20 = 0x14U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v20 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v21 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 0x15U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v21 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v21 = 0x15U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v21 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v22 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 0x16U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v22 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v22 = 0x16U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v22 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v23 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 0x17U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v23 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v23 = 0x17U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v23 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
    }
    if (((IData)(vlSelf->sh4_top__DOT__dc__DOT__dw_en_od) 
         & ((IData)(vlSelf->sh4_top__DOT__dc__DOT__dw_be_od) 
            >> 3U))) {
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v24 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 0x18U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v24 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v24 = 0x18U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v24 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v25 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 0x19U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v25 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v25 = 0x19U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v25 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v26 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 0x1aU));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v26 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v26 = 0x1aU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v26 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v27 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 0x1bU));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v27 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v27 = 0x1bU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v27 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v28 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 0x1cU));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v28 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v28 = 0x1cU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v28 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v29 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 0x1dU));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v29 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v29 = 0x1dU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v29 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v30 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
                     >> 0x1eU));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v30 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v30 = 0x1eU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v30 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v31 
            = (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od 
               >> 0x1fU);
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v31 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v31 = 0x1fU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v31 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
    }
    if (((IData)(vlSelf->sh4_top__DOT__dc__DOT__dw_en_ev) 
         & (IData)(vlSelf->sh4_top__DOT__dc__DOT__dw_be_ev))) {
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v0 
            = (1U & vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev);
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v0 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v0 = 0U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v0 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v1 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 1U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v1 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v1 = 1U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v1 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v2 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 2U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v2 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v2 = 2U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v2 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v3 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 3U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v3 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v3 = 3U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v3 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v4 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 4U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v4 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v4 = 4U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v4 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v5 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 5U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v5 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v5 = 5U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v5 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v6 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 6U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v6 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v6 = 6U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v6 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v7 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 7U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v7 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v7 = 7U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v7 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
    }
    if (((IData)(vlSelf->sh4_top__DOT__dc__DOT__dw_en_ev) 
         & ((IData)(vlSelf->sh4_top__DOT__dc__DOT__dw_be_ev) 
            >> 1U))) {
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v8 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 8U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v8 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v8 = 8U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v8 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v9 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 9U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v9 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v9 = 9U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v9 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v10 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 0xaU));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v10 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v10 = 0xaU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v10 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v11 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 0xbU));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v11 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v11 = 0xbU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v11 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v12 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 0xcU));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v12 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v12 = 0xcU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v12 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v13 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 0xdU));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v13 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v13 = 0xdU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v13 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v14 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 0xeU));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v14 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v14 = 0xeU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v14 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v15 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 0xfU));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v15 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v15 = 0xfU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v15 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
    }
    if (((IData)(vlSelf->sh4_top__DOT__dc__DOT__dw_en_ev) 
         & ((IData)(vlSelf->sh4_top__DOT__dc__DOT__dw_be_ev) 
            >> 2U))) {
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v16 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 0x10U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v16 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v16 = 0x10U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v16 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v17 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 0x11U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v17 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v17 = 0x11U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v17 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v18 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 0x12U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v18 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v18 = 0x12U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v18 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v19 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 0x13U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v19 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v19 = 0x13U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v19 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v20 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 0x14U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v20 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v20 = 0x14U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v20 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v21 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 0x15U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v21 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v21 = 0x15U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v21 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v22 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 0x16U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v22 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v22 = 0x16U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v22 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v23 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 0x17U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v23 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v23 = 0x17U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v23 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
    }
    if (((IData)(vlSelf->sh4_top__DOT__dc__DOT__dw_en_ev) 
         & ((IData)(vlSelf->sh4_top__DOT__dc__DOT__dw_be_ev) 
            >> 3U))) {
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v24 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 0x18U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v24 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v24 = 0x18U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v24 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v25 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 0x19U));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v25 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v25 = 0x19U;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v25 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v26 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 0x1aU));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v26 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v26 = 0x1aU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v26 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v27 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 0x1bU));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v27 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v27 = 0x1bU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v27 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v28 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 0x1cU));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v28 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v28 = 0x1cU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v28 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v29 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 0x1dU));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v29 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v29 = 0x1dU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v29 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v30 
            = (1U & (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
                     >> 0x1eU));
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v30 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v30 = 0x1eU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v30 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
        __Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v31 
            = (vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev 
               >> 0x1fU);
        __Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v31 = 1U;
        __Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v31 = 0x1fU;
        __Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v31 
            = vlSelf->sh4_top__DOT__dc__DOT__dw_wa;
    }
    if (vlSelf->sh4_top__DOT__ic__DOT__d_we) {
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v0 
            = (1U & (IData)(vlSelf->rd_data));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v0 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v0 = 0U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v0 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v1 
            = (1U & (IData)((vlSelf->rd_data >> 1U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v1 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v1 = 1U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v1 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v2 
            = (1U & (IData)((vlSelf->rd_data >> 2U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v2 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v2 = 2U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v2 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v3 
            = (1U & (IData)((vlSelf->rd_data >> 3U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v3 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v3 = 3U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v3 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v4 
            = (1U & (IData)((vlSelf->rd_data >> 4U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v4 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v4 = 4U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v4 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v5 
            = (1U & (IData)((vlSelf->rd_data >> 5U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v5 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v5 = 5U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v5 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v6 
            = (1U & (IData)((vlSelf->rd_data >> 6U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v6 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v6 = 6U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v6 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v7 
            = (1U & (IData)((vlSelf->rd_data >> 7U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v7 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v7 = 7U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v7 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v8 
            = (1U & (IData)((vlSelf->rd_data >> 8U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v8 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v8 = 8U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v8 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v9 
            = (1U & (IData)((vlSelf->rd_data >> 9U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v9 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v9 = 9U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v9 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v10 
            = (1U & (IData)((vlSelf->rd_data >> 0xaU)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v10 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v10 = 0xaU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v10 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v11 
            = (1U & (IData)((vlSelf->rd_data >> 0xbU)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v11 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v11 = 0xbU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v11 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v12 
            = (1U & (IData)((vlSelf->rd_data >> 0xcU)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v12 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v12 = 0xcU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v12 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v13 
            = (1U & (IData)((vlSelf->rd_data >> 0xdU)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v13 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v13 = 0xdU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v13 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v14 
            = (1U & (IData)((vlSelf->rd_data >> 0xeU)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v14 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v14 = 0xeU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v14 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v15 
            = (1U & (IData)((vlSelf->rd_data >> 0xfU)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v15 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v15 = 0xfU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v15 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v16 
            = (1U & (IData)((vlSelf->rd_data >> 0x10U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v16 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v16 = 0x10U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v16 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v17 
            = (1U & (IData)((vlSelf->rd_data >> 0x11U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v17 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v17 = 0x11U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v17 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v18 
            = (1U & (IData)((vlSelf->rd_data >> 0x12U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v18 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v18 = 0x12U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v18 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v19 
            = (1U & (IData)((vlSelf->rd_data >> 0x13U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v19 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v19 = 0x13U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v19 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v20 
            = (1U & (IData)((vlSelf->rd_data >> 0x14U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v20 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v20 = 0x14U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v20 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v21 
            = (1U & (IData)((vlSelf->rd_data >> 0x15U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v21 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v21 = 0x15U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v21 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v22 
            = (1U & (IData)((vlSelf->rd_data >> 0x16U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v22 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v22 = 0x16U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v22 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v23 
            = (1U & (IData)((vlSelf->rd_data >> 0x17U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v23 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v23 = 0x17U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v23 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v24 
            = (1U & (IData)((vlSelf->rd_data >> 0x18U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v24 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v24 = 0x18U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v24 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v25 
            = (1U & (IData)((vlSelf->rd_data >> 0x19U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v25 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v25 = 0x19U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v25 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v26 
            = (1U & (IData)((vlSelf->rd_data >> 0x1aU)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v26 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v26 = 0x1aU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v26 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v27 
            = (1U & (IData)((vlSelf->rd_data >> 0x1bU)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v27 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v27 = 0x1bU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v27 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v28 
            = (1U & (IData)((vlSelf->rd_data >> 0x1cU)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v28 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v28 = 0x1cU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v28 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v29 
            = (1U & (IData)((vlSelf->rd_data >> 0x1dU)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v29 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v29 = 0x1dU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v29 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v30 
            = (1U & (IData)((vlSelf->rd_data >> 0x1eU)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v30 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v30 = 0x1eU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v30 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v31 
            = (1U & (IData)((vlSelf->rd_data >> 0x1fU)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v31 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v31 = 0x1fU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v31 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v32 
            = (1U & (IData)((vlSelf->rd_data >> 0x20U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v32 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v32 = 0x20U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v32 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v33 
            = (1U & (IData)((vlSelf->rd_data >> 0x21U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v33 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v33 = 0x21U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v33 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v34 
            = (1U & (IData)((vlSelf->rd_data >> 0x22U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v34 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v34 = 0x22U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v34 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v35 
            = (1U & (IData)((vlSelf->rd_data >> 0x23U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v35 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v35 = 0x23U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v35 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v36 
            = (1U & (IData)((vlSelf->rd_data >> 0x24U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v36 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v36 = 0x24U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v36 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v37 
            = (1U & (IData)((vlSelf->rd_data >> 0x25U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v37 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v37 = 0x25U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v37 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v38 
            = (1U & (IData)((vlSelf->rd_data >> 0x26U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v38 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v38 = 0x26U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v38 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v39 
            = (1U & (IData)((vlSelf->rd_data >> 0x27U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v39 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v39 = 0x27U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v39 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v40 
            = (1U & (IData)((vlSelf->rd_data >> 0x28U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v40 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v40 = 0x28U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v40 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v41 
            = (1U & (IData)((vlSelf->rd_data >> 0x29U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v41 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v41 = 0x29U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v41 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v42 
            = (1U & (IData)((vlSelf->rd_data >> 0x2aU)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v42 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v42 = 0x2aU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v42 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v43 
            = (1U & (IData)((vlSelf->rd_data >> 0x2bU)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v43 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v43 = 0x2bU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v43 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v44 
            = (1U & (IData)((vlSelf->rd_data >> 0x2cU)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v44 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v44 = 0x2cU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v44 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v45 
            = (1U & (IData)((vlSelf->rd_data >> 0x2dU)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v45 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v45 = 0x2dU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v45 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v46 
            = (1U & (IData)((vlSelf->rd_data >> 0x2eU)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v46 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v46 = 0x2eU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v46 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v47 
            = (1U & (IData)((vlSelf->rd_data >> 0x2fU)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v47 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v47 = 0x2fU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v47 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v48 
            = (1U & (IData)((vlSelf->rd_data >> 0x30U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v48 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v48 = 0x30U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v48 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v49 
            = (1U & (IData)((vlSelf->rd_data >> 0x31U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v49 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v49 = 0x31U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v49 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v50 
            = (1U & (IData)((vlSelf->rd_data >> 0x32U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v50 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v50 = 0x32U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v50 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v51 
            = (1U & (IData)((vlSelf->rd_data >> 0x33U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v51 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v51 = 0x33U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v51 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v52 
            = (1U & (IData)((vlSelf->rd_data >> 0x34U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v52 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v52 = 0x34U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v52 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v53 
            = (1U & (IData)((vlSelf->rd_data >> 0x35U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v53 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v53 = 0x35U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v53 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v54 
            = (1U & (IData)((vlSelf->rd_data >> 0x36U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v54 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v54 = 0x36U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v54 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v55 
            = (1U & (IData)((vlSelf->rd_data >> 0x37U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v55 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v55 = 0x37U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v55 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v56 
            = (1U & (IData)((vlSelf->rd_data >> 0x38U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v56 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v56 = 0x38U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v56 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v57 
            = (1U & (IData)((vlSelf->rd_data >> 0x39U)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v57 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v57 = 0x39U;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v57 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v58 
            = (1U & (IData)((vlSelf->rd_data >> 0x3aU)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v58 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v58 = 0x3aU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v58 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v59 
            = (1U & (IData)((vlSelf->rd_data >> 0x3bU)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v59 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v59 = 0x3bU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v59 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v60 
            = (1U & (IData)((vlSelf->rd_data >> 0x3cU)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v60 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v60 = 0x3cU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v60 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v61 
            = (1U & (IData)((vlSelf->rd_data >> 0x3dU)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v61 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v61 = 0x3dU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v61 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v62 
            = (1U & (IData)((vlSelf->rd_data >> 0x3eU)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v62 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v62 = 0x3eU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v62 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
        __Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v63 
            = (1U & (IData)((vlSelf->rd_data >> 0x3fU)));
        __Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v63 = 1U;
        __Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v63 = 0x3fU;
        __Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v63 
            = vlSelf->sh4_top__DOT__ic__DOT__d_wa;
    }
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr__v0 
        = ((1U & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__lvt 
                  >> (0x1fU & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__rd_idx)))
            ? vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1
           [(0x1fU & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__rd_idx)]
            : vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0
           [(0x1fU & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__rd_idx)]);
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr__v1 
        = ((1U & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__lvt 
                  >> (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__rd_idx 
                               >> 5U)))) ? vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1
           [(0x1fU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__rd_idx 
                      >> 5U))] : vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0
           [(0x1fU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__rd_idx 
                      >> 5U))]);
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr__v2 
        = ((1U & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__lvt 
                  >> (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__rd_idx 
                               >> 0xaU)))) ? vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1
           [(0x1fU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__rd_idx 
                      >> 0xaU))] : vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0
           [(0x1fU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__rd_idx 
                      >> 0xaU))]);
    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr__v3 
        = ((1U & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__lvt 
                  >> (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__rd_idx 
                               >> 0xfU)))) ? vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1
           [(0x1fU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__rd_idx 
                      >> 0xfU))] : vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0
           [(0x1fU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__rd_idx 
                      >> 0xfU))]);
    if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0) {
        __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0__v0 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0;
        __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0__v0 = 1U;
        __Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0__v0 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0;
        __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0__v0 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0;
        __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0__v0 = 1U;
        __Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0__v0 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0;
        __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0__v0 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0;
        __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0__v0 = 1U;
        __Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0__v0 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0;
        __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0__v0 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0;
        __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0__v0 = 1U;
        __Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0__v0 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__lvt 
            = ((~ ((IData)(1U) << (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0))) 
               & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__lvt);
    }
    if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we1) {
        __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1__v0 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd1;
        __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1__v0 = 1U;
        __Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1__v0 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi1;
        __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1__v0 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd1;
        __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1__v0 = 1U;
        __Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1__v0 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi1;
        __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1__v0 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd1;
        __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1__v0 = 1U;
        __Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1__v0 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi1;
        __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1__v0 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd1;
        __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1__v0 = 1U;
        __Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1__v0 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi1;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__lvt 
            = (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__lvt 
               | (0xffffffffULL & ((IData)(1U) << (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi1))));
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d3b 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d3;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lz3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lz2;
    vlSelf->sh4_top__DOT__ic__DOT__tag_q = vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem
        [(0xffU & (vlSelf->sh4_top__DOT__ic__DOT__ra_addr 
                   >> 5U))];
    vlSelf->sh4_top__DOT__dc__DOT__lst_line = vlSelf->sh4_top__DOT__dc__DOT__ocbi_commit;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__s10 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__s9;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mag10 
        = (0x3fffffffffffffULL & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg9 
                                  << (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lz9)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ex10 
        = (0x3ffU & (((IData)(4U) + (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emax9)) 
                     - (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lz9)));
    vlSelf->sh4_top__DOT__ic__DOT__data_q = vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
        [(0x3ffU & (vlSelf->sh4_top__DOT__ic__DOT__ra_addr 
                    >> 3U))];
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sl6a 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sl5;
    vlSelf->sh4_top__DOT__dc__DOT__od_q = vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
        [(0x7ffU & (vlSelf->sh4_top__DOT__dr_addr >> 3U))];
    vlSelf->sh4_top__DOT__dc__DOT__ev_q = vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
        [(0x7ffU & (vlSelf->sh4_top__DOT__dr_addr >> 3U))];
    if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp6a) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_fl 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl6a;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_res 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres6a;
    } else {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_fl 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__fl6;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_res 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__res6;
    }
    vlSelf->sh4_top__DOT__dc__DOT__tag_q = vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem
        [(0x1ffU & (vlSelf->sh4_top__DOT__dr_addr >> 5U))];
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s3b 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cz3)
            ? 0ULL : ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sw3)
                       ? vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pn3
                       : vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cn3));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ex6a 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ex5;
    vlSelf->sh4_top__DOT__core__DOT__nmi_req_r = vlSelf->nmi_req;
    vlSelf->sh4_top__DOT__core__DOT__irq_lvl_r = vlSelf->irq_lvl;
    vlSelf->sh4_top__DOT__core__DOT__irq_req_r = vlSelf->irq_req;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__zero6a 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__zero5;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sticky6a 
        = (0U != ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dn5[0U] 
                   | vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dn5[1U]) 
                  | (0xfffU & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dn5[2U])));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__guard6a 
        = (1U & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dn5[2U] 
                 >> 0xcU));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__m24_6a 
        = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dn5[3U] 
                         << 0x13U) | (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dn5[2U] 
                                      >> 0xdU)));
    vlSelf->sh4_top__DOT__core__DOT__ack_d2 = vlSelf->sh4_top__DOT__core__DOT__ack_d1;
    vlSelf->sh4_top__DOT__dc__DOT__lst_a = (0x1fffffffU 
                                            & ((vlSelf->sh4_top__DOT__core__DOT__m[3U] 
                                                << 0xdU) 
                                               | (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                                  >> 0x13U)));
    vlSelf->sh4_top__DOT__dc__DOT__lst_v = (((IData)(vlSelf->sh4_top__DOT__dc__DOT__st_commit) 
                                             & (7U 
                                                != 
                                                (7U 
                                                 & (vlSelf->sh4_top__DOT__core__DOT__m[3U] 
                                                    >> 0x10U)))) 
                                            | ((IData)(vlSelf->sh4_top__DOT__dc__DOT__ocbi_commit) 
                                               & (IData)(vlSelf->sh4_top__DOT__dc__DOT__st_hit)));
    vlSelf->sh4_top__DOT__dc__DOT__sel_ub = (((~ vlSelf->sh4_top__DOT__dc__DOT__ccr) 
                                              | (5U 
                                                 == 
                                                 (vlSelf->sh4_top__DOT__dr_addr 
                                                  >> 0x1dU))) 
                                             & (7U 
                                                != 
                                                (vlSelf->sh4_top__DOT__dr_addr 
                                                 >> 0x1dU)));
    vlSelf->sh4_top__DOT__dc__DOT__sel_od = (((vlSelf->sh4_top__DOT__dc__DOT__ccr 
                                               & (5U 
                                                  != 
                                                  (vlSelf->sh4_top__DOT__dr_addr 
                                                   >> 0x1dU))) 
                                              & (7U 
                                                 != 
                                                 (vlSelf->sh4_top__DOT__dr_addr 
                                                  >> 0x1dU))) 
                                             & (vlSelf->sh4_top__DOT__dr_addr 
                                                >> 2U));
    vlSelf->sh4_top__DOT__dc__DOT__sel_ev = (((vlSelf->sh4_top__DOT__dc__DOT__ccr 
                                               & (5U 
                                                  != 
                                                  (vlSelf->sh4_top__DOT__dr_addr 
                                                   >> 0x1dU))) 
                                              & (7U 
                                                 != 
                                                 (vlSelf->sh4_top__DOT__dr_addr 
                                                  >> 0x1dU))) 
                                             & (~ (vlSelf->sh4_top__DOT__dr_addr 
                                                   >> 2U)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__rm3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__rm2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm6a 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm5;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm10 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm9;
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__sum_r 
        = ((((QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__mach)) 
             << 0x20U) | (QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__macl))) 
           + (((QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__prod_q[1U])) 
               << 0x20U) | (QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__prod_q[0U]))));
    __Vtemp_6[0U] = (IData)((((QData)((IData)((((- (IData)(
                                                           (1U 
                                                            & (vlSelf->sh4_top__DOT__core__DOT__mach 
                                                               >> 0xfU)))) 
                                                << 0x10U) 
                                               | (0xffffU 
                                                  & vlSelf->sh4_top__DOT__core__DOT__mach)))) 
                              << 0x20U) | (QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__macl))));
    __Vtemp_6[1U] = (IData)(((((QData)((IData)((((- (IData)(
                                                            (1U 
                                                             & (vlSelf->sh4_top__DOT__core__DOT__mach 
                                                                >> 0xfU)))) 
                                                 << 0x10U) 
                                                | (0xffffU 
                                                   & vlSelf->sh4_top__DOT__core__DOT__mach)))) 
                               << 0x20U) | (QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__macl))) 
                             >> 0x20U));
    __Vtemp_6[2U] = 0U;
    __Vtemp_7[0U] = (IData)((((QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__prod_q[1U])) 
                              << 0x20U) | (QData)((IData)(
                                                          vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__prod_q[0U]))));
    __Vtemp_7[1U] = (IData)(((((QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__prod_q[1U])) 
                               << 0x20U) | (QData)((IData)(
                                                           vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__prod_q[0U]))) 
                             >> 0x20U));
    __Vtemp_7[2U] = (vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__prod_q[1U] 
                     >> 0x1fU);
    VL_ADD_W(3, __Vtemp_8, __Vtemp_6, __Vtemp_7);
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__sum48_r[0U] 
        = __Vtemp_8[0U];
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__sum48_r[1U] 
        = __Vtemp_8[1U];
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__sum48_r[2U] 
        = (1U & __Vtemp_8[2U]);
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__w_ext_r 
        = (0x1ffffffffULL & ((((QData)((IData)((vlSelf->sh4_top__DOT__core__DOT__macl 
                                                >> 0x1fU))) 
                               << 0x20U) | (QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__macl))) 
                             + (((QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__prod_q[1U])) 
                                 << 0x20U) | (QData)((IData)(
                                                             vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__prod_q[0U])))));
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__p64_r 
        = (((QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__prod_q[1U])) 
            << 0x20U) | (QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__prod_q[0U])));
    vlSelf->sh4_top__DOT__core__DOT__pe_r = (1U & (
                                                   (((((((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)) 
                                                         & (~ 
                                                            (vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                                             >> 0x16U))) 
                                                        & (~ 
                                                           (vlSelf->sh4_top__DOT__core__DOT__m[5U] 
                                                            >> 0xbU))) 
                                                       & (~ (IData)(
                                                                    (vlSelf->sh4_top__DOT__core__DOT__w_p0 
                                                                     >> 0x26U)))) 
                                                      & (~ (IData)(
                                                                   (vlSelf->sh4_top__DOT__core__DOT__w_p1 
                                                                    >> 0x26U)))) 
                                                     & (~ (IData)(
                                                                  (vlSelf->sh4_top__DOT__core__DOT__m_p0 
                                                                   >> 0x26U)))) 
                                                    & (~ (IData)(
                                                                 (vlSelf->sh4_top__DOT__core__DOT__m_p1 
                                                                  >> 0x26U)))) 
                                                   & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__iss))));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mi2 
        = ((0x96U <= (0xffU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__a1 
                               >> 0x17U))) ? VL_SHIFTL_III(32,32,8, 
                                                           (0x800000U 
                                                            | (0x7fffffU 
                                                               & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__a1)), 
                                                           (0xffU 
                                                            & ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__a1 
                                                                >> 0x17U) 
                                                               - (IData)(0x96U))))
            : VL_SHIFTR_III(32,32,8, (0x800000U | (0x7fffffU 
                                                   & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__a1)), 
                            (0xffU & ((IData)(0x96U) 
                                      - (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__a1 
                                         >> 0x17U)))));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__cls2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__cls1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__a_zero3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__a_zero2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_res = 0U;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__fs3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__fs2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__sh3 
        = VL_SHIFTL_III(32,32,6, vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag2, (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lz2));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_fl = 0U;
    if ((0U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__op3))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_res 
            = (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__rp_f);
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_fl 
            = (0x3fU & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__rp_f 
                                >> 0x20U)));
    } else if ((1U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__op3))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_res 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__tr3;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_fl 
            = (0x3fU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__tfl3));
    } else {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_fl 
            = (0x3fU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__fl3));
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_ov 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__v3) 
           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_ov 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v6a) 
           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_t = 0U;
    if ((0U != (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__op3))) {
        if ((1U != (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__op3))) {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_t 
                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__t3;
        }
    }
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__s3 
        = vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__sq;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_ov = 0U;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps3[0U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps3__v0;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps3[1U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps3__v1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps3[2U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps3__v2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps3[3U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps3__v3;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__my1[0U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__my1__v0;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__my1[1U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__my1__v1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__my1[2U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__my1__v2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__my1[3U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__my1__v3;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mx1[0U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mx1__v0;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mx1[1U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mx1__v1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mx1[2U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mx1__v2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mx1[3U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mx1__v3;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps4[0U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps4__v0;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps4[1U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps4__v1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps4[2U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps4__v2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps4[3U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps4__v3;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps5[0U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps5__v0;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps5[1U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps5__v1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps5[2U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps5__v2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps5[3U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps5__v3;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps2[0U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps2__v0;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps2[1U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps2__v1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps2[2U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps2__v2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps2[3U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps2__v3;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5[0U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5__v0;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5[1U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5__v1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5[2U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5__v2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5[3U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5__v3;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep1[0U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep1__v0;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep1[1U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep1__v1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep1[2U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep1__v2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep1[3U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep1__v3;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn3[0U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn3__v0;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn3[1U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn3__v1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn3[2U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn3__v2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn3[3U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn3__v3;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4[0U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4__v0;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4[1U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4__v1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4[2U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4__v2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4[3U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4__v3;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz2[0U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz2__v0;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz2[1U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz2__v1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz2[2U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz2__v2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz2[3U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz2__v3;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3[0U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3__v0;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3[1U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3__v1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3[2U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3__v2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3[3U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3__v3;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4[0U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4__v0;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4[1U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4__v1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4[2U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4__v2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4[3U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4__v3;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4[0U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4__v0;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4[1U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4__v1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4[2U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4__v2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4[3U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4__v3;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep2[0U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep2__v0;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep2[1U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep2__v1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep2[2U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep2__v2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep2[3U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep2__v3;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2[0U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2__v0;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2[1U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2__v1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2[2U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2__v2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2[3U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2__v3;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3[0U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3__v0;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3[1U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3__v1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3[2U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3__v2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3[3U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3__v3;
    if (vlSelf->sh4_top__DOT__core__DOT__rst_any) {
        __Vdly__sh4_top__DOT__dc__DOT__wf_r = 0U;
        vlSelf->sh4_top__DOT__dc__DOT__wf_r = __Vdly__sh4_top__DOT__dc__DOT__wf_r;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1[0U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1__v0;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1[1U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1__v1;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1[2U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1__v2;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1[3U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1__v3;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1[0U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1__v0;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1[1U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1__v1;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1[2U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1__v2;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1[3U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1__v3;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1[0U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1__v0;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1[1U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1__v1;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1[2U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1__v2;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1[3U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1__v3;
        __Vdly__sh4_top__DOT__core__DOT__pz_pend = 0U;
        vlSelf->sh4_top__DOT__core__DOT__pz_pend = __Vdly__sh4_top__DOT__core__DOT__pz_pend;
        vlSelf->sh4_top__DOT__core__DOT__qc = 0U;
        __Vdly__sh4_top__DOT__core__DOT__fa = 0x14000000U;
        vlSelf->sh4_top__DOT__core__DOT__fa = __Vdly__sh4_top__DOT__core__DOT__fa;
        __Vdly__sh4_top__DOT__core__DOT__f_stale = 0U;
    } else {
        if (vlSelf->sh4_top__DOT__dc__DOT__pop) {
            __Vdly__sh4_top__DOT__dc__DOT__wf_r = (7U 
                                                   & ((IData)(1U) 
                                                      + (IData)(vlSelf->sh4_top__DOT__dc__DOT__wf_r)));
        }
        vlSelf->sh4_top__DOT__dc__DOT__wf_r = __Vdly__sh4_top__DOT__dc__DOT__wf_r;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1[0U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1__v0;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1[1U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1__v1;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1[2U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1__v2;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1[3U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1__v3;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1[0U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1__v0;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1[1U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1__v1;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1[2U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1__v2;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1[3U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1__v3;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1[0U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1__v0;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1[1U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1__v1;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1[2U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1__v2;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1[3U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1__v3;
        if (vlSelf->sh4_top__DOT__core__DOT__x_start) {
            __Vdly__sh4_top__DOT__core__DOT__pz_pend = 0U;
            vlSelf->sh4_top__DOT__core__DOT__qc = 0U;
        } else if (vlSelf->sh4_top__DOT__core__DOT__fe_redir) {
            __Vdly__sh4_top__DOT__core__DOT__pz_pend 
                = vlSelf->sh4_top__DOT__core__DOT__tgt_fault;
            vlSelf->sh4_top__DOT__core__DOT__qc = 0U;
        } else {
            if (vlSelf->sh4_top__DOT__core__DOT__pz_pend) {
                __Vdly__sh4_top__DOT__core__DOT__pz_pend = 0U;
            }
            vlSelf->sh4_top__DOT__core__DOT__qc = (0x1fU 
                                                   & ((((IData)(vlSelf->sh4_top__DOT__core__DOT__qc) 
                                                        - (IData)(vlSelf->sh4_top__DOT__core__DOT__dq_load)) 
                                                       + (IData)(vlSelf->sh4_top__DOT__core__DOT__enq_n)) 
                                                      + (IData)(vlSelf->sh4_top__DOT__core__DOT__pzw)));
        }
        vlSelf->sh4_top__DOT__core__DOT__pz_pend = __Vdly__sh4_top__DOT__core__DOT__pz_pend;
        if ((1U & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__x_start)))) {
            if (vlSelf->sh4_top__DOT__core__DOT__fe_redir) {
                __Vdly__sh4_top__DOT__core__DOT__fa 
                    = (0x1fffffffU & (((IData)(vlSelf->sh4_top__DOT__core__DOT__fe_fast) 
                                       & (IData)(vlSelf->sh4_top__DOT__if_ready))
                                       ? ((IData)(1U) 
                                          + (vlSelf->sh4_top__DOT__core__DOT__tgt_f 
                                             >> 3U))
                                       : (vlSelf->sh4_top__DOT__core__DOT__tgt_f 
                                          >> 3U)));
            } else if (((IData)(vlSelf->sh4_top__DOT__if_req) 
                        & (IData)(vlSelf->sh4_top__DOT__if_ready))) {
                __Vdly__sh4_top__DOT__core__DOT__fa 
                    = (0x1fffffffU & ((IData)(1U) + vlSelf->sh4_top__DOT__core__DOT__fa));
            }
        }
        vlSelf->sh4_top__DOT__core__DOT__fa = __Vdly__sh4_top__DOT__core__DOT__fa;
        if (((IData)(vlSelf->sh4_top__DOT__core__DOT__x_start) 
             | ((IData)(vlSelf->sh4_top__DOT__core__DOT__fe_redir) 
                & (1U != (IData)(vlSelf->sh4_top__DOT__core__DOT__x_cnt))))) {
            __Vdly__sh4_top__DOT__core__DOT__f_stale 
                = (7U & ((IData)(vlSelf->sh4_top__DOT__core__DOT__f_infl_n) 
                         - ((IData)(vlSelf->sh4_top__DOT__core__DOT__fe_fast) 
                            & (IData)(vlSelf->sh4_top__DOT__if_ready))));
        } else if (((IData)(vlSelf->sh4_top__DOT__if_rvalid) 
                    & (0U != (IData)(vlSelf->sh4_top__DOT__core__DOT__f_stale)))) {
            __Vdly__sh4_top__DOT__core__DOT__f_stale 
                = (7U & ((IData)(vlSelf->sh4_top__DOT__core__DOT__f_stale) 
                         - (IData)(1U)));
        }
    }
    vlSelf->sh4_top__DOT__core__DOT__f_stale = __Vdly__sh4_top__DOT__core__DOT__f_stale;
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__w_p0 
                       >> 0x26U)))) {
        __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0__v0 
            = (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p0);
        __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0__v0 = 1U;
        __Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0__v0 
            = (0x1fU & (IData)((vlSelf->sh4_top__DOT__core__DOT__w_p0 
                                >> 0x20U)));
        __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0__v0 
            = (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p0);
        __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0__v0 = 1U;
        __Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0__v0 
            = (0x1fU & (IData)((vlSelf->sh4_top__DOT__core__DOT__w_p0 
                                >> 0x20U)));
    }
    if (__Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0__v0) {
        vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0[__Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0__v0] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0__v0;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__w_p0 
                       >> 0x26U)))) {
        __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0__v0 
            = (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p0);
        __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0__v0 = 1U;
        __Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0__v0 
            = (0x1fU & (IData)((vlSelf->sh4_top__DOT__core__DOT__w_p0 
                                >> 0x20U)));
    }
    if (__Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0__v0) {
        vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0[__Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0__v0] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0__v0;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__w_p0 
                       >> 0x26U)))) {
        __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0__v0 
            = (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p0);
        __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0__v0 = 1U;
        __Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0__v0 
            = (0x1fU & (IData)((vlSelf->sh4_top__DOT__core__DOT__w_p0 
                                >> 0x20U)));
    }
    if (__Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0__v0) {
        vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0[__Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0__v0] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0__v0;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__w_p1 
                       >> 0x26U)))) {
        __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1__v0 
            = (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p1);
        __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1__v0 = 1U;
        __Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1__v0 
            = (0x1fU & (IData)((vlSelf->sh4_top__DOT__core__DOT__w_p1 
                                >> 0x20U)));
        __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1__v0 
            = (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p1);
        __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1__v0 = 1U;
        __Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1__v0 
            = (0x1fU & (IData)((vlSelf->sh4_top__DOT__core__DOT__w_p1 
                                >> 0x20U)));
    }
    if (__Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1__v0) {
        vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1[__Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1__v0] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1__v0;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__w_p1 
                       >> 0x26U)))) {
        __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1__v0 
            = (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p1);
        __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1__v0 = 1U;
        __Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1__v0 
            = (0x1fU & (IData)((vlSelf->sh4_top__DOT__core__DOT__w_p1 
                                >> 0x20U)));
    }
    if (__Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1__v0) {
        vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1[__Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1__v0] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1__v0;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__w_p1 
                       >> 0x26U)))) {
        __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1__v0 
            = (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p1);
        __Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1__v0 = 1U;
        __Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1__v0 
            = (0x1fU & (IData)((vlSelf->sh4_top__DOT__core__DOT__w_p1 
                                >> 0x20U)));
    }
    if (__Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1__v0) {
        vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1[__Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1__v0] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1__v0;
    }
    if (vlSelf->sh4_top__DOT__core__DOT__rst_any) {
        __Vdly__sh4_top__DOT__core__DOT__x_cnt = 0U;
        __Vdly__sh4_top__DOT__dc__DOT__wf_w = 0U;
    } else {
        if (vlSelf->sh4_top__DOT__core__DOT__x_start) {
            __Vdly__sh4_top__DOT__core__DOT__x_cnt = 2U;
        } else if (vlSelf->sh4_top__DOT__core__DOT__x_busy) {
            __Vdly__sh4_top__DOT__core__DOT__x_cnt 
                = (3U & ((IData)(vlSelf->sh4_top__DOT__core__DOT__x_cnt) 
                         - (IData)(1U)));
        }
        if (vlSelf->sh4_top__DOT__dc__DOT__push) {
            __Vdlyvval__sh4_top__DOT__dc__DOT__wf__v0 
                = (((QData)((IData)((0x7ffffffU & (
                                                   (vlSelf->sh4_top__DOT__core__DOT__m[3U] 
                                                    << 0xbU) 
                                                   | (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                                      >> 0x15U))))) 
                    << 0x24U) | (((QData)((IData)((
                                                   (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                                    << 0xdU) 
                                                   | (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                                      >> 0x13U)))) 
                                  << 4U) | (QData)((IData)(
                                                           (0xfU 
                                                            & (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                                               >> 0xeU))))));
            __Vdlyvset__sh4_top__DOT__dc__DOT__wf__v0 = 1U;
            __Vdlyvdim0__sh4_top__DOT__dc__DOT__wf__v0 
                = vlSelf->sh4_top__DOT__dc__DOT__wf_w;
            __Vdly__sh4_top__DOT__dc__DOT__wf_w = (7U 
                                                   & ((IData)(1U) 
                                                      + (IData)(vlSelf->sh4_top__DOT__dc__DOT__wf_w)));
        }
    }
    vlSelf->sh4_top__DOT__dc__DOT__wf_w = __Vdly__sh4_top__DOT__dc__DOT__wf_w;
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__wf__v0) {
        vlSelf->sh4_top__DOT__dc__DOT__wf[__Vdlyvdim0__sh4_top__DOT__dc__DOT__wf__v0] 
            = __Vdlyvval__sh4_top__DOT__dc__DOT__wf__v0;
    }
    if ((1U & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)))) {
        if (((IData)(vlSelf->sh4_top__DOT__dc__DOT__st_commit) 
             & (0x70000U == (0x7e000U & vlSelf->sh4_top__DOT__core__DOT__m[3U])))) {
            __Vdlyvval__sh4_top__DOT__dc__DOT__sq__v0 
                = ((vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                    << 0xdU) | (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                >> 0x13U));
            __Vdlyvset__sh4_top__DOT__dc__DOT__sq__v0 = 1U;
            __Vdlyvdim0__sh4_top__DOT__dc__DOT__sq__v0 
                = (0xfU & (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                           >> 0x15U));
        }
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__sq__v0) {
        vlSelf->sh4_top__DOT__dc__DOT__sq[__Vdlyvdim0__sh4_top__DOT__dc__DOT__sq__v0] 
            = __Vdlyvval__sh4_top__DOT__dc__DOT__sq__v0;
    }
    if (__Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1__v0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1[__Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1__v0] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1__v0;
    }
    if (__Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0__v0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0[__Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0__v0] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0__v0;
    }
    if (__Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1__v0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1[__Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1__v0] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1__v0;
    }
    if (__Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0__v0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0[__Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0__v0] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0__v0;
    }
    if (__Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1__v0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1[__Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1__v0] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1__v0;
    }
    if (__Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0__v0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0[__Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0__v0] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0__v0;
    }
    if (__Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1__v0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1[__Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1__v0] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1__v0;
    }
    if (__Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0__v0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0[__Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0__v0] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0__v0;
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v0) {
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v0] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v0))) 
                & vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v0]) 
               | (0x1ffffU & ((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v0) 
                              << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v0))));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v1) {
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v1] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v1))) 
                & vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v1]) 
               | (0x1ffffU & ((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v1) 
                              << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v1))));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v2) {
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v2] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v2))) 
                & vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v2]) 
               | (0x1ffffU & ((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v2) 
                              << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v2))));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v3) {
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v3] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v3))) 
                & vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v3]) 
               | (0x1ffffU & ((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v3) 
                              << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v3))));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v4) {
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v4] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v4))) 
                & vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v4]) 
               | (0x1ffffU & ((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v4) 
                              << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v4))));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v5) {
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v5] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v5))) 
                & vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v5]) 
               | (0x1ffffU & ((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v5) 
                              << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v5))));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v6) {
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v6] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v6))) 
                & vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v6]) 
               | (0x1ffffU & ((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v6) 
                              << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v6))));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v7) {
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v7] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v7))) 
                & vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v7]) 
               | (0x1ffffU & ((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v7) 
                              << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v7))));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v8) {
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v8] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v8))) 
                & vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v8]) 
               | (0x1ffffU & ((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v8) 
                              << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v8))));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v9) {
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v9] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v9))) 
                & vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v9]) 
               | (0x1ffffU & ((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v9) 
                              << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v9))));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v10) {
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v10] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v10))) 
                & vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v10]) 
               | (0x1ffffU & ((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v10) 
                              << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v10))));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v11) {
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v11] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v11))) 
                & vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v11]) 
               | (0x1ffffU & ((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v11) 
                              << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v11))));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v12) {
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v12] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v12))) 
                & vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v12]) 
               | (0x1ffffU & ((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v12) 
                              << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v12))));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v13) {
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v13] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v13))) 
                & vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v13]) 
               | (0x1ffffU & ((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v13) 
                              << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v13))));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v14) {
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v14] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v14))) 
                & vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v14]) 
               | (0x1ffffU & ((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v14) 
                              << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v14))));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v15) {
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v15] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v15))) 
                & vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v15]) 
               | (0x1ffffU & ((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v15) 
                              << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v15))));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__tags__DOT__mem__v16) {
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v16] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v16))) 
                & vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__tags__DOT__mem__v16]) 
               | (0x1ffffU & ((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__tags__DOT__mem__v16) 
                              << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__tags__DOT__mem__v16))));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v0) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v0] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v0))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v0]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v0)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v0)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v1) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v1] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v1))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v1]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v1)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v1)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v2) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v2] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v2))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v2]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v2)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v2)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v3) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v3] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v3))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v3]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v3)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v3)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v4) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v4] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v4))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v4]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v4)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v4)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v5) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v5] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v5))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v5]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v5)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v5)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v6) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v6] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v6))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v6]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v6)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v6)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v7) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v7] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v7))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v7]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v7)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v7)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v8) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v8] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v8))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v8]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v8)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v8)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v9) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v9] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v9))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v9]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v9)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v9)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v10) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v10] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v10))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v10]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v10)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v10)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v11) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v11] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v11))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v11]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v11)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v11)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v12) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v12] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v12))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v12]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v12)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v12)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v13) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v13] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v13))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v13]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v13)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v13)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v14) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v14] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v14))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v14]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v14)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v14)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v15) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v15] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v15))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v15]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v15)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v15)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v16) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v16] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v16))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v16]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v16)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v16)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v17) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v17] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v17))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v17]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v17)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v17)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v18) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v18] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v18))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v18]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v18)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v18)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v19) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v19] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v19))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v19]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v19)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v19)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v20) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v20] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v20))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v20]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v20)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v20)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v21) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v21] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v21))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v21]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v21)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v21)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v22) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v22] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v22))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v22]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v22)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v22)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v23) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v23] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v23))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v23]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v23)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v23)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v24) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v24] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v24))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v24]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v24)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v24)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v25) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v25] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v25))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v25]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v25)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v25)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v26) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v26] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v26))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v26]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v26)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v26)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v27) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v27] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v27))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v27]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v27)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v27)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v28) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v28] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v28))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v28]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v28)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v28)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v29) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v29] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v29))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v29]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v29)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v29)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v30) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v30] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v30))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v30]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v30)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v30)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v31) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v31] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v31))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v31]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v31)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v31)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v32) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v32] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v32))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v32]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v32)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v32)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v33) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v33] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v33))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v33]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v33)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v33)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v34) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v34] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v34))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v34]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v34)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v34)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v35) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v35] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v35))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v35]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v35)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v35)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v36) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v36] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v36))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v36]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v36)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v36)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v37) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v37] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v37))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v37]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v37)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v37)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v38) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v38] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v38))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v38]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v38)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v38)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v39) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v39] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v39))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v39]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v39)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v39)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v40) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v40] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v40))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v40]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v40)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v40)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v41) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v41] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v41))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v41]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v41)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v41)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v42) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v42] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v42))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v42]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v42)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v42)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v43) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v43] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v43))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v43]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v43)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v43)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v44) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v44] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v44))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v44]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v44)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v44)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v45) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v45] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v45))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v45]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v45)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v45)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v46) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v46] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v46))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v46]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v46)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v46)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v47) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v47] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v47))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v47]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v47)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v47)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v48) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v48] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v48))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v48]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v48)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v48)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v49) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v49] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v49))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v49]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v49)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v49)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v50) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v50] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v50))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v50]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v50)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v50)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v51) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v51] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v51))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v51]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v51)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v51)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v52) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v52] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v52))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v52]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v52)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v52)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v53) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v53] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v53))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v53]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v53)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v53)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v54) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v54] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v54))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v54]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v54)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v54)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v55) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v55] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v55))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v55]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v55)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v55)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v56) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v56] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v56))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v56]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v56)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v56)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v57) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v57] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v57))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v57]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v57)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v57)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v58) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v58] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v58))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v58]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v58)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v58)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v59) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v59] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v59))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v59]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v59)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v59)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v60) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v60] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v60))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v60]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v60)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v60)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v61) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v61] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v61))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v61]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v61)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v61)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v62) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v62] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v62))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v62]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v62)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v62)));
    }
    if (__Vdlyvset__sh4_top__DOT__ic__DOT__data__DOT__mem__v63) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v63] 
            = (((~ (1ULL << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v63))) 
                & vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__ic__DOT__data__DOT__mem__v63]) 
               | ((QData)((IData)(__Vdlyvval__sh4_top__DOT__ic__DOT__data__DOT__mem__v63)) 
                  << (IData)(__Vdlyvlsb__sh4_top__DOT__ic__DOT__data__DOT__mem__v63)));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v0) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v0] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v0))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v0]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v0) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v0))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v1) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v1] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v1))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v1]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v1) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v1))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v2) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v2] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v2))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v2]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v2) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v2))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v3) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v3] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v3))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v3]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v3) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v3))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v4) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v4] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v4))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v4]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v4) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v4))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v5) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v5] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v5))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v5]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v5) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v5))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v6) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v6] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v6))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v6]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v6) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v6))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v7) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v7] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v7))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v7]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v7) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v7))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v8) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v8] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v8))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v8]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v8) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v8))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v9) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v9] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v9))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v9]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v9) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v9))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v10) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v10] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v10))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v10]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v10) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v10))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v11) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v11] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v11))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v11]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v11) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v11))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v12) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v12] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v12))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v12]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v12) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v12))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v13) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v13] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v13))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v13]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v13) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v13))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v14) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v14] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v14))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v14]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v14) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v14))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v15) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v15] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v15))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v15]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v15) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v15))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v16) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v16] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v16))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v16]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v16) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v16))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v17) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v17] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v17))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v17]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v17) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v17))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v18) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v18] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v18))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v18]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v18) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v18))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v19) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v19] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v19))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v19]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v19) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v19))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v20) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v20] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v20))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v20]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v20) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v20))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v21) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v21] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v21))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v21]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v21) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v21))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v22) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v22] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v22))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v22]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v22) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v22))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v23) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v23] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v23))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v23]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v23) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v23))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v24) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v24] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v24))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v24]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v24) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v24))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v25) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v25] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v25))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v25]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v25) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v25))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v26) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v26] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v26))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v26]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v26) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v26))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v27) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v27] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v27))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v27]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v27) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v27))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v28) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v28] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v28))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v28]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v28) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v28))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v29) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v29] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v29))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v29]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v29) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v29))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v30) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v30] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v30))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v30]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v30) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v30))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v31) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v31] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v31))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v31]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v31) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_od__DOT__mem__v31))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v0) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v0] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v0))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v0]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v0) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v0))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v1) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v1] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v1))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v1]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v1) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v1))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v2) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v2] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v2))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v2]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v2) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v2))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v3) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v3] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v3))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v3]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v3) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v3))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v4) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v4] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v4))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v4]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v4) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v4))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v5) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v5] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v5))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v5]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v5) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v5))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v6) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v6] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v6))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v6]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v6) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v6))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v7) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v7] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v7))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v7]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v7) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v7))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v8) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v8] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v8))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v8]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v8) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v8))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v9) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v9] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v9))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v9]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v9) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v9))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v10) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v10] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v10))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v10]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v10) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v10))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v11) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v11] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v11))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v11]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v11) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v11))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v12) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v12] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v12))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v12]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v12) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v12))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v13) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v13] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v13))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v13]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v13) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v13))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v14) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v14] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v14))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v14]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v14) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v14))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v15) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v15] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v15))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v15]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v15) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v15))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v16) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v16] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v16))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v16]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v16) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v16))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v17) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v17] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v17))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v17]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v17) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v17))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v18) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v18] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v18))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v18]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v18) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v18))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v19) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v19] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v19))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v19]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v19) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v19))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v20) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v20] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v20))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v20]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v20) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v20))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v21) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v21] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v21))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v21]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v21) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v21))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v22) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v22] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v22))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v22]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v22) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v22))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v23) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v23] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v23))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v23]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v23) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v23))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v24) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v24] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v24))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v24]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v24) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v24))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v25) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v25] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v25))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v25]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v25) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v25))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v26) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v26] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v26))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v26]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v26) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v26))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v27) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v27] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v27))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v27]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v27) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v27))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v28) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v28] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v28))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v28]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v28) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v28))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v29) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v29] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v29))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v29]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v29) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v29))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v30) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v30] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v30))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v30]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v30) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v30))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v31) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v31] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v31))) 
                & vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v31]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v31) 
                                   << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__data_ev__DOT__mem__v31))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v0) {
        vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v0] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v0))) 
                & vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v0]) 
               | (0xffffU & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v0) 
                             << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v0))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v1) {
        vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v1] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v1))) 
                & vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v1]) 
               | (0xffffU & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v1) 
                             << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v1))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v2) {
        vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v2] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v2))) 
                & vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v2]) 
               | (0xffffU & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v2) 
                             << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v2))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v3) {
        vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v3] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v3))) 
                & vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v3]) 
               | (0xffffU & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v3) 
                             << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v3))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v4) {
        vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v4] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v4))) 
                & vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v4]) 
               | (0xffffU & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v4) 
                             << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v4))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v5) {
        vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v5] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v5))) 
                & vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v5]) 
               | (0xffffU & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v5) 
                             << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v5))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v6) {
        vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v6] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v6))) 
                & vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v6]) 
               | (0xffffU & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v6) 
                             << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v6))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v7) {
        vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v7] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v7))) 
                & vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v7]) 
               | (0xffffU & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v7) 
                             << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v7))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v8) {
        vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v8] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v8))) 
                & vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v8]) 
               | (0xffffU & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v8) 
                             << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v8))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v9) {
        vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v9] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v9))) 
                & vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v9]) 
               | (0xffffU & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v9) 
                             << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v9))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v10) {
        vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v10] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v10))) 
                & vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v10]) 
               | (0xffffU & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v10) 
                             << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v10))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v11) {
        vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v11] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v11))) 
                & vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v11]) 
               | (0xffffU & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v11) 
                             << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v11))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v12) {
        vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v12] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v12))) 
                & vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v12]) 
               | (0xffffU & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v12) 
                             << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v12))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v13) {
        vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v13] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v13))) 
                & vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v13]) 
               | (0xffffU & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v13) 
                             << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v13))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v14) {
        vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v14] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v14))) 
                & vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v14]) 
               | (0xffffU & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v14) 
                             << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v14))));
    }
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__tags__DOT__mem__v15) {
        vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem[__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v15] 
            = (((~ ((IData)(1U) << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v15))) 
                & vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem
                [__Vdlyvdim0__sh4_top__DOT__dc__DOT__tags__DOT__mem__v15]) 
               | (0xffffU & ((IData)(__Vdlyvval__sh4_top__DOT__dc__DOT__tags__DOT__mem__v15) 
                             << (IData)(__Vdlyvlsb__sh4_top__DOT__dc__DOT__tags__DOT__mem__v15))));
    }
    if (vlSelf->sh4_top__DOT__core__DOT__rst_any) {
        vlSelf->sh4_top__DOT__core__DOT__f_infl = 0U;
        vlSelf->sh4_top__DOT__rd_busy = 0U;
        vlSelf->sh4_top__DOT__core__DOT__ib1[0U] = 
            Vsh4_top__ConstPool__CONST_h8599945e_0[0U];
        vlSelf->sh4_top__DOT__core__DOT__ib1[1U] = 
            Vsh4_top__ConstPool__CONST_h8599945e_0[1U];
        vlSelf->sh4_top__DOT__core__DOT__ib1[2U] = 
            Vsh4_top__ConstPool__CONST_h8599945e_0[2U];
        vlSelf->sh4_top__DOT__core__DOT__ib1[3U] = 
            Vsh4_top__ConstPool__CONST_h8599945e_0[3U];
        vlSelf->sh4_top__DOT__core__DOT__ib1[4U] = 
            Vsh4_top__ConstPool__CONST_h8599945e_0[4U];
        vlSelf->sh4_top__DOT__core__DOT__ib1[5U] = 
            Vsh4_top__ConstPool__CONST_h8599945e_0[5U];
        vlSelf->sh4_top__DOT__core__DOT__ib1[6U] = 
            Vsh4_top__ConstPool__CONST_h8599945e_0[6U];
        vlSelf->sh4_top__DOT__core__DOT__ib1[7U] = 
            Vsh4_top__ConstPool__CONST_h8599945e_0[7U];
        vlSelf->sh4_top__DOT__core__DOT__ib1[8U] = 
            Vsh4_top__ConstPool__CONST_h8599945e_0[8U];
        vlSelf->sh4_top__DOT__core__DOT__f_halt = 0U;
        vlSelf->sh4_top__DOT__core__DOT__dq_v = 0U;
        vlSelf->sh4_top__DOT__core__DOT__dec_ds = 0U;
        __Vdly__sh4_top__DOT__core__DOT__fpc = 0xa0000000U;
        vlSelf->sh4_top__DOT__core__DOT__fpc = __Vdly__sh4_top__DOT__core__DOT__fpc;
        __Vdly__sh4_top__DOT__ic__DOT__st = 0U;
        __Vdly__sh4_top__DOT__ic__DOT__a_v = 0U;
        __Vdly__sh4_top__DOT__ic__DOT__inv_cnt = 0U;
        __Vdly__sh4_top__DOT__ic__DOT__beat = 0U;
        __Vdly__sh4_top__DOT__ic__DOT__a_fill = 0U;
        __Vdly__sh4_top__DOT__ic__DOT__ici_pend = 0U;
        vlSelf->sh4_top__DOT__ic__DOT__ici_pend = __Vdly__sh4_top__DOT__ic__DOT__ici_pend;
        vlSelf->sh4_top__DOT__ic__DOT__beat = __Vdly__sh4_top__DOT__ic__DOT__beat;
        vlSelf->sh4_top__DOT__ic__DOT__inv_cnt = __Vdly__sh4_top__DOT__ic__DOT__inv_cnt;
        vlSelf->sh4_top__DOT__ic__DOT__a_fill = __Vdly__sh4_top__DOT__ic__DOT__a_fill;
        vlSelf->sh4_top__DOT__ic__DOT__a_v = __Vdly__sh4_top__DOT__ic__DOT__a_v;
        vlSelf->sh4_top__DOT__ic__DOT__st = __Vdly__sh4_top__DOT__ic__DOT__st;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn = 1U;
        __Vdly__sh4_top__DOT__core__DOT__qh = 0U;
        __Vdly__sh4_top__DOT__core__DOT__qt = 0U;
    } else {
        vlSelf->sh4_top__DOT__core__DOT__f_infl = vlSelf->sh4_top__DOT__core__DOT__f_infl_n;
        if (((IData)(vlSelf->rd_req) & (IData)(vlSelf->rd_ready))) {
            vlSelf->sh4_top__DOT__rd_busy = 1U;
        }
        if (((IData)(vlSelf->rd_valid) & (IData)(vlSelf->rd_last))) {
            vlSelf->sh4_top__DOT__rd_busy = 0U;
        }
        vlSelf->sh4_top__DOT__core__DOT__ib1[0U] = 
            vlSelf->sh4_top__DOT__core__DOT__ib1_n[0U];
        vlSelf->sh4_top__DOT__core__DOT__ib1[1U] = 
            vlSelf->sh4_top__DOT__core__DOT__ib1_n[1U];
        vlSelf->sh4_top__DOT__core__DOT__ib1[2U] = 
            vlSelf->sh4_top__DOT__core__DOT__ib1_n[2U];
        vlSelf->sh4_top__DOT__core__DOT__ib1[3U] = 
            vlSelf->sh4_top__DOT__core__DOT__ib1_n[3U];
        vlSelf->sh4_top__DOT__core__DOT__ib1[4U] = 
            vlSelf->sh4_top__DOT__core__DOT__ib1_n[4U];
        vlSelf->sh4_top__DOT__core__DOT__ib1[5U] = 
            vlSelf->sh4_top__DOT__core__DOT__ib1_n[5U];
        vlSelf->sh4_top__DOT__core__DOT__ib1[6U] = 
            vlSelf->sh4_top__DOT__core__DOT__ib1_n[6U];
        vlSelf->sh4_top__DOT__core__DOT__ib1[7U] = 
            vlSelf->sh4_top__DOT__core__DOT__ib1_n[7U];
        vlSelf->sh4_top__DOT__core__DOT__ib1[8U] = 
            vlSelf->sh4_top__DOT__core__DOT__ib1_n[8U];
        if (vlSelf->sh4_top__DOT__core__DOT__x_start) {
            vlSelf->sh4_top__DOT__core__DOT__f_halt = 1U;
            __Vdly__sh4_top__DOT__core__DOT__qt = vlSelf->sh4_top__DOT__core__DOT__qh;
        } else {
            if (vlSelf->sh4_top__DOT__core__DOT__fe_redir) {
                vlSelf->sh4_top__DOT__core__DOT__f_halt 
                    = vlSelf->sh4_top__DOT__core__DOT__tgt_fault;
                __Vdly__sh4_top__DOT__core__DOT__qh 
                    = vlSelf->sh4_top__DOT__core__DOT__qh;
                __Vdly__sh4_top__DOT__core__DOT__qt 
                    = vlSelf->sh4_top__DOT__core__DOT__qh;
            } else {
                if (vlSelf->sh4_top__DOT__core__DOT__pz_seq) {
                    vlSelf->sh4_top__DOT__core__DOT__f_halt = 1U;
                }
                __Vdly__sh4_top__DOT__core__DOT__qh 
                    = (0xfU & ((IData)(vlSelf->sh4_top__DOT__core__DOT__qh) 
                               + (IData)(vlSelf->sh4_top__DOT__core__DOT__dq_load)));
                __Vdly__sh4_top__DOT__core__DOT__qt 
                    = (0xfU & (((IData)(vlSelf->sh4_top__DOT__core__DOT__qt) 
                                + (IData)(vlSelf->sh4_top__DOT__core__DOT__enq_n)) 
                               + (IData)(vlSelf->sh4_top__DOT__core__DOT__pzw)));
            }
            if (vlSelf->sh4_top__DOT__core__DOT__resp_ok) {
                if ((0U >= (3U & (IData)(vlSelf->sh4_top__DOT__ic__DOT__a_tag)))) {
                    __Vdlyvval__sh4_top__DOT__core__DOT__q_h__v0 
                        = vlSelf->sh4_top__DOT__core__DOT__hw
                        [0U];
                    __Vdlyvset__sh4_top__DOT__core__DOT__q_h__v0 = 1U;
                    __Vdlyvdim0__sh4_top__DOT__core__DOT__q_h__v0 
                        = (0xfU & ((IData)(vlSelf->sh4_top__DOT__core__DOT__qt) 
                                   - (3U & (IData)(vlSelf->sh4_top__DOT__ic__DOT__a_tag))));
                    __Vdlyvdim0__sh4_top__DOT__core__DOT__q_pz__v0 
                        = (0xfU & ((IData)(vlSelf->sh4_top__DOT__core__DOT__qt) 
                                   - (3U & (IData)(vlSelf->sh4_top__DOT__ic__DOT__a_tag))));
                }
                if ((1U >= (3U & (IData)(vlSelf->sh4_top__DOT__ic__DOT__a_tag)))) {
                    __Vdlyvval__sh4_top__DOT__core__DOT__q_h__v1 
                        = vlSelf->sh4_top__DOT__core__DOT__hw
                        [1U];
                    __Vdlyvset__sh4_top__DOT__core__DOT__q_h__v1 = 1U;
                    __Vdlyvdim0__sh4_top__DOT__core__DOT__q_h__v1 
                        = (0xfU & (((IData)(1U) + (IData)(vlSelf->sh4_top__DOT__core__DOT__qt)) 
                                   - (3U & (IData)(vlSelf->sh4_top__DOT__ic__DOT__a_tag))));
                    __Vdlyvdim0__sh4_top__DOT__core__DOT__q_pz__v1 
                        = (0xfU & (((IData)(1U) + (IData)(vlSelf->sh4_top__DOT__core__DOT__qt)) 
                                   - (3U & (IData)(vlSelf->sh4_top__DOT__ic__DOT__a_tag))));
                }
                if ((2U >= (3U & (IData)(vlSelf->sh4_top__DOT__ic__DOT__a_tag)))) {
                    __Vdlyvval__sh4_top__DOT__core__DOT__q_h__v2 
                        = vlSelf->sh4_top__DOT__core__DOT__hw
                        [2U];
                    __Vdlyvset__sh4_top__DOT__core__DOT__q_h__v2 = 1U;
                    __Vdlyvdim0__sh4_top__DOT__core__DOT__q_h__v2 
                        = (0xfU & (((IData)(2U) + (IData)(vlSelf->sh4_top__DOT__core__DOT__qt)) 
                                   - (3U & (IData)(vlSelf->sh4_top__DOT__ic__DOT__a_tag))));
                    __Vdlyvdim0__sh4_top__DOT__core__DOT__q_pz__v2 
                        = (0xfU & (((IData)(2U) + (IData)(vlSelf->sh4_top__DOT__core__DOT__qt)) 
                                   - (3U & (IData)(vlSelf->sh4_top__DOT__ic__DOT__a_tag))));
                }
                __Vdlyvval__sh4_top__DOT__core__DOT__q_h__v3 
                    = vlSelf->sh4_top__DOT__core__DOT__hw
                    [3U];
                __Vdlyvset__sh4_top__DOT__core__DOT__q_h__v3 = 1U;
                __Vdlyvdim0__sh4_top__DOT__core__DOT__q_h__v3 
                    = (0xfU & (((IData)(3U) + (IData)(vlSelf->sh4_top__DOT__core__DOT__qt)) 
                               - (3U & (IData)(vlSelf->sh4_top__DOT__ic__DOT__a_tag))));
                __Vdlyvdim0__sh4_top__DOT__core__DOT__q_pz__v3 
                    = (0xfU & (((IData)(3U) + (IData)(vlSelf->sh4_top__DOT__core__DOT__qt)) 
                               - (3U & (IData)(vlSelf->sh4_top__DOT__ic__DOT__a_tag))));
            }
            if (vlSelf->sh4_top__DOT__core__DOT__pzw) {
                __Vdlyvset__sh4_top__DOT__core__DOT__q_h__v4 = 1U;
                __Vdlyvdim0__sh4_top__DOT__core__DOT__q_h__v4 
                    = vlSelf->sh4_top__DOT__core__DOT__qt;
                __Vdlyvdim0__sh4_top__DOT__core__DOT__q_pz__v4 
                    = vlSelf->sh4_top__DOT__core__DOT__qt;
            }
        }
        if (((IData)(vlSelf->sh4_top__DOT__core__DOT__x_start) 
             | (IData)(vlSelf->sh4_top__DOT__core__DOT__fe_redir))) {
            vlSelf->sh4_top__DOT__core__DOT__dq_v = 0U;
            vlSelf->sh4_top__DOT__core__DOT__dec_ds = 0U;
        } else {
            if (vlSelf->sh4_top__DOT__core__DOT__dq_load) {
                vlSelf->sh4_top__DOT__core__DOT__dq_v = 1U;
            } else if (vlSelf->sh4_top__DOT__core__DOT__dec_take) {
                vlSelf->sh4_top__DOT__core__DOT__dq_v = 0U;
            }
            if (vlSelf->sh4_top__DOT__core__DOT__dec_take) {
                vlSelf->sh4_top__DOT__core__DOT__dec_ds 
                    = (1U & (vlSymsp->TOP__sh4_top__DOT__core__DOT__dec.__PVT__d[4U] 
                             >> 0xaU));
            }
        }
        if ((1U & (~ ((IData)(vlSelf->sh4_top__DOT__core__DOT__x_start) 
                      | (IData)(vlSelf->sh4_top__DOT__core__DOT__fe_redir))))) {
            if (vlSelf->sh4_top__DOT__core__DOT__dq_load) {
                vlSelf->sh4_top__DOT__core__DOT__dq_pc 
                    = vlSelf->sh4_top__DOT__core__DOT__fpc;
                vlSelf->sh4_top__DOT__core__DOT__dq_ir 
                    = ((IData)(vlSelf->sh4_top__DOT__core__DOT__byp)
                        ? vlSelf->sh4_top__DOT__core__DOT__hw
                       [(3U & (IData)(vlSelf->sh4_top__DOT__ic__DOT__a_tag))]
                        : vlSelf->sh4_top__DOT__core__DOT__q_h
                       [vlSelf->sh4_top__DOT__core__DOT__qh]);
                vlSelf->sh4_top__DOT__core__DOT__dq_pz 
                    = ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__byp)) 
                       & vlSelf->sh4_top__DOT__core__DOT__q_pz
                       [vlSelf->sh4_top__DOT__core__DOT__qh]);
            }
        }
        if ((1U & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__x_start)))) {
            if (vlSelf->sh4_top__DOT__core__DOT__fe_redir) {
                __Vdly__sh4_top__DOT__core__DOT__fpc 
                    = vlSelf->sh4_top__DOT__core__DOT__tgt_f;
            } else if (vlSelf->sh4_top__DOT__core__DOT__dq_load) {
                __Vdly__sh4_top__DOT__core__DOT__fpc 
                    = ((IData)(2U) + vlSelf->sh4_top__DOT__core__DOT__fpc);
            }
        }
        vlSelf->sh4_top__DOT__core__DOT__fpc = __Vdly__sh4_top__DOT__core__DOT__fpc;
        if (vlSelf->sh4_top__DOT__ici_pulse) {
            __Vdly__sh4_top__DOT__ic__DOT__ici_pend = 1U;
        }
        if ((((IData)(vlSelf->sh4_top__DOT__ic__DOT__ici_pend) 
              & (0U == (IData)(vlSelf->sh4_top__DOT__ic__DOT__st))) 
             & (~ (IData)(vlSelf->sh4_top__DOT__ic__DOT__a_v)))) {
            __Vdly__sh4_top__DOT__ic__DOT__st = 5U;
            __Vdly__sh4_top__DOT__ic__DOT__inv_cnt = 0U;
            __Vdly__sh4_top__DOT__ic__DOT__ici_pend = 0U;
        }
        if (((IData)(vlSelf->sh4_top__DOT__if_req) 
             & (IData)(vlSelf->sh4_top__DOT__if_ready))) {
            __Vdly__sh4_top__DOT__ic__DOT__a_v = 1U;
        }
        if ((4U & (IData)(vlSelf->sh4_top__DOT__ic__DOT__st))) {
            if ((2U & (IData)(vlSelf->sh4_top__DOT__ic__DOT__st))) {
                __Vdly__sh4_top__DOT__ic__DOT__st = 0U;
            } else if ((1U & (IData)(vlSelf->sh4_top__DOT__ic__DOT__st))) {
                __Vdly__sh4_top__DOT__ic__DOT__inv_cnt 
                    = (0xffU & ((IData)(1U) + (IData)(vlSelf->sh4_top__DOT__ic__DOT__inv_cnt)));
                if ((0xffU == (IData)(vlSelf->sh4_top__DOT__ic__DOT__inv_cnt))) {
                    __Vdly__sh4_top__DOT__ic__DOT__st = 0U;
                }
            } else {
                __Vdly__sh4_top__DOT__ic__DOT__a_v = 0U;
                __Vdly__sh4_top__DOT__ic__DOT__st = 0U;
            }
        } else if ((2U & (IData)(vlSelf->sh4_top__DOT__ic__DOT__st))) {
            if ((1U & (IData)(vlSelf->sh4_top__DOT__ic__DOT__st))) {
                __Vdly__sh4_top__DOT__ic__DOT__st = 4U;
            } else if (vlSelf->sh4_top__DOT__i_rd_valid) {
                if (vlSelf->sh4_top__DOT__ic__DOT__a_fill) {
                    __Vdly__sh4_top__DOT__ic__DOT__beat 
                        = (3U & ((IData)(1U) + (IData)(vlSelf->sh4_top__DOT__ic__DOT__beat)));
                    if (vlSelf->rd_last) {
                        __Vdly__sh4_top__DOT__ic__DOT__st = 3U;
                    }
                } else {
                    vlSelf->sh4_top__DOT__ic__DOT__ubuf 
                        = vlSelf->rd_data;
                    __Vdly__sh4_top__DOT__ic__DOT__st = 4U;
                }
            }
        } else if ((1U & (IData)(vlSelf->sh4_top__DOT__ic__DOT__st))) {
            if (((IData)(vlSelf->sh4_top__DOT__grant_i) 
                 & (IData)(vlSelf->rd_ready))) {
                __Vdly__sh4_top__DOT__ic__DOT__st = 2U;
                __Vdly__sh4_top__DOT__ic__DOT__beat = 0U;
            }
        } else if (vlSelf->sh4_top__DOT__ic__DOT__a_v) {
            if (((IData)(vlSelf->sh4_top__DOT__ic__DOT__a_cacheable) 
                 & (IData)(vlSelf->sh4_top__DOT__ic__DOT__hit))) {
                __Vdly__sh4_top__DOT__ic__DOT__a_v = 0U;
            } else {
                __Vdly__sh4_top__DOT__ic__DOT__a_fill 
                    = vlSelf->sh4_top__DOT__ic__DOT__a_cacheable;
                __Vdly__sh4_top__DOT__ic__DOT__st = 1U;
            }
        }
        vlSelf->sh4_top__DOT__ic__DOT__ici_pend = __Vdly__sh4_top__DOT__ic__DOT__ici_pend;
        vlSelf->sh4_top__DOT__ic__DOT__beat = __Vdly__sh4_top__DOT__ic__DOT__beat;
        vlSelf->sh4_top__DOT__ic__DOT__inv_cnt = __Vdly__sh4_top__DOT__ic__DOT__inv_cnt;
        vlSelf->sh4_top__DOT__ic__DOT__a_fill = __Vdly__sh4_top__DOT__ic__DOT__a_fill;
        vlSelf->sh4_top__DOT__ic__DOT__a_v = __Vdly__sh4_top__DOT__ic__DOT__a_v;
        vlSelf->sh4_top__DOT__ic__DOT__st = __Vdly__sh4_top__DOT__ic__DOT__st;
        if (vlSelf->sh4_top__DOT__core__DOT__fpscr_wr) {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn 
                = (1U & (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                         >> 5U));
        }
    }
    vlSelf->sh4_top__DOT__core__DOT__qh = __Vdly__sh4_top__DOT__core__DOT__qh;
    vlSelf->sh4_top__DOT__core__DOT__qt = __Vdly__sh4_top__DOT__core__DOT__qt;
    if (__Vdlyvset__sh4_top__DOT__core__DOT__q_h__v0) {
        vlSelf->sh4_top__DOT__core__DOT__q_pz[__Vdlyvdim0__sh4_top__DOT__core__DOT__q_pz__v0] = 0U;
        vlSelf->sh4_top__DOT__core__DOT__q_h[__Vdlyvdim0__sh4_top__DOT__core__DOT__q_h__v0] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__q_h__v0;
    }
    if (__Vdlyvset__sh4_top__DOT__core__DOT__q_h__v1) {
        vlSelf->sh4_top__DOT__core__DOT__q_pz[__Vdlyvdim0__sh4_top__DOT__core__DOT__q_pz__v1] = 0U;
        vlSelf->sh4_top__DOT__core__DOT__q_h[__Vdlyvdim0__sh4_top__DOT__core__DOT__q_h__v1] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__q_h__v1;
    }
    if (__Vdlyvset__sh4_top__DOT__core__DOT__q_h__v2) {
        vlSelf->sh4_top__DOT__core__DOT__q_pz[__Vdlyvdim0__sh4_top__DOT__core__DOT__q_pz__v2] = 0U;
        vlSelf->sh4_top__DOT__core__DOT__q_h[__Vdlyvdim0__sh4_top__DOT__core__DOT__q_h__v2] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__q_h__v2;
    }
    if (__Vdlyvset__sh4_top__DOT__core__DOT__q_h__v3) {
        vlSelf->sh4_top__DOT__core__DOT__q_pz[__Vdlyvdim0__sh4_top__DOT__core__DOT__q_pz__v3] = 0U;
        vlSelf->sh4_top__DOT__core__DOT__q_h[__Vdlyvdim0__sh4_top__DOT__core__DOT__q_h__v3] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__q_h__v3;
    }
    if (__Vdlyvset__sh4_top__DOT__core__DOT__q_h__v4) {
        vlSelf->sh4_top__DOT__core__DOT__q_pz[__Vdlyvdim0__sh4_top__DOT__core__DOT__q_pz__v4] = 1U;
        vlSelf->sh4_top__DOT__core__DOT__q_h[__Vdlyvdim0__sh4_top__DOT__core__DOT__q_h__v4] = 0U;
    }
    if (vlSelf->sh4_top__DOT__core__DOT__rst_any) {
        vlSelf->__Vdly__sh4_top__DOT__dc__DOT__st = 0U;
        __Vdly__sh4_top__DOT__dc__DOT__wf_n = 0U;
        vlSelf->sh4_top__DOT__dc__DOT__ub_v = 0U;
        __Vdly__sh4_top__DOT__dc__DOT__ub_w = 0U;
        __Vdly__sh4_top__DOT__dc__DOT__sq_st = 0U;
        __Vdly__sh4_top__DOT__dc__DOT__kind_fill = 0U;
        __Vdly__sh4_top__DOT__dc__DOT__beat = 0U;
        __Vdly__sh4_top__DOT__dc__DOT__inv_cnt = 0U;
    } else {
        __Vdly__sh4_top__DOT__dc__DOT__wf_n = (0xfU 
                                               & (((IData)(vlSelf->sh4_top__DOT__dc__DOT__wf_n) 
                                                   + (IData)(vlSelf->sh4_top__DOT__dc__DOT__push)) 
                                                  - (IData)(vlSelf->sh4_top__DOT__dc__DOT__pop)));
        if (vlSelf->sh4_top__DOT__dc__DOT__st_commit) {
            vlSelf->sh4_top__DOT__dc__DOT__ub_v = 0U;
        }
        if (vlSelf->sh4_top__DOT__creg_we) {
            if ((0xff00001cU == ((vlSelf->sh4_top__DOT__core__DOT__m[3U] 
                                  << 0xdU) | (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                              >> 0x13U)))) {
                if (((vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                      >> 0x16U) & (0U == (IData)(vlSelf->sh4_top__DOT__dc__DOT__st)))) {
                    vlSelf->__Vdly__sh4_top__DOT__dc__DOT__st = 4U;
                    __Vdly__sh4_top__DOT__dc__DOT__inv_cnt = 0U;
                }
            }
        }
        if (vlSelf->sh4_top__DOT____Vcellinp__dc__m_last) {
            vlSelf->sh4_top__DOT__dc__DOT__ub_v = 0U;
        }
        if ((4U & (IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_st))) {
            if ((2U & (IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_st))) {
                __Vdly__sh4_top__DOT__dc__DOT__sq_st = 0U;
            } else if ((1U & (IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_st))) {
                if (vlSelf->sh4_top__DOT__dc__DOT__take) {
                    __Vdly__sh4_top__DOT__dc__DOT__sq_st = 0U;
                }
            } else if (vlSelf->sh4_top__DOT__dc__DOT__take) {
                __Vdly__sh4_top__DOT__dc__DOT__sq_st = 5U;
            }
        } else if ((2U & (IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_st))) {
            if ((1U & (IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_st))) {
                if (vlSelf->sh4_top__DOT__dc__DOT__take) {
                    __Vdly__sh4_top__DOT__dc__DOT__sq_st = 4U;
                }
            } else if (vlSelf->sh4_top__DOT__dc__DOT__take) {
                __Vdly__sh4_top__DOT__dc__DOT__sq_st = 3U;
            }
        } else if ((1U & (IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_st))) {
            if (((0U == (IData)(vlSelf->sh4_top__DOT__dc__DOT__wf_n)) 
                 & (~ (IData)(vlSelf->sh4_top__DOT__dc__DOT__o_v)))) {
                __Vdly__sh4_top__DOT__dc__DOT__sq_st = 2U;
            }
        } else if ((((IData)(vlSelf->sh4_top__DOT__dw_req) 
                     & (0x1000U == (0x3800U & vlSelf->sh4_top__DOT__core__DOT__m[1U]))) 
                    & (0x70000U == (0x7e000U & vlSelf->sh4_top__DOT__core__DOT__m[3U])))) {
            vlSelf->sh4_top__DOT__dc__DOT__sq_sel = 
                (1U & (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                       >> 0x18U));
            vlSelf->sh4_top__DOT__dc__DOT__sq_dest 
                = ((0x1c000000U & (((0x1000000U & vlSelf->sh4_top__DOT__core__DOT__m[2U])
                                     ? (vlSelf->sh4_top__DOT__dc__DOT__qacr1 
                                        >> 2U) : (vlSelf->sh4_top__DOT__dc__DOT__qacr0 
                                                  >> 2U)) 
                                   << 0x1aU)) | (0x3ffffe0U 
                                                 & ((vlSelf->sh4_top__DOT__core__DOT__m[3U] 
                                                     << 0xdU) 
                                                    | (0x1fe0U 
                                                       & (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                                          >> 0x13U)))));
            __Vdly__sh4_top__DOT__dc__DOT__sq_st = 1U;
        }
        if ((4U & (IData)(vlSelf->sh4_top__DOT__dc__DOT__st))) {
            if ((2U & (IData)(vlSelf->sh4_top__DOT__dc__DOT__st))) {
                vlSelf->__Vdly__sh4_top__DOT__dc__DOT__st = 0U;
            } else if ((1U & (IData)(vlSelf->sh4_top__DOT__dc__DOT__st))) {
                vlSelf->__Vdly__sh4_top__DOT__dc__DOT__st = 0U;
            } else {
                __Vdly__sh4_top__DOT__dc__DOT__inv_cnt 
                    = (0x1ffU & ((IData)(1U) + (IData)(vlSelf->sh4_top__DOT__dc__DOT__inv_cnt)));
                if ((0x1ffU == (IData)(vlSelf->sh4_top__DOT__dc__DOT__inv_cnt))) {
                    vlSelf->__Vdly__sh4_top__DOT__dc__DOT__st = 0U;
                }
            }
        } else if ((2U & (IData)(vlSelf->sh4_top__DOT__dc__DOT__st))) {
            if ((1U & (IData)(vlSelf->sh4_top__DOT__dc__DOT__st))) {
                if (vlSelf->sh4_top__DOT__d_rd_valid) {
                    if (vlSelf->sh4_top__DOT__dc__DOT__kind_fill) {
                        __Vdly__sh4_top__DOT__dc__DOT__beat 
                            = (3U & ((IData)(1U) + (IData)(vlSelf->sh4_top__DOT__dc__DOT__beat)));
                        if (vlSelf->rd_last) {
                            vlSelf->__Vdly__sh4_top__DOT__dc__DOT__st = 0U;
                        }
                    } else {
                        __Vdlyvval__sh4_top__DOT__dc__DOT__ub_d__v0 
                            = ((4U & vlSelf->sh4_top__DOT__dc__DOT__u_addr)
                                ? (IData)((vlSelf->rd_data 
                                           >> 0x20U))
                                : (IData)(vlSelf->rd_data));
                        __Vdlyvset__sh4_top__DOT__dc__DOT__ub_d__v0 = 1U;
                        __Vdlyvdim0__sh4_top__DOT__dc__DOT__ub_d__v0 
                            = vlSelf->sh4_top__DOT__dc__DOT__ub_w;
                        vlSelf->__Vdly__sh4_top__DOT__dc__DOT__st = 0U;
                        __Vdlyvval__sh4_top__DOT__dc__DOT__ub_a__v0 
                            = (0x7ffffffU & (vlSelf->sh4_top__DOT__dc__DOT__u_addr 
                                             >> 2U));
                        __Vdlyvset__sh4_top__DOT__dc__DOT__ub_a__v0 = 1U;
                        __Vdlyvdim0__sh4_top__DOT__dc__DOT__ub_a__v0 
                            = vlSelf->sh4_top__DOT__dc__DOT__ub_w;
                        vlSelf->sh4_top__DOT__dc__DOT__ub_v 
                            = ((IData)(vlSelf->sh4_top__DOT__dc__DOT__ub_v) 
                               | (3U & ((IData)(1U) 
                                        << (IData)(vlSelf->sh4_top__DOT__dc__DOT__ub_w))));
                        __Vdly__sh4_top__DOT__dc__DOT__ub_w 
                            = (1U & (~ (IData)(vlSelf->sh4_top__DOT__dc__DOT__ub_w)));
                    }
                }
            } else if (((IData)(vlSelf->sh4_top__DOT__grant_d) 
                        & (IData)(vlSelf->rd_ready))) {
                vlSelf->__Vdly__sh4_top__DOT__dc__DOT__st = 3U;
                __Vdly__sh4_top__DOT__dc__DOT__beat = 0U;
            }
        } else if ((1U & (IData)(vlSelf->sh4_top__DOT__dc__DOT__st))) {
            if ((((0U == (IData)(vlSelf->sh4_top__DOT__dc__DOT__wf_n)) 
                  & (0U == (IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_st))) 
                 & (~ (IData)(vlSelf->sh4_top__DOT__dc__DOT__o_v)))) {
                vlSelf->__Vdly__sh4_top__DOT__dc__DOT__st = 2U;
            }
        } else if (((IData)(vlSelf->sh4_top__DOT__dc__DOT____VdfgTmp_hf5a78ebd__0) 
                    & ((~ ((IData)(vlSelf->sh4_top__DOT__dc__DOT__tag_hit) 
                           | (IData)(vlSelf->sh4_top__DOT__dc__DOT__conflict))) 
                       & (IData)(vlSelf->sh4_top__DOT__dc__DOT__cacheable)))) {
            vlSelf->__Vdly__sh4_top__DOT__dc__DOT__st = 1U;
            __Vdly__sh4_top__DOT__dc__DOT__kind_fill = 1U;
            vlSelf->sh4_top__DOT__dc__DOT__fill_idx 
                = (0x1ffU & (vlSelf->sh4_top__DOT__dc__DOT__ea_q 
                             >> 5U));
            vlSelf->sh4_top__DOT__dc__DOT__fill_tag 
                = (0x7fffU & (vlSelf->sh4_top__DOT__dc__DOT__ea_q 
                              >> 0xeU));
        } else if (((~ ((IData)(vlSelf->sh4_top__DOT__dc__DOT__cacheable) 
                        | (IData)(vlSelf->sh4_top__DOT__dc__DOT__p4))) 
                    & (IData)(vlSelf->sh4_top__DOT__dc__DOT____VdfgTmp_hf5a78ebd__0))) {
            vlSelf->__Vdly__sh4_top__DOT__dc__DOT__st = 1U;
            __Vdly__sh4_top__DOT__dc__DOT__kind_fill = 0U;
            vlSelf->sh4_top__DOT__dc__DOT__u_addr = 
                (0x1fffffffU & vlSelf->sh4_top__DOT__dc__DOT__ea_q);
        }
    }
    vlSelf->sh4_top__DOT__dc__DOT__ub_w = __Vdly__sh4_top__DOT__dc__DOT__ub_w;
    vlSelf->sh4_top__DOT__dc__DOT__beat = __Vdly__sh4_top__DOT__dc__DOT__beat;
    vlSelf->sh4_top__DOT__dc__DOT__inv_cnt = __Vdly__sh4_top__DOT__dc__DOT__inv_cnt;
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__ub_d__v0) {
        vlSelf->sh4_top__DOT__dc__DOT__ub_d[__Vdlyvdim0__sh4_top__DOT__dc__DOT__ub_d__v0] 
            = __Vdlyvval__sh4_top__DOT__dc__DOT__ub_d__v0;
    }
    vlSelf->sh4_top__DOT__dc__DOT__kind_fill = __Vdly__sh4_top__DOT__dc__DOT__kind_fill;
    vlSelf->sh4_top__DOT__dc__DOT__wf_n = __Vdly__sh4_top__DOT__dc__DOT__wf_n;
    if (__Vdlyvset__sh4_top__DOT__dc__DOT__ub_a__v0) {
        vlSelf->sh4_top__DOT__dc__DOT__ub_a[__Vdlyvdim0__sh4_top__DOT__dc__DOT__ub_a__v0] 
            = __Vdlyvval__sh4_top__DOT__dc__DOT__ub_a__v0;
    }
    if ((1U & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)))) {
        if (((IData)(vlSelf->rd_req) & (IData)(vlSelf->rd_ready))) {
            vlSelf->sh4_top__DOT__rd_own_i = vlSelf->sh4_top__DOT__grant_i;
        }
        if (vlSelf->sh4_top__DOT__dc__DOT__load_o) {
            vlSelf->sh4_top__DOT__dc__DOT__o_last = 
                ((2U > (IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_st)) 
                 || (5U == (IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_st)));
            if ((2U <= (IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_st))) {
                vlSelf->sh4_top__DOT__dc__DOT__o_burst = 1U;
                vlSelf->sh4_top__DOT__dc__DOT__o_be = 0xffU;
                vlSelf->sh4_top__DOT__dc__DOT__o_addr 
                    = vlSelf->sh4_top__DOT__dc__DOT__sq_beat_addr;
                vlSelf->sh4_top__DOT__dc__DOT__o_data 
                    = vlSelf->sh4_top__DOT__dc__DOT__sq_beat_data;
            } else {
                vlSelf->sh4_top__DOT__dc__DOT__o_burst = 0U;
                vlSelf->sh4_top__DOT__dc__DOT__o_be 
                    = ((1U & (IData)((vlSelf->sh4_top__DOT__dc__DOT__wf_head 
                                      >> 0x24U))) ? 
                       (0xf0U & ((IData)(vlSelf->sh4_top__DOT__dc__DOT__wf_head) 
                                 << 4U)) : (0xfU & (IData)(vlSelf->sh4_top__DOT__dc__DOT__wf_head)));
                vlSelf->sh4_top__DOT__dc__DOT__o_addr 
                    = (0x1ffffff8U & ((IData)((vlSelf->sh4_top__DOT__dc__DOT__wf_head 
                                               >> 0x25U)) 
                                      << 3U));
                vlSelf->sh4_top__DOT__dc__DOT__o_data 
                    = (((QData)((IData)((vlSelf->sh4_top__DOT__dc__DOT__wf_head 
                                         >> 4U))) << 0x20U) 
                       | (QData)((IData)((vlSelf->sh4_top__DOT__dc__DOT__wf_head 
                                          >> 4U))));
            }
        }
    }
    vlSelf->sh4_top__DOT__dc__DOT__sq_st = __Vdly__sh4_top__DOT__dc__DOT__sq_st;
    if (vlSelf->sh4_top__DOT__core__DOT__rst_any) {
        vlSelf->sh4_top__DOT__core__DOT__nx_ok = 0U;
        vlSelf->sh4_top__DOT__core__DOT__rr_i_v = 0U;
        vlSelf->sh4_top__DOT__core__DOT__fp_ser_act = 0U;
        __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__st = 0U;
    } else {
        if (((IData)(vlSelf->sh4_top__DOT__core__DOT__iss) 
             & (~ vlSelf->sh4_top__DOT__core__DOT__ib0[0U]))) {
            vlSelf->sh4_top__DOT__core__DOT__nx[0U] 
                = vlSelf->sh4_top__DOT__core__DOT__sx2_ent[0U];
            vlSelf->sh4_top__DOT__core__DOT__nx[1U] 
                = vlSelf->sh4_top__DOT__core__DOT__sx2_ent[1U];
            vlSelf->sh4_top__DOT__core__DOT__nx[2U] 
                = vlSelf->sh4_top__DOT__core__DOT__sx2_ent[2U];
            vlSelf->sh4_top__DOT__core__DOT__nx[3U] 
                = vlSelf->sh4_top__DOT__core__DOT__sx2_ent[3U];
            vlSelf->sh4_top__DOT__core__DOT__nx[4U] 
                = vlSelf->sh4_top__DOT__core__DOT__sx2_ent[4U];
            vlSelf->sh4_top__DOT__core__DOT__nx[5U] 
                = vlSelf->sh4_top__DOT__core__DOT__sx2_ent[5U];
            vlSelf->sh4_top__DOT__core__DOT__nx[6U] 
                = vlSelf->sh4_top__DOT__core__DOT__sx2_ent[6U];
            vlSelf->sh4_top__DOT__core__DOT__nx[7U] 
                = vlSelf->sh4_top__DOT__core__DOT__sx2_ent[7U];
            vlSelf->sh4_top__DOT__core__DOT__nx[8U] 
                = vlSelf->sh4_top__DOT__core__DOT__sx2_ent[8U];
        } else {
            vlSelf->sh4_top__DOT__core__DOT__nx[0U] 
                = vlSelf->sh4_top__DOT__core__DOT__sx_ent[0U];
            vlSelf->sh4_top__DOT__core__DOT__nx[1U] 
                = vlSelf->sh4_top__DOT__core__DOT__sx_ent[1U];
            vlSelf->sh4_top__DOT__core__DOT__nx[2U] 
                = vlSelf->sh4_top__DOT__core__DOT__sx_ent[2U];
            vlSelf->sh4_top__DOT__core__DOT__nx[3U] 
                = vlSelf->sh4_top__DOT__core__DOT__sx_ent[3U];
            vlSelf->sh4_top__DOT__core__DOT__nx[4U] 
                = vlSelf->sh4_top__DOT__core__DOT__sx_ent[4U];
            vlSelf->sh4_top__DOT__core__DOT__nx[5U] 
                = vlSelf->sh4_top__DOT__core__DOT__sx_ent[5U];
            vlSelf->sh4_top__DOT__core__DOT__nx[6U] 
                = vlSelf->sh4_top__DOT__core__DOT__sx_ent[6U];
            vlSelf->sh4_top__DOT__core__DOT__nx[7U] 
                = vlSelf->sh4_top__DOT__core__DOT__sx_ent[7U];
            vlSelf->sh4_top__DOT__core__DOT__nx[8U] 
                = vlSelf->sh4_top__DOT__core__DOT__sx_ent[8U];
        }
        vlSelf->sh4_top__DOT__core__DOT__nx_ok = (1U 
                                                  & (((IData)(vlSelf->sh4_top__DOT__core__DOT__iss) 
                                                      & (~ 
                                                         vlSelf->sh4_top__DOT__core__DOT__ib0[0U])) 
                                                     | (~ 
                                                        ((((IData)(vlSelf->sh4_top__DOT__core__DOT__iss) 
                                                           & vlSelf->sh4_top__DOT__core__DOT__ib0[0U]) 
                                                          | ((~ 
                                                              (vlSelf->sh4_top__DOT__core__DOT__ib0[8U] 
                                                               >> 1U)) 
                                                             & (IData)(vlSelf->sh4_top__DOT__core__DOT__dec_take))) 
                                                         | ((IData)(vlSelf->sh4_top__DOT__core__DOT__fe_redir) 
                                                            & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__k0)))))));
        vlSelf->sh4_top__DOT__core__DOT__rr_i_v = (
                                                   ((IData)(vlSelf->sh4_top__DOT__core__DOT__iss) 
                                                    & ((vlSelf->sh4_top__DOT__core__DOT__ib0[5U] 
                                                        >> 0xaU) 
                                                       & ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__ib0_ex)) 
                                                          & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                             >> 5U)))) 
                                                   & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__x_start)));
        if (vlSelf->sh4_top__DOT__core__DOT__x_start) {
            vlSelf->sh4_top__DOT__core__DOT__rr_i_v = 0U;
        }
        if (((((IData)(vlSelf->sh4_top__DOT__core__DOT__iss) 
               & (vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                  >> 0x15U)) & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ser_q)) 
             & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__ib0_ex)))) {
            vlSelf->sh4_top__DOT__core__DOT__fp_ser_act = 1U;
        } else if ((1U & (((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__fpu_busy)) 
                           & (~ ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                  >> 0x16U) & (vlSelf->sh4_top__DOT__core__DOT__e[3U] 
                                               >> 0xfU)))) 
                          & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__m_fplong))))) {
            vlSelf->sh4_top__DOT__core__DOT__fp_ser_act = 0U;
        }
        if ((4U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__st))) {
            if ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__st))) {
                __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__st = 0U;
            } else if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__st))) {
                __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__st = 0U;
            } else {
                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_ov = 1U;
                __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__st = 0U;
            }
        } else if ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__st))) {
            if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__st))) {
                if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__spec) {
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__res_o 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__res_r;
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__fl_o 
                        = (0x3fU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__fl_r));
                } else {
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__res_o 
                        = (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rp);
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__fl_o 
                        = (0x3fU & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rp 
                                            >> 0x20U)));
                }
                __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__st = 4U;
            } else {
                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem_nz 
                    = (0U != vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem);
                __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__st = 3U;
            }
        } else if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__st))) {
            __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__cnt 
                = (0x1fU & ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__cnt) 
                            - (IData)(1U)));
            if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sq) {
                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rad 
                    = (0xffffffffffffcULL & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rad 
                                             << 2U));
            }
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem 
                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem_n;
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__q 
                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__q_n;
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__root 
                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__root_n;
            if ((1U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__cnt))) {
                __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__st = 2U;
            }
        } else if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_v) {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sq 
                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_sqrt;
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rm_r 
                = (1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__rm));
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__s_q 
                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__s_r;
            if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_v) {
                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__res_r 
                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_res;
                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__fl_r 
                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_fl;
                __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__st = 3U;
            } else {
                __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__st = 1U;
                if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_sqrt) {
                    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__cnt = 0x1aU;
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem = 0U;
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rad 
                        = (0xfffffffffffffULL & ((0x800000U 
                                                  & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_a)
                                                  ? 
                                                 VL_SHIFTL_QQI(52,52,32, 
                                                               (0x800000ULL 
                                                                | (QData)((IData)(
                                                                                (0x7fffffU 
                                                                                & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_a)))), 0x1bU)
                                                  : 
                                                 VL_SHIFTL_QQI(52,52,32, 
                                                               (0x800000ULL 
                                                                | (QData)((IData)(
                                                                                (0x7fffffU 
                                                                                & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_a)))), 0x1cU)));
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ex_r 
                        = (0x1ffU & VL_SHIFTR_III(9,9,32, 
                                                  (0x1ffU 
                                                   & ((IData)(0x7fU) 
                                                      + 
                                                      (0xffU 
                                                       & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_a 
                                                          >> 0x17U)))), 1U));
                } else {
                    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__cnt = 0x1bU;
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem 
                        = (0x800000U | (0x7fffffU & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_a));
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ex_r 
                        = (0x3ffU & ((IData)(0x7fU) 
                                     + ((0xffU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_a 
                                                  >> 0x17U)) 
                                        - (0xffU & 
                                           (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_b 
                                            >> 0x17U)))));
                }
                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__q = 0U;
                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__root = 0U;
                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__dv 
                    = (0x800000U | (0x7fffffU & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_b));
            }
        }
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__cnt 
        = __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__cnt;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps1[0U] 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1
        [0U];
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps1[1U] 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1
        [1U];
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps1[2U] 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1
        [2U];
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps1[3U] 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1
        [3U];
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz1[0U] 
        = ((0U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
            [0U]) | (0U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                     [0U]));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz1[1U] 
        = ((0U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
            [1U]) | (0U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                     [1U]));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz1[2U] 
        = ((0U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
            [2U]) | (0U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                     [2U]));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz1[3U] 
        = ((0U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
            [3U]) | (0U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                     [3U]));
    vlSelf->sh4_top__DOT__dc__DOT__wf_head = vlSelf->sh4_top__DOT__dc__DOT__wf
        [vlSelf->sh4_top__DOT__dc__DOT__wf_r];
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d3 
        = (VL_LTS_III(10, 0x78U, (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dd))
            ? 0x78U : (0x7fU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dd)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__s9 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__s8;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg9 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lz9 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emax9 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emax8;
    sh4_top__DOT____VdfgTmp_h54e68e0f__0 = ((IData)(vlSelf->rd_valid) 
                                            & (IData)(vlSelf->sh4_top__DOT__rd_busy));
    vlSelf->wr_last = vlSelf->sh4_top__DOT__dc__DOT__o_last;
    vlSelf->wr_burst = vlSelf->sh4_top__DOT__dc__DOT__o_burst;
    vlSelf->wr_be = vlSelf->sh4_top__DOT__dc__DOT__o_be;
    vlSelf->wr_addr = vlSelf->sh4_top__DOT__dc__DOT__o_addr;
    vlSelf->wr_data = vlSelf->sh4_top__DOT__dc__DOT__o_data;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sl5 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sl5a;
    if ((1U & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)))) {
        if (((IData)(vlSelf->sh4_top__DOT__if_req) 
             & (IData)(vlSelf->sh4_top__DOT__if_ready))) {
            vlSelf->sh4_top__DOT__ic__DOT__a_addr = vlSelf->sh4_top__DOT__if_addr;
        }
    }
    vlSelf->sh4_top__DOT__ic__DOT__hit = ((vlSelf->sh4_top__DOT__ic__DOT__tag_q 
                                           >> 0x10U) 
                                          & ((0xffffU 
                                              & vlSelf->sh4_top__DOT__ic__DOT__tag_q) 
                                             == (0xffffU 
                                                 & (vlSelf->sh4_top__DOT__ic__DOT__a_addr 
                                                    >> 0xdU))));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl6a 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl5;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres6a 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres5;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp6a 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp5;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cz3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cz3a;
    vlSelf->sh4_top__DOT__core__DOT____VdfgTmp_h9987c21c__0 
        = ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__f_halt)) 
           & (0x10U >= (0x3fU & ((IData)(4U) + ((IData)(vlSelf->sh4_top__DOT__core__DOT__qc) 
                                                + ((IData)(vlSelf->sh4_top__DOT__core__DOT__f_infl) 
                                                   << 2U))))));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ex5 
        = (0x3ffU & (((IData)(1U) + (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__el5a)) 
                     - (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lz5a)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__zero5 
        = (0U == (((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d5a[0U] 
                    | vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d5a[1U]) 
                   | vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d5a[2U]) 
                  | vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d5a[3U]));
    VL_SHIFTL_WWI(101,101,7, __Vtemp_13, vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d5a, (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lz5a));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dn5[0U] 
        = __Vtemp_13[0U];
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dn5[1U] 
        = __Vtemp_13[1U];
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dn5[2U] 
        = __Vtemp_13[2U];
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dn5[3U] 
        = (0x1fU & __Vtemp_13[3U]);
    vlSelf->sh4_top__DOT__core__DOT__ack_d1 = vlSelf->irq_ack;
    vlSelf->sh4_top__DOT__ic__DOT__d_wa = ((0x3fcU 
                                            & (vlSelf->sh4_top__DOT__ic__DOT__a_addr 
                                               >> 3U)) 
                                           | (IData)(vlSelf->sh4_top__DOT__ic__DOT__beat));
    vlSelf->sh4_top__DOT__ic__DOT__tag_wd = (0x10000U 
                                             | (0xffffU 
                                                & (vlSelf->sh4_top__DOT__ic__DOT__a_addr 
                                                   >> 0xdU)));
    vlSelf->sh4_top__DOT__ic__DOT__tag_wa = (0xffU 
                                             & (vlSelf->sh4_top__DOT__ic__DOT__a_addr 
                                                >> 5U));
    if ((1U & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)))) {
        if (vlSelf->sh4_top__DOT__core__DOT__x_start) {
            vlSelf->sh4_top__DOT__core__DOT__x_offv 
                = ((IData)(vlSelf->sh4_top__DOT__core__DOT__take)
                    ? 0x100U : ((IData)(vlSelf->sh4_top__DOT__core__DOT__fpx_go)
                                 ? 0x100U : 0x600U));
        }
        vlSelf->sh4_top__DOT__core__DOT__rr_e_tgt = 
            ((IData)(vlSelf->sh4_top__DOT__core__DOT__br_taken)
              ? (vlSelf->sh4_top__DOT__core__DOT__opa2 
                 + vlSelf->sh4_top__DOT__core__DOT__opb2)
              : (((vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                   << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                             >> 0x1eU)) + ((0x100U 
                                            & vlSelf->sh4_top__DOT__core__DOT__e[0xaU])
                                            ? 4U : 2U)));
        vlSelf->sh4_top__DOT__core__DOT__rr_i_tgt = 
            ((vlSelf->sh4_top__DOT__core__DOT__ib0[3U] 
              << 1U) | (vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                        >> 0x1fU));
        vlSelf->sh4_top__DOT__ici_pulse = 0U;
        if (vlSelf->sh4_top__DOT__creg_we) {
            if ((0xff00001cU == ((vlSelf->sh4_top__DOT__core__DOT__m[3U] 
                                  << 0xdU) | (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                              >> 0x13U)))) {
                if ((0x40000000U & vlSelf->sh4_top__DOT__core__DOT__m[1U])) {
                    vlSelf->sh4_top__DOT__ici_pulse = 1U;
                }
            }
        }
        if (((IData)(vlSelf->sh4_top__DOT__if_req) 
             & (IData)(vlSelf->sh4_top__DOT__if_ready))) {
            vlSelf->sh4_top__DOT__ic__DOT__a_tag = 
                ((IData)(vlSelf->sh4_top__DOT__core__DOT__fe_fast)
                  ? (3U & (vlSelf->sh4_top__DOT__core__DOT__tgt_f 
                           >> 1U)) : (IData)(vlSelf->sh4_top__DOT__core__DOT__f_off));
        }
    } else {
        vlSelf->sh4_top__DOT__ici_pulse = 0U;
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__rm2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__rm1;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__m24 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__m24_6a;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__guard 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__guard6a;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sticky 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sticky6a;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__up 
        = (((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm6a)) 
            & (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__guard)) 
           & ((IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sticky) 
              | sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__m24));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__carry 
        = (1U & ((sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__m24 
                  + (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__up)) 
                 >> 0x18U));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__mr 
        = (0xffffffU & (sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__m24 
                        + (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__up)));
    if (sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__carry) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ex6 
            = (0x3ffU & ((IData)(1U) + (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ex6a)));
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__mr = 0x800000U;
    } else {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ex6 
            = (0x3ffU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ex6a));
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__fl6 = 0U;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__res6 = 0U;
    if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__zero6a) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__res6 = 0U;
    } else if (VL_GTES_III(32, 0U, VL_EXTENDS_II(32,10, (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ex6)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__res6 
            = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sl6a) 
               << 0x1fU);
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__fl6 
            = (3U | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__fl6));
    } else if (VL_LTES_III(32, 0xffU, VL_EXTENDS_II(32,10, (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ex6)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__res6 
            = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm6a)
                ? (0x7f7fffffU | ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sl6a) 
                                  << 0x1fU)) : (0x7f800000U 
                                                | ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sl6a) 
                                                   << 0x1fU)));
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__fl6 
            = (4U | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__fl6));
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__fl6 
            = (1U | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__fl6));
    } else {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__res6 
            = (((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sl6a) 
                << 0x1fU) | ((0x7f800000U & ((IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ex6) 
                                             << 0x17U)) 
                             | (0x7fffffU & sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__mr)));
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__fl6 
            = ((0x3eU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__fl6)) 
               | ((IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__guard) 
                  | (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sticky)));
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm5 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm5a;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm9 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm8;
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__prod_q[0U] 
        = vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__prod[0U];
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__prod_q[1U] 
        = vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__prod[1U];
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__prod_q[2U] 
        = vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__prod[2U];
    if (vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__v3) {
        if ((1U & (~ (((1U == (IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__k3)) 
                       | (2U == (IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__k3))) 
                      | (3U == (IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__k3)))))) {
            if ((0U != (IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__k3))) {
                vlSelf->sh4_top__DOT__core__DOT__mach 
                    = vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_h;
            }
        }
        if ((((1U == (IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__k3)) 
              | (2U == (IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__k3))) 
             | (3U == (IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__k3)))) {
            vlSelf->sh4_top__DOT__core__DOT__macl = vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_l;
        } else if ((0U != (IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__k3))) {
            vlSelf->sh4_top__DOT__core__DOT__macl = vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_l;
        }
    }
    if (((IData)(vlSelf->sh4_top__DOT__core__DOT__mul_start) 
         & (0x80U == (0xf0U & vlSelf->sh4_top__DOT__core__DOT__e[7U])))) {
        vlSelf->sh4_top__DOT__core__DOT__mach = 0U;
        vlSelf->sh4_top__DOT__core__DOT__macl = 0U;
    }
    if (((IData)(vlSelf->sh4_top__DOT__core__DOT__ok) 
         & (0xb80U == (0xf80U & vlSelf->sh4_top__DOT__core__DOT__m[0U])))) {
        vlSelf->sh4_top__DOT__core__DOT__mach = ((vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                                  << 0xdU) 
                                                 | (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                                    >> 0x13U));
    }
    if (((IData)(vlSelf->sh4_top__DOT__core__DOT__ok) 
         & (0xc00U == (0xf80U & vlSelf->sh4_top__DOT__core__DOT__m[0U])))) {
        vlSelf->sh4_top__DOT__core__DOT__macl = ((vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                                  << 0xdU) 
                                                 | (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                                    >> 0x13U));
    }
    sh4_top__DOT__dc__DOT__sq_k = ((2U == (IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_st))
                                    ? 0U : ((3U == (IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_st))
                                             ? 1U : 
                                            ((4U == (IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_st))
                                              ? 2U : 3U)));
    vlSelf->sh4_top__DOT__dc__DOT__sq_beat_addr = (0x1fffffffU 
                                                   & (vlSelf->sh4_top__DOT__dc__DOT__sq_dest 
                                                      + 
                                                      ((IData)(sh4_top__DOT__dc__DOT__sq_k) 
                                                       << 3U)));
    vlSelf->sh4_top__DOT__dc__DOT__sq_beat_data = (
                                                   ((QData)((IData)(
                                                                    vlSelf->sh4_top__DOT__dc__DOT__sq
                                                                    [
                                                                    (1U 
                                                                     | (((IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_sel) 
                                                                         << 3U) 
                                                                        | ((IData)(sh4_top__DOT__dc__DOT__sq_k) 
                                                                           << 1U)))])) 
                                                    << 0x20U) 
                                                   | (QData)((IData)(
                                                                     vlSelf->sh4_top__DOT__dc__DOT__sq
                                                                     [
                                                                     (((IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_sel) 
                                                                       << 3U) 
                                                                      | ((IData)(sh4_top__DOT__dc__DOT__sq_k) 
                                                                         << 1U))])));
    vlSelf->sh4_top__DOT__dc__DOT__p4 = (7U == (vlSelf->sh4_top__DOT__dr_addr 
                                                >> 0x1dU));
    vlSelf->sh4_top__DOT__dc__DOT__ea_q = vlSelf->sh4_top__DOT__dr_addr;
    vlSelf->sh4_top__DOT__dc__DOT__cacheable = ((vlSelf->sh4_top__DOT__dc__DOT__ccr 
                                                 & (5U 
                                                    != 
                                                    (vlSelf->sh4_top__DOT__dr_addr 
                                                     >> 0x1dU))) 
                                                & (7U 
                                                   != 
                                                   (vlSelf->sh4_top__DOT__dr_addr 
                                                    >> 0x1dU)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__cls1 
        = (((~ (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_a 
                >> 0x1fU)) & (0x7f800000U < (0x7fffffffU 
                                             & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_a)))
            ? 0U : (((~ (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_a 
                         >> 0x1fU)) & (0x4effffffU 
                                       < (0x7fffffffU 
                                          & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_a)))
                     ? 1U : (((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_a 
                               >> 0x1fU) & (0x4f000000U 
                                            < (0x7fffffffU 
                                               & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_a)))
                              ? 2U : ((0x7fU > (0xffU 
                                                & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_a 
                                                   >> 0x17U)))
                                       ? 3U : 4U))));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__a_zero2 
        = (0U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__a1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__tr3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__t_res;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__fs2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__fs1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lz2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc;
    __Vfunc_rnd_pack__118__rm = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__rm3;
    __Vfunc_rnd_pack__118__sticky = (0U != (0x7fU & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__sh3));
    __Vfunc_rnd_pack__118__guard = (1U & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__sh3 
                                          >> 7U));
    __Vfunc_rnd_pack__118__m24 = (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__sh3 
                                  >> 8U);
    __Vfunc_rnd_pack__118__ex = (0x3ffU & ((IData)(0x9eU) 
                                           - (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lz3)));
    __Vfunc_rnd_pack__118__s = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__fs3;
    __Vfunc_rnd_pack__118__up = (((~ (IData)(__Vfunc_rnd_pack__118__rm)) 
                                  & (IData)(__Vfunc_rnd_pack__118__guard)) 
                                 & ((IData)(__Vfunc_rnd_pack__118__sticky) 
                                    | __Vfunc_rnd_pack__118__m24));
    __Vfunc_rnd_pack__118__carry = (1U & ((__Vfunc_rnd_pack__118__m24 
                                           + (IData)(__Vfunc_rnd_pack__118__up)) 
                                          >> 0x18U));
    __Vfunc_rnd_pack__118__mr = (0xffffffU & (__Vfunc_rnd_pack__118__m24 
                                              + (IData)(__Vfunc_rnd_pack__118__up)));
    if (__Vfunc_rnd_pack__118__carry) {
        __Vfunc_rnd_pack__118__e6 = (0x3ffU & ((IData)(1U) 
                                               + (IData)(__Vfunc_rnd_pack__118__ex)));
        __Vfunc_rnd_pack__118__mr = 0x800000U;
    } else {
        __Vfunc_rnd_pack__118__e6 = (0x3ffU & (IData)(__Vfunc_rnd_pack__118__ex));
    }
    __Vfunc_rnd_pack__118__fl = 0U;
    __Vfunc_rnd_pack__118__res = 0U;
    if (VL_GTES_III(32, 0U, VL_EXTENDS_II(32,10, (IData)(__Vfunc_rnd_pack__118__e6)))) {
        __Vfunc_rnd_pack__118__res = ((IData)(__Vfunc_rnd_pack__118__s) 
                                      << 0x1fU);
        __Vfunc_rnd_pack__118__fl = (3U | (IData)(__Vfunc_rnd_pack__118__fl));
    } else if (VL_LTES_III(32, 0xffU, VL_EXTENDS_II(32,10, (IData)(__Vfunc_rnd_pack__118__e6)))) {
        __Vfunc_rnd_pack__118__res = ((IData)(__Vfunc_rnd_pack__118__rm)
                                       ? (0x7f7fffffU 
                                          | ((IData)(__Vfunc_rnd_pack__118__s) 
                                             << 0x1fU))
                                       : (0x7f800000U 
                                          | ((IData)(__Vfunc_rnd_pack__118__s) 
                                             << 0x1fU)));
        __Vfunc_rnd_pack__118__fl = (4U | (IData)(__Vfunc_rnd_pack__118__fl));
        __Vfunc_rnd_pack__118__fl = (1U | (IData)(__Vfunc_rnd_pack__118__fl));
    } else {
        __Vfunc_rnd_pack__118__res = (((IData)(__Vfunc_rnd_pack__118__s) 
                                       << 0x1fU) | 
                                      ((0x7f800000U 
                                        & ((IData)(__Vfunc_rnd_pack__118__e6) 
                                           << 0x17U)) 
                                       | (0x7fffffU 
                                          & __Vfunc_rnd_pack__118__mr)));
        __Vfunc_rnd_pack__118__fl = ((0x3eU & (IData)(__Vfunc_rnd_pack__118__fl)) 
                                     | ((IData)(__Vfunc_rnd_pack__118__guard) 
                                        | (IData)(__Vfunc_rnd_pack__118__sticky)));
    }
    __Vfunc_rnd_pack__118__Vfuncout = (((QData)((IData)(__Vfunc_rnd_pack__118__fl)) 
                                        << 0x20U) | (QData)((IData)(__Vfunc_rnd_pack__118__res)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__rp_f 
        = __Vfunc_rnd_pack__118__Vfuncout;
    if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__a_zero3) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__rp_f = 0ULL;
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__tfl3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__t_fl;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__fl3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__fl2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__v3 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__v2) 
           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v6a 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v5) 
           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__op3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__op2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__t3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__t2;
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__sq 
        = vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__s2;
    if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sq) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__trial 
            = (1U | (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__root 
                     << 2U));
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ge 
            = (((0xffffffcU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem 
                               << 2U)) | (3U & (IData)(
                                                       (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rad 
                                                        >> 0x32U)))) 
               >= vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__trial);
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__q_n 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__q;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem_n 
            = (0xfffffffU & ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ge)
                              ? (((0xffffffcU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem 
                                                 << 2U)) 
                                  | (3U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rad 
                                                   >> 0x32U)))) 
                                 - vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__trial)
                              : ((0xffffffcU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem 
                                                << 2U)) 
                                 | (3U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rad 
                                                  >> 0x32U))))));
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__root_n 
            = ((0x3fffffeU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__root 
                              << 1U)) | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ge));
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__m24 
            = (0xffffffU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__root 
                            >> 2U));
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__guard 
            = (1U & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__root 
                     >> 1U));
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sticky 
            = (1U & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__root 
                     | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem_nz)));
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ex_f 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ex_r;
    } else {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ge 
            = (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem 
               >= vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__dv);
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem_n 
            = (0xfffffffU & VL_SHIFTL_III(28,28,32, 
                                          ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ge)
                                            ? (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem 
                                               - vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__dv)
                                            : vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem), 1U));
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__root_n 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__root;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__trial = 0U;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__q_n 
            = ((0x7fffffeU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__q 
                              << 1U)) | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ge));
        if ((0x4000000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__q)) {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__m24 
                = (0xffffffU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__q 
                                >> 3U));
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__guard 
                = (1U & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__q 
                         >> 2U));
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sticky 
                = ((0U != (3U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__q)) 
                   | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem_nz));
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ex_f 
                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ex_r;
        } else {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__m24 
                = (0xffffffU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__q 
                                >> 2U));
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__guard 
                = (1U & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__q 
                         >> 1U));
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sticky 
                = (1U & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__q 
                         | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem_nz)));
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ex_f 
                = (0x3ffU & ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ex_r) 
                             - (IData)(1U)));
        }
    }
    __Vfunc_rnd_pack__117__rm = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rm_r;
    __Vfunc_rnd_pack__117__sticky = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sticky;
    __Vfunc_rnd_pack__117__guard = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__guard;
    __Vfunc_rnd_pack__117__m24 = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__m24;
    __Vfunc_rnd_pack__117__ex = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ex_f;
    __Vfunc_rnd_pack__117__s = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__s_q;
    __Vfunc_rnd_pack__117__up = (((~ (IData)(__Vfunc_rnd_pack__117__rm)) 
                                  & (IData)(__Vfunc_rnd_pack__117__guard)) 
                                 & ((IData)(__Vfunc_rnd_pack__117__sticky) 
                                    | __Vfunc_rnd_pack__117__m24));
    __Vfunc_rnd_pack__117__carry = (1U & ((__Vfunc_rnd_pack__117__m24 
                                           + (IData)(__Vfunc_rnd_pack__117__up)) 
                                          >> 0x18U));
    __Vfunc_rnd_pack__117__mr = (0xffffffU & (__Vfunc_rnd_pack__117__m24 
                                              + (IData)(__Vfunc_rnd_pack__117__up)));
    if (__Vfunc_rnd_pack__117__carry) {
        __Vfunc_rnd_pack__117__e6 = (0x3ffU & ((IData)(1U) 
                                               + (IData)(__Vfunc_rnd_pack__117__ex)));
        __Vfunc_rnd_pack__117__mr = 0x800000U;
    } else {
        __Vfunc_rnd_pack__117__e6 = (0x3ffU & (IData)(__Vfunc_rnd_pack__117__ex));
    }
    __Vfunc_rnd_pack__117__fl = 0U;
    __Vfunc_rnd_pack__117__res = 0U;
    if (VL_GTES_III(32, 0U, VL_EXTENDS_II(32,10, (IData)(__Vfunc_rnd_pack__117__e6)))) {
        __Vfunc_rnd_pack__117__res = ((IData)(__Vfunc_rnd_pack__117__s) 
                                      << 0x1fU);
        __Vfunc_rnd_pack__117__fl = (3U | (IData)(__Vfunc_rnd_pack__117__fl));
    } else if (VL_LTES_III(32, 0xffU, VL_EXTENDS_II(32,10, (IData)(__Vfunc_rnd_pack__117__e6)))) {
        __Vfunc_rnd_pack__117__res = ((IData)(__Vfunc_rnd_pack__117__rm)
                                       ? (0x7f7fffffU 
                                          | ((IData)(__Vfunc_rnd_pack__117__s) 
                                             << 0x1fU))
                                       : (0x7f800000U 
                                          | ((IData)(__Vfunc_rnd_pack__117__s) 
                                             << 0x1fU)));
        __Vfunc_rnd_pack__117__fl = (4U | (IData)(__Vfunc_rnd_pack__117__fl));
        __Vfunc_rnd_pack__117__fl = (1U | (IData)(__Vfunc_rnd_pack__117__fl));
    } else {
        __Vfunc_rnd_pack__117__res = (((IData)(__Vfunc_rnd_pack__117__s) 
                                       << 0x1fU) | 
                                      ((0x7f800000U 
                                        & ((IData)(__Vfunc_rnd_pack__117__e6) 
                                           << 0x17U)) 
                                       | (0x7fffffU 
                                          & __Vfunc_rnd_pack__117__mr)));
        __Vfunc_rnd_pack__117__fl = ((0x3eU & (IData)(__Vfunc_rnd_pack__117__fl)) 
                                     | ((IData)(__Vfunc_rnd_pack__117__guard) 
                                        | (IData)(__Vfunc_rnd_pack__117__sticky)));
    }
    __Vfunc_rnd_pack__117__Vfuncout = (((QData)((IData)(__Vfunc_rnd_pack__117__fl)) 
                                        << 0x20U) | (QData)((IData)(__Vfunc_rnd_pack__117__res)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rp 
        = __Vfunc_rnd_pack__117__Vfuncout;
    if ((((0U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__st)) 
          & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_v)) 
         & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_v))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__spec = 1U;
    } else if (((0U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__st)) 
                & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_v))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__spec = 0U;
    }
    vlSelf->sh4_top__DOT__i_rd_valid = ((IData)(sh4_top__DOT____VdfgTmp_h54e68e0f__0) 
                                        & (IData)(vlSelf->sh4_top__DOT__rd_own_i));
    vlSelf->sh4_top__DOT__d_rd_valid = ((~ (IData)(vlSelf->sh4_top__DOT__rd_own_i)) 
                                        & (IData)(sh4_top__DOT____VdfgTmp_h54e68e0f__0));
    if (vlSelf->sh4_top__DOT__core__DOT__rst_any) {
        vlSelf->sh4_top__DOT__dc__DOT__o_v = 0U;
    } else if (vlSelf->sh4_top__DOT__dc__DOT__load_o) {
        vlSelf->sh4_top__DOT__dc__DOT__o_v = vlSelf->sh4_top__DOT__dc__DOT__c_v;
    }
    vlSelf->sh4_top__DOT__dc__DOT__c_v = ((2U <= (IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_st)) 
                                          || ((0U != (IData)(vlSelf->sh4_top__DOT__dc__DOT__wf_n)) 
                                              & ((0U 
                                                  == (IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_st)) 
                                                 | (1U 
                                                    == (IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_st)))));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__t_fl = 0U;
    if ((1U & (~ ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__cls2) 
                  >> 2U)))) {
        if ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__cls2))) {
            if ((1U & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__cls2)))) {
                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__t_fl 
                    = (0x10U | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__t_fl));
            }
        } else {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__t_fl 
                = (0x10U | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__t_fl));
        }
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__st 
        = __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__st;
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sum7 
                       >> 0x35U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__s8 = 1U;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
            = (0x3fffffffffffffULL & (- vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sum7));
    } else {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__s8 = 0U;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
            = (0x3fffffffffffffULL & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sum7);
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emax8 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emax7;
    vlSelf->sh4_top__DOT__ic__DOT__d_we = 0U;
    vlSelf->sh4_top__DOT__ic__DOT__tag_we = 0U;
    if ((((2U == (IData)(vlSelf->sh4_top__DOT__ic__DOT__st)) 
          & (IData)(vlSelf->sh4_top__DOT__ic__DOT__a_fill)) 
         & (IData)(vlSelf->sh4_top__DOT__i_rd_valid))) {
        vlSelf->sh4_top__DOT__ic__DOT__d_we = 1U;
        if (vlSelf->rd_last) {
            vlSelf->sh4_top__DOT__ic__DOT__tag_we = 1U;
        }
    }
    if ((5U == (IData)(vlSelf->sh4_top__DOT__ic__DOT__st))) {
        vlSelf->sh4_top__DOT__ic__DOT__tag_wd = 0U;
        vlSelf->sh4_top__DOT__ic__DOT__tag_wa = vlSelf->sh4_top__DOT__ic__DOT__inv_cnt;
        vlSelf->sh4_top__DOT__ic__DOT__tag_we = 1U;
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sl5a 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sl4b;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl5 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl5a;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres5 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres5a;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp5 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp5a;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cz3a 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cz2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__el5a 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__el4b;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lz5a 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lz;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d5a[0U] 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d4b[0U];
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d5a[1U] 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d4b[1U];
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d5a[2U] 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d4b[2U];
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d5a[3U] 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d4b[3U];
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__rm1 
        = (1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__rm));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm5a 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm4b;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm8 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm7;
    VL_EXTENDS_WQ(66,33, __Vtemp_16, vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__a1);
    __Vtemp_17[0U] = __Vtemp_16[0U];
    __Vtemp_17[1U] = __Vtemp_16[1U];
    __Vtemp_17[2U] = (3U & __Vtemp_16[2U]);
    VL_EXTENDS_WQ(66,33, __Vtemp_19, vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__b1);
    __Vtemp_20[0U] = __Vtemp_19[0U];
    __Vtemp_20[1U] = __Vtemp_19[1U];
    __Vtemp_20[2U] = (3U & __Vtemp_19[2U]);
    VL_MULS_WWW(66, __Vtemp_21, __Vtemp_17, __Vtemp_20);
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__prod[0U] 
        = __Vtemp_21[0U];
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__prod[1U] 
        = __Vtemp_21[1U];
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__prod[2U] 
        = (3U & __Vtemp_21[2U]);
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__v3 
        = ((1U & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any))) 
           && (IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__vq));
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__k3 
        = vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__kq;
    vlSelf->wr_req = vlSelf->sh4_top__DOT__dc__DOT__o_v;
    vlSelf->sh4_top__DOT__dc__DOT__load_o = (1U & (
                                                   (~ (IData)(vlSelf->sh4_top__DOT__dc__DOT__o_v)) 
                                                   | (IData)(vlSelf->wr_ready)));
    vlSelf->sh4_top__DOT__dc__DOT__conflict = ((IData)(vlSelf->sh4_top__DOT__dc__DOT__lst_v) 
                                               & ((IData)(vlSelf->sh4_top__DOT__dc__DOT__lst_line)
                                                   ? 
                                                  ((0xffffffU 
                                                    & (vlSelf->sh4_top__DOT__dc__DOT__lst_a 
                                                       >> 5U)) 
                                                   == 
                                                   (0xffffffU 
                                                    & (vlSelf->sh4_top__DOT__dc__DOT__ea_q 
                                                       >> 5U)))
                                                   : 
                                                  ((0x7ffffffU 
                                                    & (vlSelf->sh4_top__DOT__dc__DOT__lst_a 
                                                       >> 2U)) 
                                                   == 
                                                   (0x7ffffffU 
                                                    & (vlSelf->sh4_top__DOT__dc__DOT__ea_q 
                                                       >> 2U)))));
    vlSelf->sh4_top__DOT__dc__DOT____VdfgTmp_h3a196246__0 
        = ((IData)(vlSelf->sh4_top__DOT__dc__DOT__ub_v) 
           & (vlSelf->sh4_top__DOT__dc__DOT__ub_a[0U] 
              == (0x7ffffffU & (vlSelf->sh4_top__DOT__dc__DOT__ea_q 
                                >> 2U))));
    vlSelf->sh4_top__DOT__dc__DOT__tag_hit = (((IData)(vlSelf->sh4_top__DOT__dc__DOT__tag_q) 
                                               >> 0xfU) 
                                              & ((0x7fffU 
                                                  & (IData)(vlSelf->sh4_top__DOT__dc__DOT__tag_q)) 
                                                 == 
                                                 (0x7fffU 
                                                  & (vlSelf->sh4_top__DOT__dc__DOT__ea_q 
                                                     >> 0xeU))));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__a1 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_a;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__t_res 
        = ((4U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__cls2))
            ? ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__fs2)
                ? ((IData)(1U) + (~ vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mi2))
                : vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mi2)
            : ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__cls2))
                ? ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__cls2))
                    ? 0U : 0x80000000U) : ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__cls2))
                                            ? 0x7fffffffU
                                            : 0x80000000U)));
    if ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_a 
         >> 0x1fU)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__fs1 = 1U;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1 
            = ((IData)(1U) + (~ vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_a));
    } else {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__fs1 = 0U;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_a;
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__fl2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__fl1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__v2 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__v1) 
           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v5 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v5a) 
           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)));
    if (vlSelf->sh4_top__DOT__core__DOT__rst_any) {
        vlSelf->sh4_top__DOT__dc__DOT__qacr1 = 0U;
        vlSelf->sh4_top__DOT__dc__DOT__qacr0 = 0U;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ser_q = 0U;
        vlSelf->sh4_top__DOT__core__DOT__ib0[0U] = 
            Vsh4_top__ConstPool__CONST_h8599945e_0[0U];
        vlSelf->sh4_top__DOT__core__DOT__ib0[1U] = 
            Vsh4_top__ConstPool__CONST_h8599945e_0[1U];
        vlSelf->sh4_top__DOT__core__DOT__ib0[2U] = 
            Vsh4_top__ConstPool__CONST_h8599945e_0[2U];
        vlSelf->sh4_top__DOT__core__DOT__ib0[3U] = 
            Vsh4_top__ConstPool__CONST_h8599945e_0[3U];
        vlSelf->sh4_top__DOT__core__DOT__ib0[4U] = 
            Vsh4_top__ConstPool__CONST_h8599945e_0[4U];
        vlSelf->sh4_top__DOT__core__DOT__ib0[5U] = 
            Vsh4_top__ConstPool__CONST_h8599945e_0[5U];
        vlSelf->sh4_top__DOT__core__DOT__ib0[6U] = 
            Vsh4_top__ConstPool__CONST_h8599945e_0[6U];
        vlSelf->sh4_top__DOT__core__DOT__ib0[7U] = 
            Vsh4_top__ConstPool__CONST_h8599945e_0[7U];
        vlSelf->sh4_top__DOT__core__DOT__ib0[8U] = 
            Vsh4_top__ConstPool__CONST_h8599945e_0[8U];
    } else {
        if (vlSelf->sh4_top__DOT__creg_we) {
            if ((0xff00003cU == ((vlSelf->sh4_top__DOT__core__DOT__m[3U] 
                                  << 0xdU) | (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                              >> 0x13U)))) {
                vlSelf->sh4_top__DOT__dc__DOT__qacr1 
                    = ((vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                        << 0xdU) | (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                    >> 0x13U));
            }
            if ((0xff000038U == ((vlSelf->sh4_top__DOT__core__DOT__m[3U] 
                                  << 0xdU) | (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                              >> 0x13U)))) {
                vlSelf->sh4_top__DOT__dc__DOT__qacr0 
                    = ((vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                        << 0xdU) | (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                    >> 0x13U));
            }
        }
        if (vlSelf->sh4_top__DOT__core__DOT__fpscr_wr) {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ser_q 
                = (1U & ((0U != (0x7c000000U & vlSelf->sh4_top__DOT__core__DOT__m[1U])) 
                         | (~ (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                               >> 5U))));
        }
        vlSelf->sh4_top__DOT__core__DOT__ib0[0U] = 
            vlSelf->sh4_top__DOT__core__DOT__ib0_n[0U];
        vlSelf->sh4_top__DOT__core__DOT__ib0[1U] = 
            vlSelf->sh4_top__DOT__core__DOT__ib0_n[1U];
        vlSelf->sh4_top__DOT__core__DOT__ib0[2U] = 
            vlSelf->sh4_top__DOT__core__DOT__ib0_n[2U];
        vlSelf->sh4_top__DOT__core__DOT__ib0[3U] = 
            vlSelf->sh4_top__DOT__core__DOT__ib0_n[3U];
        vlSelf->sh4_top__DOT__core__DOT__ib0[4U] = 
            vlSelf->sh4_top__DOT__core__DOT__ib0_n[4U];
        vlSelf->sh4_top__DOT__core__DOT__ib0[5U] = 
            vlSelf->sh4_top__DOT__core__DOT__ib0_n[5U];
        vlSelf->sh4_top__DOT__core__DOT__ib0[6U] = 
            vlSelf->sh4_top__DOT__core__DOT__ib0_n[6U];
        vlSelf->sh4_top__DOT__core__DOT__ib0[7U] = 
            vlSelf->sh4_top__DOT__core__DOT__ib0_n[7U];
        vlSelf->sh4_top__DOT__core__DOT__ib0[8U] = 
            vlSelf->sh4_top__DOT__core__DOT__ib0_n[8U];
    }
    __Vfunc_fp_ri__44__fvn = (3U & (vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                                    >> 4U));
    __Vfunc_fp_ri__44__fm = (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                                      >> 6U));
    __Vfunc_fp_ri__44__fn = (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                                      >> 0xbU));
    __Vfunc_fp_ri__44__is_vec = (1U & (vlSelf->sh4_top__DOT__core__DOT__ib0[6U] 
                                       >> 0xcU));
    __Vfunc_fp_ri__44__is_dbl = (1U & (vlSelf->sh4_top__DOT__core__DOT__ib0[6U] 
                                       >> 0xbU));
    __Vfunc_fp_ri__44__is_st = (1U & (vlSelf->sh4_top__DOT__core__DOT__ib0[6U] 
                                      >> 0xaU));
    __Vfunc_fp_ri__44__r0 = __Vfunc_fp_ri__44__fn;
    __Vfunc_fp_ri__44__r1 = __Vfunc_fp_ri__44__fm;
    __Vfunc_fp_ri__44__r2 = 0U;
    __Vfunc_fp_ri__44__r3 = 0U;
    if (__Vfunc_fp_ri__44__is_st) {
        __Vfunc_fp_ri__44__r0 = __Vfunc_fp_ri__44__fm;
    }
    if (__Vfunc_fp_ri__44__is_dbl) {
        __Vfunc_fp_ri__44__r0 = (0x1eU & (IData)(__Vfunc_fp_ri__44__fn));
        __Vfunc_fp_ri__44__r2 = (0x1eU & (IData)(__Vfunc_fp_ri__44__fm));
        __Vfunc_fp_ri__44__r1 = (1U | (0x1eU & (IData)(__Vfunc_fp_ri__44__fn)));
        __Vfunc_fp_ri__44__r3 = (1U | (0x1eU & (IData)(__Vfunc_fp_ri__44__fm)));
    }
    if (__Vfunc_fp_ri__44__is_vec) {
        __Vfunc_fp_ri__44__r0 = ((IData)(__Vfunc_fp_ri__44__fvn) 
                                 << 2U);
        __Vfunc_fp_ri__44__r1 = (1U | ((IData)(__Vfunc_fp_ri__44__fvn) 
                                       << 2U));
        __Vfunc_fp_ri__44__r2 = (2U | ((IData)(__Vfunc_fp_ri__44__fvn) 
                                       << 2U));
        __Vfunc_fp_ri__44__r3 = (3U | ((IData)(__Vfunc_fp_ri__44__fvn) 
                                       << 2U));
    }
    __Vfunc_fp_ri__44__Vfuncout = (((IData)(__Vfunc_fp_ri__44__r3) 
                                    << 0xfU) | (((IData)(__Vfunc_fp_ri__44__r2) 
                                                 << 0xaU) 
                                                | (((IData)(__Vfunc_fp_ri__44__r1) 
                                                    << 5U) 
                                                   | (IData)(__Vfunc_fp_ri__44__r0))));
    vlSelf->sh4_top__DOT__core__DOT____Vcellinp__g_fpu__DOT__fpu__i_ri 
        = __Vfunc_fp_ri__44__Vfuncout;
    __Vfunc_adder_ctl__46__op = (0x3fU & ((vlSelf->sh4_top__DOT__core__DOT__ib0[4U] 
                                           << 1U) | 
                                          (vlSelf->sh4_top__DOT__core__DOT__ib0[3U] 
                                           >> 0x1fU)));
    __Vfunc_adder_ctl__46__Vfuncout = ((0x20U & (IData)(__Vfunc_adder_ctl__46__op))
                                        ? 0U : ((0x10U 
                                                 & (IData)(__Vfunc_adder_ctl__46__op))
                                                 ? 
                                                ((8U 
                                                  & (IData)(__Vfunc_adder_ctl__46__op))
                                                  ? 
                                                 ((4U 
                                                   & (IData)(__Vfunc_adder_ctl__46__op))
                                                   ? 0U
                                                   : 
                                                  ((2U 
                                                    & (IData)(__Vfunc_adder_ctl__46__op))
                                                    ? 0U
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_adder_ctl__46__op))
                                                     ? 0U
                                                     : 8U)))
                                                  : 
                                                 ((4U 
                                                   & (IData)(__Vfunc_adder_ctl__46__op))
                                                   ? 
                                                  ((2U 
                                                    & (IData)(__Vfunc_adder_ctl__46__op))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_adder_ctl__46__op))
                                                     ? 4U
                                                     : 0U)
                                                    : 0U)
                                                   : 0U))
                                                 : 
                                                ((8U 
                                                  & (IData)(__Vfunc_adder_ctl__46__op))
                                                  ? 
                                                 ((4U 
                                                   & (IData)(__Vfunc_adder_ctl__46__op))
                                                   ? 0U
                                                   : 
                                                  ((2U 
                                                    & (IData)(__Vfunc_adder_ctl__46__op))
                                                    ? 0U
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_adder_ctl__46__op))
                                                     ? 0U
                                                     : 0x33U)))
                                                  : 
                                                 ((4U 
                                                   & (IData)(__Vfunc_adder_ctl__46__op))
                                                   ? 
                                                  ((2U 
                                                    & (IData)(__Vfunc_adder_ctl__46__op))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_adder_ctl__46__op))
                                                     ? 0x31U
                                                     : 0x21U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_adder_ctl__46__op))
                                                     ? 0x23U
                                                     : 0x21U))
                                                   : 
                                                  ((2U 
                                                    & (IData)(__Vfunc_adder_ctl__46__op))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_adder_ctl__46__op))
                                                     ? 0U
                                                     : 2U)
                                                    : 0U)))));
    vlSelf->sh4_top__DOT__core__DOT____VdfgExtracted_h778379f7__0 
        = __Vfunc_adder_ctl__46__Vfuncout;
    if (vlSelf->sh4_top__DOT__core__DOT__rst_any) {
        vlSelf->sh4_top__DOT__core__DOT__f_off = 0U;
        vlSelf->sh4_top__DOT__dc__DOT__ccr = 0U;
    } else {
        if ((1U & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__x_start)))) {
            if (vlSelf->sh4_top__DOT__core__DOT__fe_redir) {
                vlSelf->sh4_top__DOT__core__DOT__f_off 
                    = (((IData)(vlSelf->sh4_top__DOT__core__DOT__fe_fast) 
                        & (IData)(vlSelf->sh4_top__DOT__if_ready))
                        ? 0U : (3U & (vlSelf->sh4_top__DOT__core__DOT__tgt_f 
                                      >> 1U)));
            } else if (((IData)(vlSelf->sh4_top__DOT__if_req) 
                        & (IData)(vlSelf->sh4_top__DOT__if_ready))) {
                vlSelf->sh4_top__DOT__core__DOT__f_off = 0U;
            }
        }
        if (vlSelf->sh4_top__DOT__creg_we) {
            if ((0xff00001cU == ((vlSelf->sh4_top__DOT__core__DOT__m[3U] 
                                  << 0xdU) | (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                              >> 0x13U)))) {
                vlSelf->sh4_top__DOT__dc__DOT__ccr 
                    = (0xb3a7U & ((vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                   << 0xdU) | (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                               >> 0x13U)));
            }
        }
    }
    vlSelf->sh4_top__DOT__core__DOT____VdfgExtracted_h7b9ce107__0 
        = ((((5U == (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                              >> 0x10U))) | (6U == 
                                             (0x1fU 
                                              & (vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                                                 >> 0x10U)))) 
            << 7U) | ((0x40U & (vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                                >> 0x10U)) | (((IData)(
                                                       (0U 
                                                        != 
                                                        (0x200002U 
                                                         & vlSelf->sh4_top__DOT__core__DOT__ib0[1U]))) 
                                               << 5U) 
                                              | ((0x10U 
                                                  & (vlSelf->sh4_top__DOT__core__DOT__ib0[4U] 
                                                     >> 3U)) 
                                                 | ((8U 
                                                     & (vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                                        >> 0x17U)) 
                                                    | (((0U 
                                                         != 
                                                         (0xfU 
                                                          & (vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                                             >> 5U))) 
                                                        << 2U) 
                                                       | (((IData)(
                                                                   (0x540U 
                                                                    == 
                                                                    (0x5e0U 
                                                                     & vlSelf->sh4_top__DOT__core__DOT__ib0[5U]))) 
                                                           << 1U) 
                                                          | ([&]() {
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__u[0U] 
                                            = ((vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                                                << 1U) 
                                               | (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                  >> 0x1fU));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__u[1U] 
                                            = ((vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                                << 1U) 
                                               | (vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                                                  >> 0x1fU));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__u[2U] 
                                            = ((vlSelf->sh4_top__DOT__core__DOT__ib0[3U] 
                                                << 1U) 
                                               | (vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                                  >> 0x1fU));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__u[3U] 
                                            = ((vlSelf->sh4_top__DOT__core__DOT__ib0[4U] 
                                                << 1U) 
                                               | (vlSelf->sh4_top__DOT__core__DOT__ib0[3U] 
                                                  >> 0x1fU));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__u[4U] 
                                            = (0xffffffU 
                                               & ((vlSelf->sh4_top__DOT__core__DOT__ib0[5U] 
                                                   << 1U) 
                                                  | (vlSelf->sh4_top__DOT__core__DOT__ib0[4U] 
                                                     >> 0x1fU)));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__Vfuncout 
                                            = (1U & 
                                               (((IData)(
                                                         ((0U 
                                                           != 
                                                           (0x16U 
                                                            & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__u[1U])) 
                                                          | ((0x800U 
                                                              == 
                                                              (0xf800U 
                                                               & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__u[1U])) 
                                                             | (0xa80U 
                                                                == 
                                                                (0xbc0U 
                                                                 & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__u[4U]))))) 
                                                 | (IData)(
                                                           (0xb800U 
                                                            == 
                                                            (0xf800U 
                                                             & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__u[1U])))) 
                                                | ((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__u[0U] 
                                                    >> 0x17U) 
                                                   & ((0x16U 
                                                       == 
                                                       (0x1fU 
                                                        & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__u[0U] 
                                                           >> 0x11U))) 
                                                      | (0x17U 
                                                         == 
                                                         (0x1fU 
                                                          & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__u[0U] 
                                                             >> 0x11U)))))));
                                    }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__Vfuncout)))))))));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__op2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__op1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__t2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__t1;
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__s2 
        = vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__s1;
    vlSelf->sh4_top__DOT__if_ready = ((~ (IData)(vlSelf->sh4_top__DOT__ic__DOT__a_v)) 
                                      & (0U == (IData)(vlSelf->sh4_top__DOT__ic__DOT__st)));
    vlSelf->sh4_top__DOT__dc__DOT__take = ((IData)(vlSelf->sh4_top__DOT__dc__DOT__c_v) 
                                           & (IData)(vlSelf->sh4_top__DOT__dc__DOT__load_o));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x36U;
    if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x35U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 1U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x34U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 2U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x33U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 3U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x32U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 4U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x31U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 5U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x30U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 6U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x2fU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 7U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x2eU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 8U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x2dU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 9U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x2cU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0xaU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x2bU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0xbU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x2aU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0xcU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x29U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0xdU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x28U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0xeU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x27U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0xfU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x26U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x10U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x25U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x11U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x24U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x12U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x23U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x13U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x22U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x14U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x21U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x15U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x20U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x16U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x1fU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x17U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x1eU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x18U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x1dU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x19U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x1cU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x1aU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x1bU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x1bU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x1aU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x1cU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x19U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x1dU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x18U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x1eU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x17U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x1fU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x16U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x20U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x15U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x21U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x14U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x22U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x13U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x23U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x12U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x24U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x11U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x25U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x10U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x26U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0xfU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x27U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0xeU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x28U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0xdU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x29U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0xcU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x2aU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0xbU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x2bU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0xaU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x2cU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 9U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x2dU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 8U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x2eU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 7U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x2fU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 6U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x30U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 5U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x31U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 4U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x32U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 3U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x33U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 2U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x34U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 1U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x35U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0U;
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emax7 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emax6;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sl4b 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sl4;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl5a 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl4b;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres5a 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres4b;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp5a 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp4b;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cz2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cz1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__el4b 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__el4;
    VL_SUB_W(4, __Vtemp_25, vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ll4, vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ss4);
    VL_ADD_W(4, __Vtemp_26, vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ll4, vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ss4);
    if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__eff4) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d4b[0U] 
            = __Vtemp_25[0U];
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d4b[1U] 
            = __Vtemp_25[1U];
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d4b[2U] 
            = __Vtemp_25[2U];
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d4b[3U] 
            = (0x1fU & __Vtemp_25[3U]);
    } else {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d4b[0U] 
            = __Vtemp_26[0U];
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d4b[1U] 
            = __Vtemp_26[1U];
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d4b[2U] 
            = __Vtemp_26[2U];
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d4b[3U] 
            = (0x1fU & __Vtemp_26[3U]);
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm4b 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm4;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm7 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm6;
    if ((0x80U & vlSelf->sh4_top__DOT__core__DOT__e[7U])) {
        vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__b1 
            = (((QData)((IData)((vlSelf->sh4_top__DOT__core__DOT__opb2 
                                 >> 0x1fU))) << 0x20U) 
               | (QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__opb2)));
        vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__a1 
            = (((QData)((IData)((vlSelf->sh4_top__DOT__core__DOT__opa2 
                                 >> 0x1fU))) << 0x20U) 
               | (QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__opa2)));
    } else if ((0x40U & vlSelf->sh4_top__DOT__core__DOT__e[7U])) {
        if ((0x20U & vlSelf->sh4_top__DOT__core__DOT__e[7U])) {
            if ((0x10U & vlSelf->sh4_top__DOT__core__DOT__e[7U])) {
                vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__b1 
                    = (((QData)((IData)((vlSelf->sh4_top__DOT__core__DOT__opb2 
                                         >> 0x1fU))) 
                        << 0x20U) | (QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__opb2)));
                vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__a1 
                    = (((QData)((IData)((vlSelf->sh4_top__DOT__core__DOT__opa2 
                                         >> 0x1fU))) 
                        << 0x20U) | (QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__opa2)));
            } else {
                vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__b1 
                    = (((QData)((IData)((0x1ffffU & 
                                         (- (IData)(
                                                    (1U 
                                                     & (vlSelf->sh4_top__DOT__core__DOT__opb2 
                                                        >> 0xfU))))))) 
                        << 0x10U) | (QData)((IData)(
                                                    (0xffffU 
                                                     & vlSelf->sh4_top__DOT__core__DOT__opb2))));
                vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__a1 
                    = (((QData)((IData)((0x1ffffU & 
                                         (- (IData)(
                                                    (1U 
                                                     & (vlSelf->sh4_top__DOT__core__DOT__opa2 
                                                        >> 0xfU))))))) 
                        << 0x10U) | (QData)((IData)(
                                                    (0xffffU 
                                                     & vlSelf->sh4_top__DOT__core__DOT__opa2))));
            }
        } else if ((0x10U & vlSelf->sh4_top__DOT__core__DOT__e[7U])) {
            vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__b1 
                = (QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__opb2));
            vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__a1 
                = (QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__opa2));
        } else {
            vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__b1 
                = (((QData)((IData)((vlSelf->sh4_top__DOT__core__DOT__opb2 
                                     >> 0x1fU))) << 0x20U) 
                   | (QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__opb2)));
            vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__a1 
                = (((QData)((IData)((vlSelf->sh4_top__DOT__core__DOT__opa2 
                                     >> 0x1fU))) << 0x20U) 
                   | (QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__opa2)));
        }
    } else if ((0x20U & vlSelf->sh4_top__DOT__core__DOT__e[7U])) {
        if ((0x10U & vlSelf->sh4_top__DOT__core__DOT__e[7U])) {
            vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__b1 
                = (QData)((IData)((0xffffU & vlSelf->sh4_top__DOT__core__DOT__opb2)));
            vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__a1 
                = (QData)((IData)((0xffffU & vlSelf->sh4_top__DOT__core__DOT__opa2)));
        } else {
            vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__b1 
                = (((QData)((IData)((0x1ffffU & (- (IData)(
                                                           (1U 
                                                            & (vlSelf->sh4_top__DOT__core__DOT__opb2 
                                                               >> 0xfU))))))) 
                    << 0x10U) | (QData)((IData)((0xffffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__opb2))));
            vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__a1 
                = (((QData)((IData)((0x1ffffU & (- (IData)(
                                                           (1U 
                                                            & (vlSelf->sh4_top__DOT__core__DOT__opa2 
                                                               >> 0xfU))))))) 
                    << 0x10U) | (QData)((IData)((0xffffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__opa2))));
        }
    } else {
        vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__b1 
            = (((QData)((IData)((vlSelf->sh4_top__DOT__core__DOT__opb2 
                                 >> 0x1fU))) << 0x20U) 
               | (QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__opb2)));
        vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__a1 
            = (((QData)((IData)((vlSelf->sh4_top__DOT__core__DOT__opa2 
                                 >> 0x1fU))) << 0x20U) 
               | (QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__opa2)));
    }
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__vq 
        = ((1U & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any))) 
           && (IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__v2));
    sh4_top__DOT__core__DOT__mulu__DOT__p64 = vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__p64_r;
    sh4_top__DOT__core__DOT__mulu__DOT__sum = vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__sum_r;
    sh4_top__DOT__core__DOT__mulu__DOT__sum48[0U] = 
        vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__sum48_r[0U];
    sh4_top__DOT__core__DOT__mulu__DOT__sum48[1U] = 
        vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__sum48_r[1U];
    sh4_top__DOT__core__DOT__mulu__DOT__sum48[2U] = 
        vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__sum48_r[2U];
    sh4_top__DOT__core__DOT__mulu__DOT__w_ext = vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__w_ext_r;
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_h 
        = vlSelf->sh4_top__DOT__core__DOT__mach;
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_l 
        = vlSelf->sh4_top__DOT__core__DOT__macl;
    sh4_top__DOT__core__DOT__mulu__DOT__w_sum = (IData)(sh4_top__DOT__core__DOT__mulu__DOT__w_ext);
    if ((1U & (~ ((IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__k3) 
                  >> 3U)))) {
        if ((4U & (IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__k3))) {
            if ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__k3))) {
                if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__k3))) {
                    if (vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__s3) {
                        __Vtemp_28[0U] = 0xffffffffU;
                        __Vtemp_28[1U] = 0x7fffU;
                        __Vtemp_28[2U] = 0U;
                        if (VL_LTS_IWW(65, __Vtemp_28, sh4_top__DOT__core__DOT__mulu__DOT__sum48)) {
                            vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_h 
                                = (0x7fffU | (0xffff0000U 
                                              & vlSelf->sh4_top__DOT__core__DOT__mach));
                            vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_l = 0xffffffffU;
                        } else {
                            __Vtemp_29[0U] = 0U;
                            __Vtemp_29[1U] = 0xffff8000U;
                            __Vtemp_29[2U] = 1U;
                            if (VL_GTS_IWW(65, __Vtemp_29, sh4_top__DOT__core__DOT__mulu__DOT__sum48)) {
                                vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_h 
                                    = (0x8000U | (0xffff0000U 
                                                  & vlSelf->sh4_top__DOT__core__DOT__mach));
                                vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_l = 0U;
                            } else {
                                vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_h 
                                    = ((0xffff0000U 
                                        & vlSelf->sh4_top__DOT__core__DOT__mach) 
                                       | (0xffffU & 
                                          sh4_top__DOT__core__DOT__mulu__DOT__sum48[1U]));
                                vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_l 
                                    = sh4_top__DOT__core__DOT__mulu__DOT__sum48[0U];
                            }
                        }
                    } else {
                        vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_h 
                            = (IData)((sh4_top__DOT__core__DOT__mulu__DOT__sum 
                                       >> 0x20U));
                        vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_l 
                            = (IData)(sh4_top__DOT__core__DOT__mulu__DOT__sum);
                    }
                } else if (vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__s3) {
                    if (((1U & (IData)((sh4_top__DOT__core__DOT__mulu__DOT__w_ext 
                                        >> 0x20U))) 
                         != (1U & (IData)((sh4_top__DOT__core__DOT__mulu__DOT__w_ext 
                                           >> 0x1fU))))) {
                        vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_l 
                            = ((1U & (IData)((sh4_top__DOT__core__DOT__mulu__DOT__w_ext 
                                              >> 0x20U)))
                                ? 0x80000000U : 0x7fffffffU);
                        vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_h 
                            = (1U | (0xfffffffeU & vlSelf->sh4_top__DOT__core__DOT__mach));
                    } else {
                        vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_l 
                            = sh4_top__DOT__core__DOT__mulu__DOT__w_sum;
                    }
                } else {
                    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_h 
                        = (IData)((sh4_top__DOT__core__DOT__mulu__DOT__sum 
                                   >> 0x20U));
                    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_l 
                        = (IData)(sh4_top__DOT__core__DOT__mulu__DOT__sum);
                }
            } else {
                vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_h 
                    = (IData)((sh4_top__DOT__core__DOT__mulu__DOT__p64 
                               >> 0x20U));
                vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_l 
                    = (IData)(sh4_top__DOT__core__DOT__mulu__DOT__p64);
            }
        } else if ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__k3))) {
            vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_l 
                = (IData)(sh4_top__DOT__core__DOT__mulu__DOT__p64);
        } else if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__k3))) {
            vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_l 
                = (IData)(sh4_top__DOT__core__DOT__mulu__DOT__p64);
        }
    }
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__kq 
        = vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__k2;
    vlSelf->sh4_top__DOT__dc__DOT__pop = ((2U > (IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_st)) 
                                          & (IData)(vlSelf->sh4_top__DOT__dc__DOT__take));
    vlSelf->sh4_top__DOT__ic__DOT__a_cacheable = ((vlSelf->sh4_top__DOT__dc__DOT__ccr 
                                                   >> 8U) 
                                                  & ((5U 
                                                      != 
                                                      (vlSelf->sh4_top__DOT__ic__DOT__a_addr 
                                                       >> 0x1dU)) 
                                                     & (7U 
                                                        != 
                                                        (vlSelf->sh4_top__DOT__ic__DOT__a_addr 
                                                         >> 0x1dU))));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x20U;
    if ((1U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x1fU;
    }
    if ((2U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x1eU;
    }
    if ((4U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x1dU;
    }
    if ((8U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x1cU;
    }
    if ((0x10U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x1bU;
    }
    if ((0x20U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x1aU;
    }
    if ((0x40U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x19U;
    }
    if ((0x80U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x18U;
    }
    if ((0x100U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x17U;
    }
    if ((0x200U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x16U;
    }
    if ((0x400U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x15U;
    }
    if ((0x800U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x14U;
    }
    if ((0x1000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x13U;
    }
    if ((0x2000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x12U;
    }
    if ((0x4000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x11U;
    }
    if ((0x8000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x10U;
    }
    if ((0x10000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0xfU;
    }
    if ((0x20000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0xeU;
    }
    if ((0x40000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0xdU;
    }
    if ((0x80000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0xcU;
    }
    if ((0x100000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0xbU;
    }
    if ((0x200000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0xaU;
    }
    if ((0x400000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 9U;
    }
    if ((0x800000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 8U;
    }
    if ((0x1000000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 7U;
    }
    if ((0x2000000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 6U;
    }
    if ((0x4000000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 5U;
    }
    if ((0x8000000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 4U;
    }
    if ((0x10000000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 3U;
    }
    if ((0x20000000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 2U;
    }
    if ((0x40000000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 1U;
    }
    if ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1 
         >> 0x1fU)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0U;
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__fl1 = 0U;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__fl1 
        = ((0x2fU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__fl1)) 
           | (((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__a_snan) 
               | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__b_snan)) 
              << 4U));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__v1 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_v) 
           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v5a 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v4b) 
           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__op1 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_op;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__t1 
        = (((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_op))
             ? (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__gt)
             : (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__eq)) 
           & (~ ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__a_nan) 
                 | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__b_nan))));
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__s1 
        = vlSelf->sh4_top__DOT__core__DOT__sr_s;
    vlSelf->sh4_top__DOT__if_rdata = vlSelf->sh4_top__DOT__ic__DOT__data_q;
    vlSelf->sh4_top__DOT__if_rvalid = 0U;
    if (((((0U == (IData)(vlSelf->sh4_top__DOT__ic__DOT__st)) 
           & (IData)(vlSelf->sh4_top__DOT__ic__DOT__a_v)) 
          & (IData)(vlSelf->sh4_top__DOT__ic__DOT__a_cacheable)) 
         & (IData)(vlSelf->sh4_top__DOT__ic__DOT__hit))) {
        vlSelf->sh4_top__DOT__if_rvalid = 1U;
    }
    if ((4U == (IData)(vlSelf->sh4_top__DOT__ic__DOT__st))) {
        vlSelf->sh4_top__DOT__if_rdata = ((IData)(vlSelf->sh4_top__DOT__ic__DOT__a_cacheable)
                                           ? vlSelf->sh4_top__DOT__ic__DOT__data_q
                                           : vlSelf->sh4_top__DOT__ic__DOT__ubuf);
        vlSelf->sh4_top__DOT__if_rvalid = 1U;
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emax6 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emax5;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sl4 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sl3b;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl4b 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl4;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres4b 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres4;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp4b 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp4;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cz1 
        = (0U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kc));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__el4 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__el3b;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lz = 0x65U;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x64U, sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__unnamedblk1__DOT__i)) {
        if (((0x64U >= (0x7fU & sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__unnamedblk1__DOT__i)) 
             && (1U & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d4b[
                       (3U & (sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__unnamedblk1__DOT__i 
                              >> 5U))] >> (0x1fU & sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__unnamedblk1__DOT__i))))) {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lz 
                = (0x7fU & ((IData)(0x64U) - sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__unnamedblk1__DOT__i));
        }
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__unnamedblk1__DOT__i 
            = ((IData)(1U) + sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__unnamedblk1__DOT__i);
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ss4[0U] 
        = ((0xfffffffeU & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ssh[0U]) 
           | (1U & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ssh[0U] 
                    | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__stk))));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ss4[1U] 
        = ((1U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ssh[1U]) 
           | (0xfffffffeU & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ssh[1U]));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ss4[2U] 
        = ((1U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ssh[2U]) 
           | (0xfffffffeU & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ssh[2U]));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ss4[3U] 
        = ((1U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ssh[3U]) 
           | (0xeU & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ssh[3U]));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__eff4 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__eff3b;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ll4[0U] = 0U;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ll4[1U] 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__l3b) 
           << 0x14U);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ll4[2U] 
        = (((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__l3b) 
            >> 0xcU) | ((IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__l3b 
                                 >> 0x20U)) << 0x14U));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ll4[3U] 
        = ((IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__l3b 
                    >> 0x20U)) >> 0xcU);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm4 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm3b;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm6 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm5;
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__v2 
        = ((1U & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any))) 
           && (IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__v1));
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__k2 
        = vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__k1;
    vlSelf->sh4_top__DOT__core__DOT__hw[0U] = (0xffffU 
                                               & ((IData)(vlSelf->big_endian)
                                                   ? 
                                                  ([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__x 
                        = (0xffffU & (IData)(vlSelf->sh4_top__DOT__if_rdata));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__Vfuncout 
                        = ((0xff00U & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__x) 
                                       << 8U)) | (0xffU 
                                                  & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__x) 
                                                     >> 8U)));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__Vfuncout))
                                                   : (IData)(vlSelf->sh4_top__DOT__if_rdata)));
    vlSelf->sh4_top__DOT__core__DOT__hw[1U] = (0xffffU 
                                               & ((IData)(vlSelf->big_endian)
                                                   ? 
                                                  ([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__x 
                        = (0xffffU & (IData)((vlSelf->sh4_top__DOT__if_rdata 
                                              >> 0x10U)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__Vfuncout 
                        = ((0xff00U & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__x) 
                                       << 8U)) | (0xffU 
                                                  & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__x) 
                                                     >> 8U)));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__Vfuncout))
                                                   : (IData)(
                                                             (vlSelf->sh4_top__DOT__if_rdata 
                                                              >> 0x10U))));
    vlSelf->sh4_top__DOT__core__DOT__hw[2U] = (0xffffU 
                                               & ((IData)(vlSelf->big_endian)
                                                   ? 
                                                  ([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__x 
                        = (0xffffU & (IData)((vlSelf->sh4_top__DOT__if_rdata 
                                              >> 0x20U)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__Vfuncout 
                        = ((0xff00U & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__x) 
                                       << 8U)) | (0xffU 
                                                  & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__x) 
                                                     >> 8U)));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__Vfuncout))
                                                   : (IData)(
                                                             (vlSelf->sh4_top__DOT__if_rdata 
                                                              >> 0x20U))));
    vlSelf->sh4_top__DOT__core__DOT__hw[3U] = (0xffffU 
                                               & ((IData)(vlSelf->big_endian)
                                                   ? 
                                                  ([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__x 
                        = (0xffffU & (IData)((vlSelf->sh4_top__DOT__if_rdata 
                                              >> 0x30U)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__Vfuncout 
                        = ((0xff00U & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__x) 
                                       << 8U)) | (0xffU 
                                                  & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__x) 
                                                     >> 8U)));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__Vfuncout))
                                                   : (IData)(
                                                             (vlSelf->sh4_top__DOT__if_rdata 
                                                              >> 0x30U))));
    if (vlSelf->sh4_top__DOT__core__DOT__rst_any) {
        vlSelf->sh4_top__DOT__core__DOT__sr_md = 1U;
        vlSelf->sh4_top__DOT__core__DOT__sr_rb = 1U;
        __Vdly__sh4_top__DOT__core__DOT__sr_bl = 1U;
        vlSelf->sh4_top__DOT__core__DOT__sr_fd = 0U;
        vlSelf->sh4_top__DOT__core__DOT__sr_imask = 0xfU;
        vlSelf->sh4_top__DOT__core__DOT__sr_m = 0U;
        vlSelf->sh4_top__DOT__core__DOT__sr_q = 0U;
        vlSelf->sh4_top__DOT__core__DOT__sr_s = 0U;
        vlSelf->sh4_top__DOT__core__DOT__sr_t = 0U;
        vlSelf->sh4_top__DOT__core__DOT__vbr = 0U;
        vlSelf->sh4_top__DOT__core__DOT__reg_expevt 
            = ((IData)(vlSelf->rst_n) ? 0x20U : 0U);
        __Vdly__sh4_top__DOT__core__DOT__sleep_q = 0U;
    } else {
        if (vlSelf->sh4_top__DOT__core__DOT__miss) {
            vlSelf->sh4_top__DOT__core__DOT__rp_pc 
                = ((0x400U & vlSelf->sh4_top__DOT__core__DOT__m[4U])
                    ? (((vlSelf->sh4_top__DOT__core__DOT__m[5U] 
                         << 0x15U) | (vlSelf->sh4_top__DOT__core__DOT__m[4U] 
                                      >> 0xbU)) - (IData)(2U))
                    : ((vlSelf->sh4_top__DOT__core__DOT__m[5U] 
                        << 0x15U) | (vlSelf->sh4_top__DOT__core__DOT__m[4U] 
                                     >> 0xbU)));
        }
        if (vlSelf->sh4_top__DOT__core__DOT__ok) {
            if ((0x10000U & vlSelf->sh4_top__DOT__core__DOT__m[0U])) {
                vlSelf->sh4_top__DOT__core__DOT__sr_t 
                    = (1U & (vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                             >> 0xfU));
            }
            if ((4U & vlSelf->sh4_top__DOT__core__DOT__m[0U])) {
                __Vdly__sh4_top__DOT__core__DOT__sleep_q = 1U;
            }
            if ((1U & ((vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                        >> 0x12U) & (vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                                     >> 0x1cU)))) {
                if ((1U & (~ (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                              >> 0x1aU)))) {
                    if ((1U & (~ (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                  >> 0x19U)))) {
                        if ((0x1000000U & vlSelf->sh4_top__DOT__core__DOT__m[2U])) {
                            if ((1U & (~ (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                          >> 0x17U)))) {
                                if ((0x400000U & vlSelf->sh4_top__DOT__core__DOT__m[2U])) {
                                    if ((1U & (~ (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                                  >> 0x15U)))) {
                                        vlSelf->sh4_top__DOT__core__DOT__reg_intevt 
                                            = ((vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                                << 0xdU) 
                                               | (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                                  >> 0x13U));
                                    }
                                } else if ((0x200000U 
                                            & vlSelf->sh4_top__DOT__core__DOT__m[2U])) {
                                    vlSelf->sh4_top__DOT__core__DOT__reg_expevt 
                                        = ((vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                            << 0xdU) 
                                           | (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                              >> 0x13U));
                                } else {
                                    vlSelf->sh4_top__DOT__core__DOT__reg_tra 
                                        = ((vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                            << 0xdU) 
                                           | (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                              >> 0x13U));
                                }
                            }
                        } else if ((1U & (~ (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                             >> 0x17U)))) {
                            if ((0x400000U & vlSelf->sh4_top__DOT__core__DOT__m[2U])) {
                                if ((0x200000U & vlSelf->sh4_top__DOT__core__DOT__m[2U])) {
                                    vlSelf->sh4_top__DOT__core__DOT__reg_tea 
                                        = ((vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                            << 0xdU) 
                                           | (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                              >> 0x13U));
                                }
                            }
                        }
                    }
                }
            }
            if ((0x4000U & vlSelf->sh4_top__DOT__core__DOT__m[0U])) {
                vlSelf->sh4_top__DOT__core__DOT__sr_m 
                    = (1U & (vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                             >> 0xdU));
                vlSelf->sh4_top__DOT__core__DOT__sr_q 
                    = (1U & (vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                             >> 0xcU));
            }
            if ((8U & vlSelf->sh4_top__DOT__core__DOT__m[0U])) {
                vlSelf->sh4_top__DOT__core__DOT__sr_s = 0U;
            }
            if ((0x10U & vlSelf->sh4_top__DOT__core__DOT__m[0U])) {
                vlSelf->sh4_top__DOT__core__DOT__sr_s = 1U;
            }
            if ((0x40U & vlSelf->sh4_top__DOT__core__DOT__m[0U])) {
                vlSelf->sh4_top__DOT__core__DOT__pr_r 
                    = ((IData)(4U) + ((vlSelf->sh4_top__DOT__core__DOT__m[5U] 
                                       << 0x15U) | 
                                      (vlSelf->sh4_top__DOT__core__DOT__m[4U] 
                                       >> 0xbU)));
            }
            if ((0x20U & vlSelf->sh4_top__DOT__core__DOT__m[0U])) {
                vlSelf->sh4_top__DOT__core__DOT__sr_md 
                    = (1U & (vlSelf->sh4_top__DOT__core__DOT__ssr 
                             >> 0x1eU));
                vlSelf->sh4_top__DOT__core__DOT__sr_rb 
                    = (1U & (vlSelf->sh4_top__DOT__core__DOT__ssr 
                             >> 0x1dU));
                __Vdly__sh4_top__DOT__core__DOT__sr_bl 
                    = (1U & (vlSelf->sh4_top__DOT__core__DOT__ssr 
                             >> 0x1cU));
                vlSelf->sh4_top__DOT__core__DOT__sr_fd 
                    = (1U & (vlSelf->sh4_top__DOT__core__DOT__ssr 
                             >> 0xfU));
                vlSelf->sh4_top__DOT__core__DOT__sr_m 
                    = (1U & (vlSelf->sh4_top__DOT__core__DOT__ssr 
                             >> 9U));
                vlSelf->sh4_top__DOT__core__DOT__sr_q 
                    = (1U & (vlSelf->sh4_top__DOT__core__DOT__ssr 
                             >> 8U));
                vlSelf->sh4_top__DOT__core__DOT__sr_imask 
                    = (0xfU & (vlSelf->sh4_top__DOT__core__DOT__ssr 
                               >> 4U));
                vlSelf->sh4_top__DOT__core__DOT__sr_s 
                    = (1U & (vlSelf->sh4_top__DOT__core__DOT__ssr 
                             >> 1U));
                vlSelf->sh4_top__DOT__core__DOT__sr_t 
                    = (1U & vlSelf->sh4_top__DOT__core__DOT__ssr);
            }
            if ((0x800U & vlSelf->sh4_top__DOT__core__DOT__m[0U])) {
                if ((0x400U & vlSelf->sh4_top__DOT__core__DOT__m[0U])) {
                    if ((1U & (~ (vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                                  >> 9U)))) {
                        if ((1U & (~ (vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                                      >> 8U)))) {
                            if ((0x80U & vlSelf->sh4_top__DOT__core__DOT__m[0U])) {
                                vlSelf->sh4_top__DOT__core__DOT__pr_r 
                                    = ((vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                        << 0xdU) | 
                                       (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                        >> 0x13U));
                            }
                        }
                    }
                } else if ((0x200U & vlSelf->sh4_top__DOT__core__DOT__m[0U])) {
                    if ((0x100U & vlSelf->sh4_top__DOT__core__DOT__m[0U])) {
                        if ((1U & (~ (vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                                      >> 7U)))) {
                            vlSelf->sh4_top__DOT__core__DOT__dbr 
                                = ((vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                    << 0xdU) | (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                                >> 0x13U));
                        }
                    } else if ((1U & (~ (vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                                         >> 7U)))) {
                        vlSelf->sh4_top__DOT__core__DOT__spc 
                            = ((vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                << 0xdU) | (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                            >> 0x13U));
                    }
                } else if ((0x100U & vlSelf->sh4_top__DOT__core__DOT__m[0U])) {
                    if ((0x80U & vlSelf->sh4_top__DOT__core__DOT__m[0U])) {
                        vlSelf->sh4_top__DOT__core__DOT__ssr 
                            = ((vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                << 0xdU) | (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                            >> 0x13U));
                    } else {
                        vlSelf->sh4_top__DOT__core__DOT__vbr 
                            = ((vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                << 0xdU) | (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                            >> 0x13U));
                    }
                } else if ((0x80U & vlSelf->sh4_top__DOT__core__DOT__m[0U])) {
                    vlSelf->sh4_top__DOT__core__DOT__gbr 
                        = ((vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                            << 0xdU) | (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                        >> 0x13U));
                } else {
                    vlSelf->sh4_top__DOT__core__DOT__sr_md 
                        = (1U & (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                 >> 0x11U));
                    vlSelf->sh4_top__DOT__core__DOT__sr_rb 
                        = (1U & (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                 >> 0x10U));
                    __Vdly__sh4_top__DOT__core__DOT__sr_bl 
                        = (1U & (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                 >> 0xfU));
                    vlSelf->sh4_top__DOT__core__DOT__sr_fd 
                        = (1U & (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                 >> 2U));
                    vlSelf->sh4_top__DOT__core__DOT__sr_m 
                        = (1U & (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                 >> 0x1cU));
                    vlSelf->sh4_top__DOT__core__DOT__sr_q 
                        = (1U & (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                 >> 0x1bU));
                    vlSelf->sh4_top__DOT__core__DOT__sr_imask 
                        = (0xfU & (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                   >> 0x17U));
                    vlSelf->sh4_top__DOT__core__DOT__sr_s 
                        = (1U & (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                 >> 0x14U));
                    vlSelf->sh4_top__DOT__core__DOT__sr_t 
                        = (1U & (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                 >> 0x13U));
                }
            }
        }
        if (vlSelf->sh4_top__DOT__core__DOT__fpu_t_we) {
            vlSelf->sh4_top__DOT__core__DOT__sr_t = vlSelf->sh4_top__DOT__core__DOT__fpu_t_val;
        }
        if (vlSelf->sh4_top__DOT__core__DOT__x_start) {
            if (vlSelf->sh4_top__DOT__core__DOT__take) {
                __Vdly__sh4_top__DOT__core__DOT__x_kind 
                    = ((IData)(vlSelf->sh4_top__DOT__core__DOT__sr_bl)
                        ? 2U : 0U);
                if ((0x8000000U & vlSelf->sh4_top__DOT__core__DOT__m[3U])) {
                    __Vdly__sh4_top__DOT__core__DOT__x_code = 0x160U;
                    __Vdly__sh4_top__DOT__core__DOT__x_spcv 
                        = ((IData)(2U) + ((vlSelf->sh4_top__DOT__core__DOT__m[5U] 
                                           << 0x15U) 
                                          | (vlSelf->sh4_top__DOT__core__DOT__m[4U] 
                                             >> 0xbU)));
                } else {
                    __Vdly__sh4_top__DOT__core__DOT__x_code 
                        = (0xfffU & ((vlSelf->sh4_top__DOT__core__DOT__m[4U] 
                                      << 4U) | (vlSelf->sh4_top__DOT__core__DOT__m[3U] 
                                                >> 0x1cU)));
                    __Vdly__sh4_top__DOT__core__DOT__x_spcv 
                        = ((0x400U & vlSelf->sh4_top__DOT__core__DOT__m[4U])
                            ? (((vlSelf->sh4_top__DOT__core__DOT__m[5U] 
                                 << 0x15U) | (vlSelf->sh4_top__DOT__core__DOT__m[4U] 
                                              >> 0xbU)) 
                               - (IData)(2U)) : ((vlSelf->sh4_top__DOT__core__DOT__m[5U] 
                                                  << 0x15U) 
                                                 | (vlSelf->sh4_top__DOT__core__DOT__m[4U] 
                                                    >> 0xbU)));
                }
                __Vdly__sh4_top__DOT__core__DOT__x_is_trapa 
                    = (1U & (vlSelf->sh4_top__DOT__core__DOT__m[3U] 
                             >> 0x1bU));
                __Vdly__sh4_top__DOT__core__DOT__x_tra 
                    = (0xffU & (vlSelf->sh4_top__DOT__core__DOT__m[3U] 
                                >> 0x13U));
                __Vdly__sh4_top__DOT__core__DOT__x_has_tea 
                    = ((~ (vlSelf->sh4_top__DOT__core__DOT__m[3U] 
                           >> 0x1bU)) & ((0xe0U == 
                                          (0xfffU & 
                                           ((vlSelf->sh4_top__DOT__core__DOT__m[4U] 
                                             << 4U) 
                                            | (vlSelf->sh4_top__DOT__core__DOT__m[3U] 
                                               >> 0x1cU)))) 
                                         | (0x100U 
                                            == (0xfffU 
                                                & ((vlSelf->sh4_top__DOT__core__DOT__m[4U] 
                                                    << 4U) 
                                                   | (vlSelf->sh4_top__DOT__core__DOT__m[3U] 
                                                      >> 0x1cU))))));
                __Vdly__sh4_top__DOT__core__DOT__x_teav 
                    = ((vlSelf->sh4_top__DOT__core__DOT__m[3U] 
                        << 0xdU) | (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                    >> 0x13U));
                vlSelf->sh4_top__DOT__core__DOT__x_is_nmi = 0U;
            } else if (vlSelf->sh4_top__DOT__core__DOT__fpx_go) {
                __Vdly__sh4_top__DOT__core__DOT__x_kind 
                    = ((IData)(vlSelf->sh4_top__DOT__core__DOT__sr_bl)
                        ? 2U : 0U);
                __Vdly__sh4_top__DOT__core__DOT__x_code = 0x120U;
                __Vdly__sh4_top__DOT__core__DOT__x_is_trapa = 0U;
                __Vdly__sh4_top__DOT__core__DOT__x_tra = 0U;
                __Vdly__sh4_top__DOT__core__DOT__x_has_tea = 0U;
                __Vdly__sh4_top__DOT__core__DOT__x_teav = 0U;
                vlSelf->sh4_top__DOT__core__DOT__x_is_nmi = 0U;
                __Vdly__sh4_top__DOT__core__DOT__x_spcv 
                    = ((IData)(vlSelf->sh4_top__DOT__core__DOT__fp_isds)
                        ? (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_pc 
                           - (IData)(2U)) : vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_pc);
            } else {
                __Vdly__sh4_top__DOT__core__DOT__x_kind = 1U;
                if (((IData)(vlSelf->sh4_top__DOT__core__DOT__nmi_in) 
                     & (((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__sr_bl)) 
                         | (IData)(vlSelf->sh4_top__DOT__core__DOT__nmi_bl_en_r)) 
                        | (IData)(vlSelf->sh4_top__DOT__core__DOT__sleep_q)))) {
                    vlSelf->sh4_top__DOT__core__DOT__x_is_nmi = 1U;
                    __Vdly__sh4_top__DOT__core__DOT__x_spcv 
                        = vlSelf->dbg_pc;
                    __Vdly__sh4_top__DOT__core__DOT__x_has_tea = 0U;
                    __Vdly__sh4_top__DOT__core__DOT__x_is_trapa = 0U;
                    __Vdly__sh4_top__DOT__core__DOT__x_tra = 0U;
                    __Vdly__sh4_top__DOT__core__DOT__x_teav = 0U;
                    __Vdly__sh4_top__DOT__core__DOT__x_code = 0x1c0U;
                } else {
                    vlSelf->sh4_top__DOT__core__DOT__x_is_nmi = 0U;
                    __Vdly__sh4_top__DOT__core__DOT__x_spcv 
                        = vlSelf->dbg_pc;
                    __Vdly__sh4_top__DOT__core__DOT__x_has_tea = 0U;
                    __Vdly__sh4_top__DOT__core__DOT__x_is_trapa = 0U;
                    __Vdly__sh4_top__DOT__core__DOT__x_tra = 0U;
                    __Vdly__sh4_top__DOT__core__DOT__x_teav = 0U;
                    __Vdly__sh4_top__DOT__core__DOT__x_code 
                        = vlSelf->sh4_top__DOT__core__DOT__irq_code_r;
                }
            }
            __Vdly__sh4_top__DOT__core__DOT__sleep_q = 0U;
        }
        if ((1U == (IData)(vlSelf->sh4_top__DOT__core__DOT__x_cnt))) {
            if (((0U == (IData)(vlSelf->sh4_top__DOT__core__DOT__x_kind)) 
                 || (1U == (IData)(vlSelf->sh4_top__DOT__core__DOT__x_kind)))) {
                vlSelf->sh4_top__DOT__core__DOT__spc 
                    = vlSelf->sh4_top__DOT__core__DOT__x_spcv;
                vlSelf->sh4_top__DOT__core__DOT__ssr 
                    = vlSelf->sh4_top__DOT__core__DOT__sr_val;
                vlSelf->sh4_top__DOT__core__DOT__sgr 
                    = ((0x800000U & vlSelf->sh4_top__DOT__core__DOT__rf__DOT__lvt)
                        ? vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1
                       [0x17U] : vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0
                       [0x17U]);
                if ((0U == (IData)(vlSelf->sh4_top__DOT__core__DOT__x_kind))) {
                    vlSelf->sh4_top__DOT__core__DOT__reg_expevt 
                        = vlSelf->sh4_top__DOT__core__DOT__x_code;
                } else {
                    vlSelf->sh4_top__DOT__core__DOT__reg_intevt 
                        = vlSelf->sh4_top__DOT__core__DOT__x_code;
                }
                if (vlSelf->sh4_top__DOT__core__DOT__x_has_tea) {
                    vlSelf->sh4_top__DOT__core__DOT__reg_tea 
                        = vlSelf->sh4_top__DOT__core__DOT__x_teav;
                }
                if (vlSelf->sh4_top__DOT__core__DOT__x_is_trapa) {
                    vlSelf->sh4_top__DOT__core__DOT__reg_tra 
                        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__x_tra) 
                           << 2U);
                }
                vlSelf->sh4_top__DOT__core__DOT__sr_md = 1U;
                vlSelf->sh4_top__DOT__core__DOT__sr_rb = 1U;
                __Vdly__sh4_top__DOT__core__DOT__sr_bl = 1U;
            } else {
                vlSelf->sh4_top__DOT__core__DOT__reg_expevt = 0x20U;
                vlSelf->sh4_top__DOT__core__DOT__sr_md = 1U;
                vlSelf->sh4_top__DOT__core__DOT__sr_rb = 1U;
                __Vdly__sh4_top__DOT__core__DOT__sr_bl = 1U;
                vlSelf->sh4_top__DOT__core__DOT__sr_fd = 0U;
                vlSelf->sh4_top__DOT__core__DOT__sr_imask = 0xfU;
                vlSelf->sh4_top__DOT__core__DOT__vbr = 0U;
            }
        }
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__w_p0 
                       >> 0x26U)))) {
        vlSelf->sh4_top__DOT__core__DOT__rf__DOT__lvt 
            = ((~ ((IData)(1U) << (0x1fU & (IData)(
                                                   (vlSelf->sh4_top__DOT__core__DOT__w_p0 
                                                    >> 0x20U))))) 
               & vlSelf->sh4_top__DOT__core__DOT__rf__DOT__lvt);
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__w_p1 
                       >> 0x26U)))) {
        vlSelf->sh4_top__DOT__core__DOT__rf__DOT__lvt 
            = (vlSelf->sh4_top__DOT__core__DOT__rf__DOT__lvt 
               | (0xffffffffULL & ((IData)(1U) << (0x1fU 
                                                   & (IData)(
                                                             (vlSelf->sh4_top__DOT__core__DOT__w_p1 
                                                              >> 0x20U))))));
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v4b 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v4) 
           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s100[0U] = 0U;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s100[1U] 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s3b) 
           << 0x14U);
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s100[2U] 
        = (((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s3b) 
            >> 0xcU) | ((IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s3b 
                                 >> 0x20U)) << 0x14U));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s100[3U] 
        = ((IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s3b 
                    >> 0x20U)) >> 0xcU);
    VL_SHIFTR_WWI(100,100,7, __Vtemp_36, sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s100, (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d3b));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ssh[0U] 
        = __Vtemp_36[0U];
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ssh[1U] 
        = __Vtemp_36[1U];
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ssh[2U] 
        = __Vtemp_36[2U];
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ssh[3U] 
        = (0xfU & __Vtemp_36[3U]);
    __Vtemp_38[0U] = 0xffffffffU;
    __Vtemp_38[1U] = 0xffffffffU;
    __Vtemp_38[2U] = 0xffffffffU;
    __Vtemp_38[3U] = 0xfU;
    VL_SHIFTL_WWI(100,100,7, __Vtemp_39, __Vtemp_38, (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d3b));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lost_mask[0U] 
        = (~ __Vtemp_39[0U]);
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lost_mask[1U] 
        = (~ __Vtemp_39[1U]);
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lost_mask[2U] 
        = (~ __Vtemp_39[2U]);
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lost_mask[3U] 
        = (0xfU & (~ __Vtemp_39[3U]));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__stk 
        = (0U != ((((sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s100[0U] 
                     & sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lost_mask[0U]) 
                    | (sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s100[1U] 
                       & sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lost_mask[1U])) 
                   | (sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s100[2U] 
                      & sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lost_mask[2U])) 
                  | (sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s100[3U] 
                     & sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lost_mask[3U])));
    vlSelf->sh4_top__DOT__core__DOT__x_code = __Vdly__sh4_top__DOT__core__DOT__x_code;
    vlSelf->sh4_top__DOT__core__DOT__x_is_trapa = __Vdly__sh4_top__DOT__core__DOT__x_is_trapa;
    vlSelf->sh4_top__DOT__core__DOT__x_tra = __Vdly__sh4_top__DOT__core__DOT__x_tra;
    vlSelf->sh4_top__DOT__core__DOT__x_spcv = __Vdly__sh4_top__DOT__core__DOT__x_spcv;
    vlSelf->sh4_top__DOT__core__DOT__x_has_tea = __Vdly__sh4_top__DOT__core__DOT__x_has_tea;
    vlSelf->sh4_top__DOT__core__DOT__x_teav = __Vdly__sh4_top__DOT__core__DOT__x_teav;
    if (__Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1__v0) {
        vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1[__Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1__v0] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1__v0;
    }
    if (__Vdlyvset__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0__v0) {
        vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0[__Vdlyvdim0__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0__v0] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0__v0;
    }
    vlSelf->dbg_pc = ((2U & vlSelf->sh4_top__DOT__core__DOT__ib0[8U])
                       ? ((vlSelf->sh4_top__DOT__core__DOT__ib0[8U] 
                           << 0x1fU) | (vlSelf->sh4_top__DOT__core__DOT__ib0[7U] 
                                        >> 1U)) : ((IData)(vlSelf->sh4_top__DOT__core__DOT__dq_v)
                                                    ? vlSelf->sh4_top__DOT__core__DOT__dq_pc
                                                    : vlSelf->sh4_top__DOT__core__DOT__fpc));
    vlSelf->sh4_top__DOT__core__DOT__sr_bl = __Vdly__sh4_top__DOT__core__DOT__sr_bl;
    vlSelf->sh4_top__DOT__core__DOT__sleep_q = __Vdly__sh4_top__DOT__core__DOT__sleep_q;
    vlSelf->sh4_top__DOT__core__DOT__x_kind = __Vdly__sh4_top__DOT__core__DOT__x_kind;
    vlSelf->sh4_top__DOT__core__DOT__x_cnt = __Vdly__sh4_top__DOT__core__DOT__x_cnt;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emax5 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emax4;
    if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sw3) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sl3b 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s_c3;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__el3b 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ec3;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__l3b 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cn3;
    } else {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sl3b 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s_p3;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__el3b 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ep3;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__l3b 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pn3;
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl4 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl3b;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres4 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres3b;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp4 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp3b;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__eff3b 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s_p3) 
           ^ (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s_c3));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm3b 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm3;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm5 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm4;
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__v1 
        = ((1U & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any))) 
           && (IData)(vlSelf->sh4_top__DOT__core__DOT__mul_start));
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__k1 
        = (0xfU & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                   >> 4U));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v4 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v3b) 
           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)));
    vlSelf->sh4_top__DOT__core__DOT__irq_code_r = vlSelf->irq_code;
    vlSelf->sleeping = vlSelf->sh4_top__DOT__core__DOT__sleep_q;
    vlSelf->sh4_top__DOT__core__DOT__iaerr_seq = ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__sr_md)) 
                                                  & (vlSelf->sh4_top__DOT__core__DOT__fa 
                                                     >> 0x1cU));
    vlSelf->sh4_top__DOT__core__DOT__bk = ((IData)(vlSelf->sh4_top__DOT__core__DOT__sr_md) 
                                           & (IData)(vlSelf->sh4_top__DOT__core__DOT__sr_rb));
    vlSelf->sh4_top__DOT__core__DOT____VdfgTmp_h5e00f49d__0 
        = (1U & ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__sr_md)) 
                 & (vlSelf->sh4_top__DOT__core__DOT__ib0[6U] 
                    >> 0xeU)));
    vlSelf->sh4_top__DOT__core__DOT__sr_val = (((IData)(vlSelf->sh4_top__DOT__core__DOT__sr_md) 
                                                << 0x1eU) 
                                               | (((IData)(vlSelf->sh4_top__DOT__core__DOT__sr_rb) 
                                                   << 0x1dU) 
                                                  | (((IData)(vlSelf->sh4_top__DOT__core__DOT__sr_bl) 
                                                      << 0x1cU) 
                                                     | (((IData)(vlSelf->sh4_top__DOT__core__DOT__sr_fd) 
                                                         << 0xfU) 
                                                        | (((IData)(vlSelf->sh4_top__DOT__core__DOT__sr_m) 
                                                            << 9U) 
                                                           | (((IData)(vlSelf->sh4_top__DOT__core__DOT__sr_q) 
                                                               << 8U) 
                                                              | (((IData)(vlSelf->sh4_top__DOT__core__DOT__sr_imask) 
                                                                  << 4U) 
                                                                 | (((IData)(vlSelf->sh4_top__DOT__core__DOT__sr_s) 
                                                                     << 1U) 
                                                                    | (IData)(vlSelf->sh4_top__DOT__core__DOT__sr_t)))))))));
    vlSelf->sh4_top__DOT__core__DOT__nmi_bl_en_r = vlSelf->nmi_bl_en;
    vlSelf->sh4_top__DOT__core__DOT__x_busy = (0U != (IData)(vlSelf->sh4_top__DOT__core__DOT__x_cnt));
    vlSelf->irq_ack = ((1U == (IData)(vlSelf->sh4_top__DOT__core__DOT__x_cnt)) 
                       & (1U == (IData)(vlSelf->sh4_top__DOT__core__DOT__x_kind)));
    if (vlSelf->sh4_top__DOT__core__DOT__fp_go) {
        vlSelf->sh4_top__DOT__core__DOT__fp_isds = 
            (1U & (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                   >> 0x1dU));
    }
    vlSelf->sh4_top__DOT__core__DOT__pz_seq = ((IData)(vlSelf->sh4_top__DOT__core__DOT____VdfgTmp_h9987c21c__0) 
                                               & ((IData)(vlSelf->sh4_top__DOT__core__DOT__iaerr_seq) 
                                                  & (0U 
                                                     == (IData)(vlSelf->sh4_top__DOT__core__DOT__f_infl))));
    __Vfunc_sh4_top__DOT__core__DOT__phys__45__bank 
        = vlSelf->sh4_top__DOT__core__DOT__bk;
    __Vfunc_sh4_top__DOT__core__DOT__phys__45__b = __Vfunc_sh4_top__DOT__core__DOT__phys__45__bank;
    __Vfunc_sh4_top__DOT__core__DOT__phys__45__Vfuncout 
        = ((IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__45__b) 
           << 3U);
    vlSelf->sh4_top__DOT__core__DOT____VdfgExtracted_h693cfd9c__0 
        = __Vfunc_sh4_top__DOT__core__DOT__phys__45__Vfuncout;
    vlSelf->sh4_top__DOT__core__DOT__ib0_ex = (1U & 
                                               (((0U 
                                                  != 
                                                  (0x18000U 
                                                   & vlSelf->sh4_top__DOT__core__DOT__ib0[6U])) 
                                                 | (IData)(vlSelf->sh4_top__DOT__core__DOT____VdfgTmp_h5e00f49d__0)) 
                                                | ((vlSelf->sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0xdU) 
                                                   & (IData)(vlSelf->sh4_top__DOT__core__DOT__sr_fd))));
    vlSelf->irq_ack_nmi = ((IData)(vlSelf->irq_ack) 
                           & (IData)(vlSelf->sh4_top__DOT__core__DOT__x_is_nmi));
    sh4_top__DOT__core__DOT____VdfgTmp_h66f2ac44__0 
        = (1U & ((~ (IData)(vlSelf->irq_ack)) & (~ 
                                                 ((IData)(vlSelf->sh4_top__DOT__core__DOT__ack_d1) 
                                                  | (IData)(vlSelf->sh4_top__DOT__core__DOT__ack_d2)))));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emax4 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emx;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl3b 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl3;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres3b 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres3;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp3b 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp3;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ec3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ec3a;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ep3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ep3a;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s_p3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s_p3a;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s_c3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s_c3a;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sw3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__swap;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cn3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cn3a;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pn3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pn3a;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm3a;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm4 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm3;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v3b 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v3) 
           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)));
    vlSelf->sh4_top__DOT__core__DOT__pzw = ((IData)(vlSelf->sh4_top__DOT__core__DOT__pz_pend) 
                                            | (IData)(vlSelf->sh4_top__DOT__core__DOT__pz_seq));
    vlSelf->sh4_top__DOT__core__DOT__nmi_in = ((IData)(vlSelf->sh4_top__DOT__core__DOT__nmi_req_r) 
                                               & (IData)(sh4_top__DOT__core__DOT____VdfgTmp_h66f2ac44__0));
    vlSelf->sh4_top__DOT__core__DOT__lvl_ok = ((IData)(vlSelf->sh4_top__DOT__core__DOT__irq_req_r) 
                                               & ((IData)(sh4_top__DOT__core__DOT____VdfgTmp_h66f2ac44__0) 
                                                  & ((IData)(vlSelf->sh4_top__DOT__core__DOT__irq_lvl_r) 
                                                     > (IData)(vlSelf->sh4_top__DOT__core__DOT__sr_imask))));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__c0 
        = (((~ vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3
             [0U]) & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3
                      [1U] | VL_GTES_III(10, vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3
                                         [0U], vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3
                                         [1U]))) ? 
           (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3
            [0U] ? 0x200U : vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3
            [0U]) : (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3
                     [1U] ? 0x200U : vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3
                     [1U]));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__c1 
        = (((~ vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3
             [2U]) & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3
                      [3U] | VL_GTES_III(10, vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3
                                         [2U], vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3
                                         [3U]))) ? 
           (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3
            [2U] ? 0x200U : vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3
            [2U]) : (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3
                     [3U] ? 0x200U : vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3
                     [3U]));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emx 
        = (VL_GTES_III(10, (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__c0), (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__c1))
            ? (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__c0)
            : (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__c1));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sh[0U] 
        = (0x3ffU & ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emax4) 
                     - vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4
                     [0U]));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al_c[0U] 
        = (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4
           [0U] ? 0ULL : (VL_LTS_III(10, 0x32U, vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sh
                                     [0U]) ? 0ULL : 
                          (0xfffffffffffffULL & ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4
                                                  [0U] 
                                                  << 2U) 
                                                 >> 
                                                 (0x3fU 
                                                  & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sh
                                                  [0U])))));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sh[1U] 
        = (0x3ffU & ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emax4) 
                     - vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4
                     [1U]));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al_c[1U] 
        = (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4
           [1U] ? 0ULL : (VL_LTS_III(10, 0x32U, vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sh
                                     [1U]) ? 0ULL : 
                          (0xfffffffffffffULL & ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4
                                                  [1U] 
                                                  << 2U) 
                                                 >> 
                                                 (0x3fU 
                                                  & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sh
                                                  [1U])))));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sh[2U] 
        = (0x3ffU & ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emax4) 
                     - vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4
                     [2U]));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al_c[2U] 
        = (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4
           [2U] ? 0ULL : (VL_LTS_III(10, 0x32U, vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sh
                                     [2U]) ? 0ULL : 
                          (0xfffffffffffffULL & ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4
                                                  [2U] 
                                                  << 2U) 
                                                 >> 
                                                 (0x3fU 
                                                  & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sh
                                                  [2U])))));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sh[3U] 
        = (0x3ffU & ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emax4) 
                     - vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4
                     [3U]));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al_c[3U] 
        = (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4
           [3U] ? 0ULL : (VL_LTS_III(10, 0x32U, vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sh
                                     [3U]) ? 0ULL : 
                          (0xfffffffffffffULL & ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4
                                                  [3U] 
                                                  << 2U) 
                                                 >> 
                                                 (0x3fU 
                                                  & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sh
                                                  [3U])))));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl3a;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres3a;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp3a;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ec3a 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ec2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ep3a 
        = (0x3ffU & ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ep2) 
                     + (1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pm2 
                                      >> 0x2fU)))));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s_p3a 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s_p2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s_c3a 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s_c2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cn3a 
        = ((QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__mc2)) 
           << 0x18U);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pn3a 
        = ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pm2 
                          >> 0x2fU))) ? vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pm2
            : (0xfffffffffffeULL & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pm2 
                                    << 1U)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm3a 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v3 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v3a) 
           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)));
    vlSelf->sh4_top__DOT__core__DOT__bva = ((1U & (vlSelf->sh4_top__DOT__core__DOT__rf__DOT__lvt 
                                                   >> 
                                                   (0x1fU 
                                                    & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 0x1aU))))
                                             ? vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1
                                            [(0x1fU 
                                              & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                 >> 0x1aU))]
                                             : vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0
                                            [(0x1fU 
                                              & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                 >> 0x1aU))]);
    vlSelf->sh4_top__DOT__core__DOT__w_p0 = ((IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)
                                              ? 0ULL
                                              : vlSelf->sh4_top__DOT__core__DOT__wn0);
    if (((IData)((vlSelf->sh4_top__DOT__core__DOT__w_p0 
                  >> 0x26U)) & ((0x1fU & (IData)((vlSelf->sh4_top__DOT__core__DOT__w_p0 
                                                  >> 0x20U))) 
                                == (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                             >> 0x1aU))))) {
        vlSelf->sh4_top__DOT__core__DOT__bva = (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p0);
    }
    vlSelf->sh4_top__DOT__core__DOT__w_p1 = ((IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)
                                              ? 0ULL
                                              : vlSelf->sh4_top__DOT__core__DOT__wn1);
    if (((IData)((vlSelf->sh4_top__DOT__core__DOT__w_p1 
                  >> 0x26U)) & ((0x1fU & (IData)((vlSelf->sh4_top__DOT__core__DOT__w_p1 
                                                  >> 0x20U))) 
                                == (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                             >> 0x1aU))))) {
        vlSelf->sh4_top__DOT__core__DOT__bva = (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p1);
    }
    vlSelf->sh4_top__DOT__core__DOT__bvb = ((1U & (vlSelf->sh4_top__DOT__core__DOT__rf__DOT__lvt 
                                                   >> 
                                                   (0x1fU 
                                                    & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 0x15U))))
                                             ? vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1
                                            [(0x1fU 
                                              & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                 >> 0x15U))]
                                             : vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0
                                            [(0x1fU 
                                              & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                 >> 0x15U))]);
    if (((IData)((vlSelf->sh4_top__DOT__core__DOT__w_p0 
                  >> 0x26U)) & ((0x1fU & (IData)((vlSelf->sh4_top__DOT__core__DOT__w_p0 
                                                  >> 0x20U))) 
                                == (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                             >> 0x15U))))) {
        vlSelf->sh4_top__DOT__core__DOT__bvb = (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p0);
    }
    if (((IData)((vlSelf->sh4_top__DOT__core__DOT__w_p1 
                  >> 0x26U)) & ((0x1fU & (IData)((vlSelf->sh4_top__DOT__core__DOT__w_p1 
                                                  >> 0x20U))) 
                                == (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                             >> 0x15U))))) {
        vlSelf->sh4_top__DOT__core__DOT__bvb = (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p1);
    }
    vlSelf->sh4_top__DOT__core__DOT__bvr = ((1U & (vlSelf->sh4_top__DOT__core__DOT__rf__DOT__lvt 
                                                   >> 
                                                   (0x1fU 
                                                    & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 0x10U))))
                                             ? vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1
                                            [(0x1fU 
                                              & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                 >> 0x10U))]
                                             : vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0
                                            [(0x1fU 
                                              & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                 >> 0x10U))]);
    if (((IData)((vlSelf->sh4_top__DOT__core__DOT__w_p0 
                  >> 0x26U)) & ((0x1fU & (IData)((vlSelf->sh4_top__DOT__core__DOT__w_p0 
                                                  >> 0x20U))) 
                                == (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                             >> 0x10U))))) {
        vlSelf->sh4_top__DOT__core__DOT__bvr = (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p0);
    }
    if (((IData)((vlSelf->sh4_top__DOT__core__DOT__w_p1 
                  >> 0x26U)) & ((0x1fU & (IData)((vlSelf->sh4_top__DOT__core__DOT__w_p1 
                                                  >> 0x20U))) 
                                == (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                             >> 0x10U))))) {
        vlSelf->sh4_top__DOT__core__DOT__bvr = (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p1);
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl3a 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres3a 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp3a 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ec2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ec1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ep2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ep1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s_p2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s_p1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s_c2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s_c1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__mc2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__mc1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__swap 
        = ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cz3a)) 
           & (VL_GTS_III(10, (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ec3a), (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ep3a)) 
              | (((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ec3a) 
                  == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ep3a)) 
                 & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cn3a 
                    > vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pn3a))));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dd_a 
        = (0x3ffU & ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ec3a) 
                     - (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ep3a)));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dd_b 
        = (0x3ffU & ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ep3a) 
                     - (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ec3a)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dd 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__swap)
            ? (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dd_a)
            : (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dd_b));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pm2 
        = (0xffffffffffffULL & ((QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ma1)) 
                                * (QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__mb1))));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v3a 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v2) 
           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ec1 
        = (0xffU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cc 
                    >> 0x17U));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ep1 
        = (0x3ffU & (((0xffU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pa 
                                >> 0x17U)) + (0xffU 
                                              & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pb 
                                                 >> 0x17U))) 
                     - (IData)(0x7fU)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s_p1 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_s;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s_c1 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sc_s;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__mc1 
        = (0x800000U | (0x7fffffU & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cc));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ma1 
        = (0x800000U | (0x7fffffU & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pa));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__mb1 
        = (0x800000U | (0x7fffffU & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pb));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm1 
        = (1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__rm));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm1 
        = (1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__rm));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v2 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v1) 
           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl1 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_fl;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres1 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_res;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp1 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_v;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v1 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_v) 
           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)));
    vlSelf->sh4_top__DOT__core__DOT__fpu_t_we = 0U;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 0U;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we1 = 0U;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_v = 0U;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_v = 0U;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_v = 0U;
    vlSelf->__Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_v = 0U;
    if (((IData)(vlSelf->sh4_top__DOT__core__DOT__x_start) 
         & (IData)(vlSelf->sh4_top__DOT__core__DOT__fpx_go))) {
        vlSelf->sh4_top__DOT__core__DOT__fpu_exc_v = 0U;
    }
    if (vlSelf->sh4_top__DOT__core__DOT__rst_any) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__rm = 1U;
        __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr = 0U;
        __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__sz = 0U;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cause = 0U;
        __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__flagr = 0U;
        __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 0U;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ldpend = 0U;
        vlSelf->sh4_top__DOT__core__DOT__fpu_exc_v = 0U;
        __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__got = 0U;
        __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__row = 0U;
        __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ph = 0U;
    } else {
        if (vlSelf->sh4_top__DOT__core__DOT__fpscr_wr) {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__rm 
                = (3U & (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                         >> 0x13U));
            __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr 
                = (1U & (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                         >> 8U));
            __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__sz 
                = (1U & (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                         >> 7U));
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cause 
                = (0x3fU & ((vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                             << 1U) | (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                       >> 0x1fU)));
            __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__flagr 
                = (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                            >> 0x15U));
        }
        if (((IData)(vlSelf->sh4_top__DOT__core__DOT__ok) 
             & (0xd00U == (0xf80U & vlSelf->sh4_top__DOT__core__DOT__m[0U])))) {
            __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpul 
                = ((vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                    << 0xdU) | (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                >> 0x13U));
        }
        if (vlSelf->sh4_top__DOT__core__DOT__fpu_ld_v) {
            __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__60__frb 
                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
            __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__60__f 
                = (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                            >> 0x11U));
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we1 = 1U;
            __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__60__Vfuncout 
                = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__60__f) 
                              >> 4U) ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__60__frb))) 
                    << 4U) | (0xfU & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__60__f)));
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd1 
                = vlSelf->sh4_top__DOT__core__DOT__ld_w;
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ldpend = 0U;
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi1 
                = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__60__Vfuncout;
        }
        if ((8U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st))) {
            if ((4U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st))) {
                __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 0U;
            } else if ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st))) {
                if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st))) {
                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__61__frb 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__61__f 
                        = (2U | ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fvn) 
                                 << 2U));
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__61__Vfuncout 
                        = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__61__f) 
                                      >> 4U) ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__61__frb))) 
                            << 4U) | (0xfU & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__61__f)));
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ft
                        [2U];
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we1 = 1U;
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd1 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ft
                        [3U];
                    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 0U;
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                        = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__61__Vfuncout;
                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__62__frb 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__62__f 
                        = (3U | ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fvn) 
                                 << 2U));
                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__62__Vfuncout 
                        = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__62__f) 
                                      >> 4U) ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__62__frb))) 
                            << 4U) | (0xfU & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__62__f)));
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi1 
                        = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__62__Vfuncout;
                } else {
                    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 0U;
                }
            } else if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st))) {
                if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_ov) {
                    __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ft__v0 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_res;
                    __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ft__v0 = 1U;
                    __Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ft__v0 
                        = (3U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__got));
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__facc 
                        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__facc) 
                           | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_fl));
                    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__got 
                        = (7U & ((IData)(1U) + (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__got)));
                    if (((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__got) 
                         == ((0xbU == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))
                              ? 0U : 3U))) {
                        __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__flagr 
                            = (0x1fU & ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__flagr) 
                                        | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__facc_n)));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cause 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__facc_n;
                        if ((IData)((((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__facc_n) 
                                      >> 5U) | (0U 
                                                != 
                                                ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__facc_n) 
                                                 & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__enable)))))) {
                            vlSelf->sh4_top__DOT__core__DOT__fpu_exc_v = 1U;
                            __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 0U;
                        } else if ((0xbU == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                            __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__63__frb 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                            __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__63__f 
                                = (3U | ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fvn) 
                                         << 2U));
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                            __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__63__Vfuncout 
                                = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__63__f) 
                                              >> 4U) 
                                             ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__63__frb))) 
                                    << 4U) | (0xfU 
                                              & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__63__f)));
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_res;
                            __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 0U;
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                                = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__63__Vfuncout;
                        } else {
                            __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__64__frb 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                            __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__64__f 
                                = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fvn) 
                                   << 2U);
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                            __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__64__Vfuncout 
                                = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__64__f) 
                                              >> 4U) 
                                             ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__64__frb))) 
                                    << 4U) | (0xfU 
                                              & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__64__f)));
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ft
                                [0U];
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we1 = 1U;
                            __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 0xbU;
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                                = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__64__Vfuncout;
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd1 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ft
                                [1U];
                            __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__65__frb 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                            __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__65__f 
                                = (1U | ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fvn) 
                                         << 2U));
                            __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__65__Vfuncout 
                                = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__65__f) 
                                              >> 4U) 
                                             ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__65__frb))) 
                                    << 4U) | (0xfU 
                                              & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__65__f)));
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi1 
                                = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__65__Vfuncout;
                        }
                    }
                }
            } else {
                if ((0U != (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__row))) {
                    vlSelf->__Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_v = 1U;
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_x[0U] 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr
                        [0U];
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_x[1U] 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr
                        [1U];
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_x[2U] 
                        = (IData)((((QData)((IData)(
                                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr
                                                    [3U])) 
                                    << 0x20U) | (QData)((IData)(
                                                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr
                                                                [2U]))));
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_x[3U] 
                        = (IData)(((((QData)((IData)(
                                                     vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr
                                                     [3U])) 
                                     << 0x20U) | (QData)((IData)(
                                                                 vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr
                                                                 [2U]))) 
                                   >> 0x20U));
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_y[0U] 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys
                        [0U];
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_y[1U] 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys
                        [1U];
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_y[2U] 
                        = (IData)((((QData)((IData)(
                                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys
                                                    [3U])) 
                                    << 0x20U) | (QData)((IData)(
                                                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys
                                                                [2U]))));
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_y[3U] 
                        = (IData)(((((QData)((IData)(
                                                     vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys
                                                     [3U])) 
                                     << 0x20U) | (QData)((IData)(
                                                                 vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys
                                                                 [2U]))) 
                                   >> 0x20U));
                }
                __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__row 
                    = (7U & ((IData)(1U) + (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__row)));
                if ((4U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__row))) {
                    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 9U;
                }
            }
        } else if ((4U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st))) {
            if ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st))) {
                if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st))) {
                    vlSelf->__Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_v = 1U;
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_x[0U] 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr
                        [0U];
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_x[1U] 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr
                        [1U];
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_x[2U] 
                        = (IData)((((QData)((IData)(
                                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr
                                                    [3U])) 
                                    << 0x20U) | (QData)((IData)(
                                                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr
                                                                [2U]))));
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_x[3U] 
                        = (IData)(((((QData)((IData)(
                                                     vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr
                                                     [3U])) 
                                     << 0x20U) | (QData)((IData)(
                                                                 vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr
                                                                 [2U]))) 
                                   >> 0x20U));
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_y[0U] 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys
                        [0U];
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_y[1U] 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys
                        [1U];
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_y[2U] 
                        = (IData)((((QData)((IData)(
                                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys
                                                    [3U])) 
                                    << 0x20U) | (QData)((IData)(
                                                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys
                                                                [2U]))));
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_y[3U] 
                        = (IData)(((((QData)((IData)(
                                                     vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys
                                                     [3U])) 
                                     << 0x20U) | (QData)((IData)(
                                                                 vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys
                                                                 [2U]))) 
                                   >> 0x20U));
                    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 9U;
                } else {
                    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 7U;
                }
            } else if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_v) {
                __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__flagr 
                    = (0x1fU & ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__flagr) 
                                | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_fl)));
                __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 0U;
                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cause 
                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_fl;
                if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cur_ex) {
                    vlSelf->sh4_top__DOT__core__DOT__fpu_exc_v = 1U;
                } else if ((0x10U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                    if ((1U & (~ ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop) 
                                  >> 3U)))) {
                        if ((4U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                            if ((1U & (~ ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop) 
                                          >> 1U)))) {
                                if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                                    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpul 
                                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_res;
                                } else {
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__66__frb 
                                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__66__f 
                                        = (0x1eU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn));
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__66__Vfuncout 
                                        = (((IData)(
                                                    (((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__66__f) 
                                                      >> 4U) 
                                                     ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__66__frb))) 
                                            << 4U) 
                                           | (0xfU 
                                              & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__66__f)));
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                                        = (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide 
                                                   >> 0x20U));
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we1 = 1U;
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd1 
                                        = (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide);
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                                        = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__66__Vfuncout;
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__67__frb 
                                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__67__f 
                                        = (1U | (0x1eU 
                                                 & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn)));
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__67__Vfuncout 
                                        = (((IData)(
                                                    (((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__67__f) 
                                                      >> 4U) 
                                                     ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__67__frb))) 
                                            << 4U) 
                                           | (0xfU 
                                              & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__67__f)));
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi1 
                                        = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__67__Vfuncout;
                                }
                            }
                        }
                    }
                } else if ((8U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                    if ((1U & (~ ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop) 
                                  >> 2U)))) {
                        if ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                            if ((1U & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop)))) {
                                if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_pr) {
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__68__frb 
                                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__68__f 
                                        = (0x1eU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn));
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__68__Vfuncout 
                                        = (((IData)(
                                                    (((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__68__f) 
                                                      >> 4U) 
                                                     ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__68__frb))) 
                                            << 4U) 
                                           | (0xfU 
                                              & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__68__f)));
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                                        = (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide 
                                                   >> 0x20U));
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we1 = 1U;
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd1 
                                        = (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide);
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                                        = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__68__Vfuncout;
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__69__frb 
                                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__69__f 
                                        = (1U | (0x1eU 
                                                 & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn)));
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__69__Vfuncout 
                                        = (((IData)(
                                                    (((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__69__f) 
                                                      >> 4U) 
                                                     ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__69__frb))) 
                                            << 4U) 
                                           | (0xfU 
                                              & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__69__f)));
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi1 
                                        = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__69__Vfuncout;
                                } else {
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__70__frb 
                                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__70__f 
                                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn;
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__70__Vfuncout 
                                        = (((IData)(
                                                    (((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__70__f) 
                                                      >> 4U) 
                                                     ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__70__frb))) 
                                            << 4U) 
                                           | (0xfU 
                                              & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__70__f)));
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_res;
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                                        = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__70__Vfuncout;
                                }
                            }
                        } else if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                            if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_pr) {
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__71__frb 
                                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__71__f 
                                    = (0x1eU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn));
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__71__Vfuncout 
                                    = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__71__f) 
                                                  >> 4U) 
                                                 ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__71__frb))) 
                                        << 4U) | (0xfU 
                                                  & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__71__f)));
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                                    = (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide 
                                               >> 0x20U));
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we1 = 1U;
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd1 
                                    = (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide);
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                                    = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__71__Vfuncout;
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__72__frb 
                                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__72__f 
                                    = (1U | (0x1eU 
                                             & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn)));
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__72__Vfuncout 
                                    = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__72__f) 
                                                  >> 4U) 
                                                 ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__72__frb))) 
                                        << 4U) | (0xfU 
                                                  & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__72__f)));
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi1 
                                    = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__72__Vfuncout;
                            } else {
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__73__frb 
                                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__73__f 
                                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn;
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__73__Vfuncout 
                                    = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__73__f) 
                                                  >> 4U) 
                                                 ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__73__frb))) 
                                        << 4U) | (0xfU 
                                                  & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__73__f)));
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_res;
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                                    = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__73__Vfuncout;
                            }
                        } else {
                            __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpul 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_res;
                        }
                    }
                } else if ((4U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                    if ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                        if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                            if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_pr) {
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__74__frb 
                                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__74__f 
                                    = (0x1eU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn));
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__74__Vfuncout 
                                    = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__74__f) 
                                                  >> 4U) 
                                                 ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__74__frb))) 
                                        << 4U) | (0xfU 
                                                  & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__74__f)));
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                                    = (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide 
                                               >> 0x20U));
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we1 = 1U;
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd1 
                                    = (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide);
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                                    = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__74__Vfuncout;
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__75__frb 
                                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__75__f 
                                    = (1U | (0x1eU 
                                             & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn)));
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__75__Vfuncout 
                                    = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__75__f) 
                                                  >> 4U) 
                                                 ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__75__frb))) 
                                        << 4U) | (0xfU 
                                                  & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__75__f)));
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi1 
                                    = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__75__Vfuncout;
                            } else {
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__76__frb 
                                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__76__f 
                                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn;
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__76__Vfuncout 
                                    = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__76__f) 
                                                  >> 4U) 
                                                 ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__76__frb))) 
                                        << 4U) | (0xfU 
                                                  & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__76__f)));
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_res;
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                                    = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__76__Vfuncout;
                            }
                        } else {
                            vlSelf->sh4_top__DOT__core__DOT__fpu_t_we = 1U;
                            vlSelf->sh4_top__DOT__core__DOT__fpu_t_val 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_t;
                        }
                    } else if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                        vlSelf->sh4_top__DOT__core__DOT__fpu_t_we = 1U;
                        vlSelf->sh4_top__DOT__core__DOT__fpu_t_val 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_t;
                    } else if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_pr) {
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__77__frb 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__77__f 
                            = (0x1eU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__77__Vfuncout 
                            = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__77__f) 
                                          >> 4U) ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__77__frb))) 
                                << 4U) | (0xfU & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__77__f)));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                            = (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide 
                                       >> 0x20U));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we1 = 1U;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd1 
                            = (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide);
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                            = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__77__Vfuncout;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__78__frb 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__78__f 
                            = (1U | (0x1eU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn)));
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__78__Vfuncout 
                            = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__78__f) 
                                          >> 4U) ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__78__frb))) 
                                << 4U) | (0xfU & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__78__f)));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi1 
                            = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__78__Vfuncout;
                    } else {
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__79__frb 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__79__f 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__79__Vfuncout 
                            = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__79__f) 
                                          >> 4U) ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__79__frb))) 
                                << 4U) | (0xfU & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__79__f)));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_res;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                            = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__79__Vfuncout;
                    }
                } else if ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                    if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_pr) {
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__80__frb 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__80__f 
                            = (0x1eU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__80__Vfuncout 
                            = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__80__f) 
                                          >> 4U) ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__80__frb))) 
                                << 4U) | (0xfU & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__80__f)));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                            = (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide 
                                       >> 0x20U));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we1 = 1U;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd1 
                            = (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide);
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                            = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__80__Vfuncout;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__81__frb 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__81__f 
                            = (1U | (0x1eU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn)));
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__81__Vfuncout 
                            = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__81__f) 
                                          >> 4U) ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__81__frb))) 
                                << 4U) | (0xfU & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__81__f)));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi1 
                            = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__81__Vfuncout;
                    } else {
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__82__frb 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__82__f 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__82__Vfuncout 
                            = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__82__f) 
                                          >> 4U) ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__82__frb))) 
                                << 4U) | (0xfU & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__82__f)));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_res;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                            = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__82__Vfuncout;
                    }
                } else if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                    if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_pr) {
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__83__frb 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__83__f 
                            = (0x1eU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__83__Vfuncout 
                            = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__83__f) 
                                          >> 4U) ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__83__frb))) 
                                << 4U) | (0xfU & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__83__f)));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                            = (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide 
                                       >> 0x20U));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we1 = 1U;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd1 
                            = (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide);
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                            = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__83__Vfuncout;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__84__frb 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__84__f 
                            = (1U | (0x1eU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn)));
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__84__Vfuncout 
                            = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__84__f) 
                                          >> 4U) ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__84__frb))) 
                                << 4U) | (0xfU & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__84__f)));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi1 
                            = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__84__Vfuncout;
                    } else {
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__85__frb 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__85__f 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__85__Vfuncout 
                            = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__85__f) 
                                          >> 4U) ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__85__frb))) 
                                << 4U) | (0xfU & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__85__f)));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_res;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                            = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__85__Vfuncout;
                    }
                }
            }
        } else if ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st))) {
            if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_v) {
                __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__flagr 
                    = (0x1fU & ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__flagr) 
                                | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_fl)));
                __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 0U;
                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cause 
                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_fl;
                if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cur_ex) {
                    vlSelf->sh4_top__DOT__core__DOT__fpu_exc_v = 1U;
                } else if ((0x10U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                    if ((1U & (~ ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop) 
                                  >> 3U)))) {
                        if ((4U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                            if ((1U & (~ ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop) 
                                          >> 1U)))) {
                                if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                                    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpul 
                                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_res;
                                } else {
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__86__frb 
                                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__86__f 
                                        = (0x1eU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn));
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__86__Vfuncout 
                                        = (((IData)(
                                                    (((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__86__f) 
                                                      >> 4U) 
                                                     ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__86__frb))) 
                                            << 4U) 
                                           | (0xfU 
                                              & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__86__f)));
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                                        = (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide 
                                                   >> 0x20U));
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we1 = 1U;
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd1 
                                        = (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide);
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                                        = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__86__Vfuncout;
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__87__frb 
                                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__87__f 
                                        = (1U | (0x1eU 
                                                 & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn)));
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__87__Vfuncout 
                                        = (((IData)(
                                                    (((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__87__f) 
                                                      >> 4U) 
                                                     ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__87__frb))) 
                                            << 4U) 
                                           | (0xfU 
                                              & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__87__f)));
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi1 
                                        = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__87__Vfuncout;
                                }
                            }
                        }
                    }
                } else if ((8U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                    if ((1U & (~ ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop) 
                                  >> 2U)))) {
                        if ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                            if ((1U & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop)))) {
                                if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_pr) {
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__88__frb 
                                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__88__f 
                                        = (0x1eU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn));
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__88__Vfuncout 
                                        = (((IData)(
                                                    (((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__88__f) 
                                                      >> 4U) 
                                                     ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__88__frb))) 
                                            << 4U) 
                                           | (0xfU 
                                              & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__88__f)));
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                                        = (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide 
                                                   >> 0x20U));
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we1 = 1U;
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd1 
                                        = (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide);
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                                        = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__88__Vfuncout;
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__89__frb 
                                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__89__f 
                                        = (1U | (0x1eU 
                                                 & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn)));
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__89__Vfuncout 
                                        = (((IData)(
                                                    (((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__89__f) 
                                                      >> 4U) 
                                                     ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__89__frb))) 
                                            << 4U) 
                                           | (0xfU 
                                              & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__89__f)));
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi1 
                                        = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__89__Vfuncout;
                                } else {
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__90__frb 
                                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__90__f 
                                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn;
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__90__Vfuncout 
                                        = (((IData)(
                                                    (((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__90__f) 
                                                      >> 4U) 
                                                     ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__90__frb))) 
                                            << 4U) 
                                           | (0xfU 
                                              & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__90__f)));
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_res;
                                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                                        = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__90__Vfuncout;
                                }
                            }
                        } else if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                            if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_pr) {
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__91__frb 
                                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__91__f 
                                    = (0x1eU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn));
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__91__Vfuncout 
                                    = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__91__f) 
                                                  >> 4U) 
                                                 ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__91__frb))) 
                                        << 4U) | (0xfU 
                                                  & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__91__f)));
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                                    = (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide 
                                               >> 0x20U));
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we1 = 1U;
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd1 
                                    = (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide);
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                                    = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__91__Vfuncout;
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__92__frb 
                                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__92__f 
                                    = (1U | (0x1eU 
                                             & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn)));
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__92__Vfuncout 
                                    = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__92__f) 
                                                  >> 4U) 
                                                 ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__92__frb))) 
                                        << 4U) | (0xfU 
                                                  & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__92__f)));
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi1 
                                    = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__92__Vfuncout;
                            } else {
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__93__frb 
                                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__93__f 
                                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn;
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__93__Vfuncout 
                                    = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__93__f) 
                                                  >> 4U) 
                                                 ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__93__frb))) 
                                        << 4U) | (0xfU 
                                                  & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__93__f)));
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_res;
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                                    = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__93__Vfuncout;
                            }
                        } else {
                            __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpul 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_res;
                        }
                    }
                } else if ((4U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                    if ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                        if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                            if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_pr) {
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__94__frb 
                                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__94__f 
                                    = (0x1eU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn));
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__94__Vfuncout 
                                    = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__94__f) 
                                                  >> 4U) 
                                                 ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__94__frb))) 
                                        << 4U) | (0xfU 
                                                  & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__94__f)));
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                                    = (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide 
                                               >> 0x20U));
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we1 = 1U;
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd1 
                                    = (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide);
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                                    = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__94__Vfuncout;
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__95__frb 
                                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__95__f 
                                    = (1U | (0x1eU 
                                             & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn)));
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__95__Vfuncout 
                                    = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__95__f) 
                                                  >> 4U) 
                                                 ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__95__frb))) 
                                        << 4U) | (0xfU 
                                                  & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__95__f)));
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi1 
                                    = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__95__Vfuncout;
                            } else {
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__96__frb 
                                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__96__f 
                                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn;
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                                __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__96__Vfuncout 
                                    = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__96__f) 
                                                  >> 4U) 
                                                 ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__96__frb))) 
                                        << 4U) | (0xfU 
                                                  & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__96__f)));
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_res;
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                                    = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__96__Vfuncout;
                            }
                        } else {
                            vlSelf->sh4_top__DOT__core__DOT__fpu_t_we = 1U;
                            vlSelf->sh4_top__DOT__core__DOT__fpu_t_val 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_t;
                        }
                    } else if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                        vlSelf->sh4_top__DOT__core__DOT__fpu_t_we = 1U;
                        vlSelf->sh4_top__DOT__core__DOT__fpu_t_val 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_t;
                    } else if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_pr) {
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__97__frb 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__97__f 
                            = (0x1eU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__97__Vfuncout 
                            = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__97__f) 
                                          >> 4U) ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__97__frb))) 
                                << 4U) | (0xfU & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__97__f)));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                            = (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide 
                                       >> 0x20U));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we1 = 1U;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd1 
                            = (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide);
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                            = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__97__Vfuncout;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__98__frb 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__98__f 
                            = (1U | (0x1eU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn)));
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__98__Vfuncout 
                            = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__98__f) 
                                          >> 4U) ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__98__frb))) 
                                << 4U) | (0xfU & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__98__f)));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi1 
                            = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__98__Vfuncout;
                    } else {
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__99__frb 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__99__f 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__99__Vfuncout 
                            = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__99__f) 
                                          >> 4U) ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__99__frb))) 
                                << 4U) | (0xfU & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__99__f)));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_res;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                            = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__99__Vfuncout;
                    }
                } else if ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                    if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_pr) {
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__100__frb 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__100__f 
                            = (0x1eU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__100__Vfuncout 
                            = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__100__f) 
                                          >> 4U) ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__100__frb))) 
                                << 4U) | (0xfU & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__100__f)));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                            = (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide 
                                       >> 0x20U));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we1 = 1U;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd1 
                            = (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide);
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                            = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__100__Vfuncout;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__101__frb 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__101__f 
                            = (1U | (0x1eU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn)));
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__101__Vfuncout 
                            = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__101__f) 
                                          >> 4U) ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__101__frb))) 
                                << 4U) | (0xfU & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__101__f)));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi1 
                            = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__101__Vfuncout;
                    } else {
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__102__frb 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__102__f 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__102__Vfuncout 
                            = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__102__f) 
                                          >> 4U) ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__102__frb))) 
                                << 4U) | (0xfU & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__102__f)));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_res;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                            = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__102__Vfuncout;
                    }
                } else if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                    if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_pr) {
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__103__frb 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__103__f 
                            = (0x1eU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__103__Vfuncout 
                            = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__103__f) 
                                          >> 4U) ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__103__frb))) 
                                << 4U) | (0xfU & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__103__f)));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                            = (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide 
                                       >> 0x20U));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we1 = 1U;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd1 
                            = (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide);
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                            = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__103__Vfuncout;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__104__frb 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__104__f 
                            = (1U | (0x1eU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn)));
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__104__Vfuncout 
                            = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__104__f) 
                                          >> 4U) ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__104__frb))) 
                                << 4U) | (0xfU & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__104__f)));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi1 
                            = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__104__Vfuncout;
                    } else {
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__105__frb 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__105__f 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__105__Vfuncout 
                            = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__105__f) 
                                          >> 4U) ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__105__frb))) 
                                << 4U) | (0xfU & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__105__f)));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_res;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                            = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__105__Vfuncout;
                    }
                }
            }
        } else if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st))) {
            if (((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_dbl) 
                 & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ph)))) {
                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__opn_r 
                    = (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cvn);
                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__opm_r 
                    = (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cvm);
                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__opcf_r 
                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cvcf;
                __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ph = 1U;
            } else {
                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_cf 
                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__lcf;
                if ((0x10U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                    if ((8U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                        __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 0U;
                    } else if ((4U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                        if ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                            __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 0U;
                        } else if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__f_res 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__lm;
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__f_fl 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__lcf;
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__f_t = 0U;
                            __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 5U;
                        } else {
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__f_res 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpul;
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__f_fl = 0U;
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__f_t = 0U;
                            __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 5U;
                        }
                    } else {
                        __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 0U;
                    }
                } else if ((8U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                    if ((4U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                        __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 0U;
                    } else if ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                        if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                            __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 0U;
                        } else {
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_v = 1U;
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_op = 3U;
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_a 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs
                                [2U];
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_b 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs
                                [1U];
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_c 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs
                                [0U];
                            __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 2U;
                        }
                    } else if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_v = 1U;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_sqrt = 1U;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_a 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ln;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_b = 0U;
                        __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 3U;
                    } else {
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_v = 1U;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_op = 1U;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_a 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__lm;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_b = 0U;
                        __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 4U;
                    }
                } else if ((4U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                    if ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                        if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_v = 1U;
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_op = 0U;
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_a 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpul;
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_b = 0U;
                            __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 4U;
                        } else if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_pr) {
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__f_fl = 0U;
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__f_t 
                                = ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dc_nan)) 
                                   & ((5U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))
                                       ? (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dc_eq)
                                       : (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dc_gt)));
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__f_res = 0U;
                            __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 5U;
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__f_fl 
                                = ((0x2fU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__f_fl)) 
                                   | ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dc_snan) 
                                      << 4U));
                        } else {
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_v = 1U;
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_op 
                                = ((5U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))
                                    ? 2U : 3U);
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_a 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs
                                [0U];
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_b 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs
                                [1U];
                            __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 4U;
                        }
                    } else if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                        if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_pr) {
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__f_fl = 0U;
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__f_t 
                                = ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dc_nan)) 
                                   & ((5U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))
                                       ? (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dc_eq)
                                       : (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dc_gt)));
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__f_res = 0U;
                            __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 5U;
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__f_fl 
                                = ((0x2fU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__f_fl)) 
                                   | ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dc_snan) 
                                      << 4U));
                        } else {
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_v = 1U;
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_op 
                                = ((5U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))
                                    ? 2U : 3U);
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_a 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs
                                [0U];
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_b 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs
                                [1U];
                            __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 4U;
                        }
                    } else {
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_v = 1U;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_sqrt = 0U;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_a 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ln;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_b 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__lm;
                        __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 3U;
                    }
                } else if ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_v = 1U;
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_op 
                        = ((1U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))
                            ? 0U : ((2U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))
                                     ? 1U : 2U));
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_a 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ln;
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_b 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__lm;
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_c = 0U;
                    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 2U;
                } else if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_v = 1U;
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_op 
                        = ((1U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))
                            ? 0U : ((2U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))
                                     ? 1U : 2U));
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_a 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ln;
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_b 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__lm;
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_c = 0U;
                    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 2U;
                } else {
                    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 0U;
                }
            }
        } else if (((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__kill_r)) 
                    & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__go_r))) {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__facc = 0U;
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop 
                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fop;
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn 
                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fn;
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_pr 
                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__pr;
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_pc 
                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_pc;
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_cf = 0U;
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fvn 
                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fvn;
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fvm_r 
                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fvm;
            __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__got = 0U;
            __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__row = 0U;
            __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ph = 0U;
            __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs__v0 
                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q
                [0U];
            __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs__v0 = 1U;
            if ((0x10U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fop))) {
                if ((8U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fop))) {
                    if ((1U & (~ ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fop) 
                                  >> 2U)))) {
                        if ((1U & (~ ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fop) 
                                      >> 1U)))) {
                            if ((1U & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fop)))) {
                                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ldpend 
                                    = (1U & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__fpu_ld_v)));
                            }
                        }
                    }
                } else if ((4U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fop))) {
                    if ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fop))) {
                        if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fop))) {
                            __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__sz 
                                = (1U & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__sz)));
                        } else {
                            __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr 
                                = (1U & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr)));
                        }
                    } else {
                        __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 1U;
                    }
                } else if ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fop))) {
                    if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fop))) {
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__106__frb 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__106__f 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fn;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__106__Vfuncout 
                            = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__106__f) 
                                          >> 4U) ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__106__frb))) 
                                << 4U) | (0xfU & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__106__f)));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpul;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                            = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__106__Vfuncout;
                    } else {
                        __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpul 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q
                            [1U];
                    }
                } else if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fop))) {
                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__107__frb 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__107__f 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fn;
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__107__Vfuncout 
                        = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__107__f) 
                                      >> 4U) ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__107__frb))) 
                            << 4U) | (0xfU & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__107__f)));
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q
                        [1U];
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                        = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__107__Vfuncout;
                } else {
                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__108__frb 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__108__f 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fn;
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__108__Vfuncout 
                        = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__108__f) 
                                      >> 4U) ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__108__frb))) 
                            << 4U) | (0xfU & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__108__f)));
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 = 0x3f800000U;
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                        = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__108__Vfuncout;
                }
            } else if ((8U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fop))) {
                if ((4U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fop))) {
                    if ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fop))) {
                        if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fop))) {
                            __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__109__frb 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                            __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__109__f 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fn;
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                            __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__109__Vfuncout 
                                = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__109__f) 
                                              >> 4U) 
                                             ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__109__frb))) 
                                    << 4U) | (0xfU 
                                              & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__109__f)));
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 = 0U;
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                                = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__109__Vfuncout;
                        } else {
                            __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__110__frb 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                            __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__110__f 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fn;
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                            __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__110__Vfuncout 
                                = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__110__f) 
                                              >> 4U) 
                                             ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__110__frb))) 
                                    << 4U) | (0xfU 
                                              & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__110__f)));
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                                = (0x7fffffffU & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q
                                   [0U]);
                            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                                = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__110__Vfuncout;
                        }
                    } else if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fop))) {
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__111__frb 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__111__f 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fn;
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = 1U;
                        __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__111__Vfuncout 
                            = (((IData)((((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__111__f) 
                                          >> 4U) ^ (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__111__frb))) 
                                << 4U) | (0xfU & (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__111__f)));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 
                            = (((~ (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q
                                    [0U] >> 0x1fU)) 
                                << 0x1fU) | (0x7fffffffU 
                                             & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q
                                             [0U]));
                        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 
                            = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__111__Vfuncout;
                    } else {
                        __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v0 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q
                            [0U];
                        __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v0 = 1U;
                        __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 8U;
                        __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v1 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q
                            [1U];
                        __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v1 = 1U;
                        __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v2 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q
                            [2U];
                        __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v3 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q
                            [3U];
                    }
                } else if ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fop))) {
                    if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fop))) {
                        __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v4 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q
                            [0U];
                        __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v4 = 1U;
                        __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 6U;
                        __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v5 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q
                            [1U];
                        __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v5 = 1U;
                        __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v6 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q
                            [2U];
                        __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v7 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q
                            [3U];
                    } else {
                        __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 1U;
                    }
                } else {
                    __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 1U;
                }
            } else if ((4U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fop))) {
                __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 1U;
            } else if ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fop))) {
                __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 1U;
            } else if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fop))) {
                __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = 1U;
            }
            __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs__v1 
                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q
                [1U];
            __Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs__v1 = 1U;
            __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs__v2 
                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q
                [2U];
            __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs__v3 
                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q
                [3U];
        }
        if (((IData)(vlSelf->sh4_top__DOT__core__DOT__x_start) 
             | (IData)(vlSelf->sh4_top__DOT__core__DOT__rp_v))) {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ldpend = 0U;
        }
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__got 
        = __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__got;
    if (__Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ft__v0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ft[__Vdlyvdim0__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ft__v0] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ft__v0;
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q[0U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q__v0;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q[1U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q__v1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q[2U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q__v2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q[3U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q__v3;
    if (__Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys[0U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v0;
    }
    if (__Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v1) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys[1U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v1;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys[2U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v2;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys[3U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v3;
    }
    if (__Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v4) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys[0U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v4;
    }
    if (__Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v5) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys[1U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v5;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys[2U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v6;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys[3U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys__v7;
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ph 
        = __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ph;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpul 
        = __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpul;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__row 
        = __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__row;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr[0U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr__v0;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr[1U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr__v1;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr[2U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr__v2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr[3U] 
        = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr__v3;
    if (__Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs__v0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs[0U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs__v0;
    }
    if (__Vdlyvset__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs__v1) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs[1U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs__v1;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs[2U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs__v2;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs[3U] 
            = __Vdlyvval__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs__v3;
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__flagr 
        = __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__flagr;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr 
        = __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__sz 
        = __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__sz;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st 
        = __Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__lcf 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ph)
            ? (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__opcf_r)
            : 0U);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x[0U] 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_x[0U];
    __Vfunc_kind__119__dn = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
    __Vfunc_kind__119__x = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x
        [0U];
    __Vfunc_kind__119__e = (0xffU & (__Vfunc_kind__119__x 
                                     >> 0x17U));
    __Vfunc_kind__119__f = (0x7fffffU & __Vfunc_kind__119__x);
    __Vfunc_kind__119__Vfuncout = ((0xffU == (IData)(__Vfunc_kind__119__e))
                                    ? ((0U == __Vfunc_kind__119__f)
                                        ? 2U : ((0x400000U 
                                                 & __Vfunc_kind__119__f)
                                                 ? 4U
                                                 : 3U))
                                    : ((0U == (IData)(__Vfunc_kind__119__e))
                                        ? ((0U == __Vfunc_kind__119__f)
                                            ? 0U : 
                                           ((IData)(__Vfunc_kind__119__dn)
                                             ? 0U : 5U))
                                        : 1U));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx[0U] 
        = __Vfunc_kind__119__Vfuncout;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x[1U] 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_x[1U];
    __Vfunc_kind__119__dn = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
    __Vfunc_kind__119__x = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x
        [1U];
    __Vfunc_kind__119__e = (0xffU & (__Vfunc_kind__119__x 
                                     >> 0x17U));
    __Vfunc_kind__119__f = (0x7fffffU & __Vfunc_kind__119__x);
    __Vfunc_kind__119__Vfuncout = ((0xffU == (IData)(__Vfunc_kind__119__e))
                                    ? ((0U == __Vfunc_kind__119__f)
                                        ? 2U : ((0x400000U 
                                                 & __Vfunc_kind__119__f)
                                                 ? 4U
                                                 : 3U))
                                    : ((0U == (IData)(__Vfunc_kind__119__e))
                                        ? ((0U == __Vfunc_kind__119__f)
                                            ? 0U : 
                                           ((IData)(__Vfunc_kind__119__dn)
                                             ? 0U : 5U))
                                        : 1U));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx[1U] 
        = __Vfunc_kind__119__Vfuncout;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x[2U] 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_x[2U];
    __Vfunc_kind__119__dn = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
    __Vfunc_kind__119__x = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x
        [2U];
    __Vfunc_kind__119__e = (0xffU & (__Vfunc_kind__119__x 
                                     >> 0x17U));
    __Vfunc_kind__119__f = (0x7fffffU & __Vfunc_kind__119__x);
    __Vfunc_kind__119__Vfuncout = ((0xffU == (IData)(__Vfunc_kind__119__e))
                                    ? ((0U == __Vfunc_kind__119__f)
                                        ? 2U : ((0x400000U 
                                                 & __Vfunc_kind__119__f)
                                                 ? 4U
                                                 : 3U))
                                    : ((0U == (IData)(__Vfunc_kind__119__e))
                                        ? ((0U == __Vfunc_kind__119__f)
                                            ? 0U : 
                                           ((IData)(__Vfunc_kind__119__dn)
                                             ? 0U : 5U))
                                        : 1U));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx[2U] 
        = __Vfunc_kind__119__Vfuncout;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x[3U] 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_x[3U];
    __Vfunc_kind__119__dn = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
    __Vfunc_kind__119__x = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x
        [3U];
    __Vfunc_kind__119__e = (0xffU & (__Vfunc_kind__119__x 
                                     >> 0x17U));
    __Vfunc_kind__119__f = (0x7fffffU & __Vfunc_kind__119__x);
    __Vfunc_kind__119__Vfuncout = ((0xffU == (IData)(__Vfunc_kind__119__e))
                                    ? ((0U == __Vfunc_kind__119__f)
                                        ? 2U : ((0x400000U 
                                                 & __Vfunc_kind__119__f)
                                                 ? 4U
                                                 : 3U))
                                    : ((0U == (IData)(__Vfunc_kind__119__e))
                                        ? ((0U == __Vfunc_kind__119__f)
                                            ? 0U : 
                                           ((IData)(__Vfunc_kind__119__dn)
                                             ? 0U : 5U))
                                        : 1U));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx[3U] 
        = __Vfunc_kind__119__Vfuncout;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__y[0U] 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_y[0U];
    __Vfunc_kind__120__dn = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
    __Vfunc_kind__120__x = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__y
        [0U];
    __Vfunc_kind__120__e = (0xffU & (__Vfunc_kind__120__x 
                                     >> 0x17U));
    __Vfunc_kind__120__f = (0x7fffffU & __Vfunc_kind__120__x);
    vlSelf->__Vfunc_kind__120__Vfuncout = ((0xffU == (IData)(__Vfunc_kind__120__e))
                                            ? ((0U 
                                                == __Vfunc_kind__120__f)
                                                ? 2U
                                                : (
                                                   (0x400000U 
                                                    & __Vfunc_kind__120__f)
                                                    ? 4U
                                                    : 3U))
                                            : ((0U 
                                                == (IData)(__Vfunc_kind__120__e))
                                                ? (
                                                   (0U 
                                                    == __Vfunc_kind__120__f)
                                                    ? 0U
                                                    : 
                                                   ((IData)(__Vfunc_kind__120__dn)
                                                     ? 0U
                                                     : 5U))
                                                : 1U));
}
