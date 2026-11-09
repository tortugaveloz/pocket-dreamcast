// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See VTOP.h for the primary calling header

#include "VTOP__pch.h"
#include "VTOP___024root.h"

VL_INLINE_OPT void VTOP___024root___ico_sequent__TOP__0(VTOP___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    VTOP__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    VTOP___024root___ico_sequent__TOP__0\n"); );
    // Init
    CData/*2:0*/ sh4_fpu_fma__DOT__ka;
    sh4_fpu_fma__DOT__ka = 0;
    CData/*2:0*/ sh4_fpu_fma__DOT__kb;
    sh4_fpu_fma__DOT__kb = 0;
    CData/*2:0*/ __Vfunc_sh4_fpu_fma__DOT__kind__0__Vfuncout;
    __Vfunc_sh4_fpu_fma__DOT__kind__0__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_sh4_fpu_fma__DOT__kind__0__x;
    __Vfunc_sh4_fpu_fma__DOT__kind__0__x = 0;
    CData/*0:0*/ __Vfunc_sh4_fpu_fma__DOT__kind__0__dn;
    __Vfunc_sh4_fpu_fma__DOT__kind__0__dn = 0;
    CData/*7:0*/ __Vfunc_sh4_fpu_fma__DOT__kind__0__e;
    __Vfunc_sh4_fpu_fma__DOT__kind__0__e = 0;
    IData/*22:0*/ __Vfunc_sh4_fpu_fma__DOT__kind__0__f;
    __Vfunc_sh4_fpu_fma__DOT__kind__0__f = 0;
    CData/*2:0*/ __Vfunc_sh4_fpu_fma__DOT__kind__1__Vfuncout;
    __Vfunc_sh4_fpu_fma__DOT__kind__1__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_sh4_fpu_fma__DOT__kind__1__x;
    __Vfunc_sh4_fpu_fma__DOT__kind__1__x = 0;
    CData/*0:0*/ __Vfunc_sh4_fpu_fma__DOT__kind__1__dn;
    __Vfunc_sh4_fpu_fma__DOT__kind__1__dn = 0;
    CData/*7:0*/ __Vfunc_sh4_fpu_fma__DOT__kind__1__e;
    __Vfunc_sh4_fpu_fma__DOT__kind__1__e = 0;
    IData/*22:0*/ __Vfunc_sh4_fpu_fma__DOT__kind__1__f;
    __Vfunc_sh4_fpu_fma__DOT__kind__1__f = 0;
    // Body
    if ((0U == (IData)(vlSelf->in_op))) {
        vlSelf->sh4_fpu_fma__DOT__pa = vlSelf->in_b;
        vlSelf->sh4_fpu_fma__DOT__pb = 0x3f800000U;
        vlSelf->sh4_fpu_fma__DOT__cc = vlSelf->in_a;
        vlSelf->sh4_fpu_fma__DOT__has_c = 1U;
    } else if ((1U == (IData)(vlSelf->in_op))) {
        vlSelf->sh4_fpu_fma__DOT__pa = (((~ (vlSelf->in_b 
                                             >> 0x1fU)) 
                                         << 0x1fU) 
                                        | (0x7fffffffU 
                                           & vlSelf->in_b));
        vlSelf->sh4_fpu_fma__DOT__pb = 0x3f800000U;
        vlSelf->sh4_fpu_fma__DOT__cc = vlSelf->in_a;
        vlSelf->sh4_fpu_fma__DOT__has_c = 1U;
    } else if ((2U == (IData)(vlSelf->in_op))) {
        vlSelf->sh4_fpu_fma__DOT__pa = vlSelf->in_a;
        vlSelf->sh4_fpu_fma__DOT__pb = vlSelf->in_b;
        vlSelf->sh4_fpu_fma__DOT__cc = 0U;
        vlSelf->sh4_fpu_fma__DOT__has_c = 0U;
    } else {
        vlSelf->sh4_fpu_fma__DOT__pa = vlSelf->in_a;
        vlSelf->sh4_fpu_fma__DOT__pb = vlSelf->in_b;
        vlSelf->sh4_fpu_fma__DOT__cc = vlSelf->in_c;
        vlSelf->sh4_fpu_fma__DOT__has_c = 1U;
    }
    __Vfunc_sh4_fpu_fma__DOT__kind__0__dn = vlSelf->in_dn;
    __Vfunc_sh4_fpu_fma__DOT__kind__0__x = vlSelf->sh4_fpu_fma__DOT__pa;
    __Vfunc_sh4_fpu_fma__DOT__kind__0__e = (0xffU & 
                                            (__Vfunc_sh4_fpu_fma__DOT__kind__0__x 
                                             >> 0x17U));
    __Vfunc_sh4_fpu_fma__DOT__kind__0__f = (0x7fffffU 
                                            & __Vfunc_sh4_fpu_fma__DOT__kind__0__x);
    __Vfunc_sh4_fpu_fma__DOT__kind__0__Vfuncout = (
                                                   (0xffU 
                                                    == (IData)(__Vfunc_sh4_fpu_fma__DOT__kind__0__e))
                                                    ? 
                                                   ((0U 
                                                     == __Vfunc_sh4_fpu_fma__DOT__kind__0__f)
                                                     ? 2U
                                                     : 
                                                    ((0x400000U 
                                                      & __Vfunc_sh4_fpu_fma__DOT__kind__0__f)
                                                      ? 4U
                                                      : 3U))
                                                    : 
                                                   ((0U 
                                                     == (IData)(__Vfunc_sh4_fpu_fma__DOT__kind__0__e))
                                                     ? 
                                                    ((0U 
                                                      == __Vfunc_sh4_fpu_fma__DOT__kind__0__f)
                                                      ? 0U
                                                      : 
                                                     ((IData)(__Vfunc_sh4_fpu_fma__DOT__kind__0__dn)
                                                       ? 0U
                                                       : 5U))
                                                     : 1U));
    sh4_fpu_fma__DOT__ka = __Vfunc_sh4_fpu_fma__DOT__kind__0__Vfuncout;
    __Vfunc_sh4_fpu_fma__DOT__kind__1__dn = vlSelf->in_dn;
    __Vfunc_sh4_fpu_fma__DOT__kind__1__x = vlSelf->sh4_fpu_fma__DOT__pb;
    __Vfunc_sh4_fpu_fma__DOT__kind__1__e = (0xffU & 
                                            (__Vfunc_sh4_fpu_fma__DOT__kind__1__x 
                                             >> 0x17U));
    __Vfunc_sh4_fpu_fma__DOT__kind__1__f = (0x7fffffU 
                                            & __Vfunc_sh4_fpu_fma__DOT__kind__1__x);
    __Vfunc_sh4_fpu_fma__DOT__kind__1__Vfuncout = (
                                                   (0xffU 
                                                    == (IData)(__Vfunc_sh4_fpu_fma__DOT__kind__1__e))
                                                    ? 
                                                   ((0U 
                                                     == __Vfunc_sh4_fpu_fma__DOT__kind__1__f)
                                                     ? 2U
                                                     : 
                                                    ((0x400000U 
                                                      & __Vfunc_sh4_fpu_fma__DOT__kind__1__f)
                                                      ? 4U
                                                      : 3U))
                                                    : 
                                                   ((0U 
                                                     == (IData)(__Vfunc_sh4_fpu_fma__DOT__kind__1__e))
                                                     ? 
                                                    ((0U 
                                                      == __Vfunc_sh4_fpu_fma__DOT__kind__1__f)
                                                      ? 0U
                                                      : 
                                                     ((IData)(__Vfunc_sh4_fpu_fma__DOT__kind__1__dn)
                                                       ? 0U
                                                       : 5U))
                                                     : 1U));
    sh4_fpu_fma__DOT__kb = __Vfunc_sh4_fpu_fma__DOT__kind__1__Vfuncout;
    vlSelf->sh4_fpu_fma__DOT__kc = ((IData)(vlSelf->sh4_fpu_fma__DOT__has_c)
                                     ? ([&]() {
                vlSelf->__Vfunc_sh4_fpu_fma__DOT__kind__2__dn 
                    = vlSelf->in_dn;
                vlSelf->__Vfunc_sh4_fpu_fma__DOT__kind__2__x 
                    = vlSelf->sh4_fpu_fma__DOT__cc;
                vlSelf->__Vfunc_sh4_fpu_fma__DOT__kind__2__e 
                    = (0xffU & (vlSelf->__Vfunc_sh4_fpu_fma__DOT__kind__2__x 
                                >> 0x17U));
                vlSelf->__Vfunc_sh4_fpu_fma__DOT__kind__2__f 
                    = (0x7fffffU & vlSelf->__Vfunc_sh4_fpu_fma__DOT__kind__2__x);
                vlSelf->__Vfunc_sh4_fpu_fma__DOT__kind__2__Vfuncout 
                    = ((0xffU == (IData)(vlSelf->__Vfunc_sh4_fpu_fma__DOT__kind__2__e))
                        ? ((0U == vlSelf->__Vfunc_sh4_fpu_fma__DOT__kind__2__f)
                            ? 2U : ((0x400000U & vlSelf->__Vfunc_sh4_fpu_fma__DOT__kind__2__f)
                                     ? 4U : 3U)) : 
                       ((0U == (IData)(vlSelf->__Vfunc_sh4_fpu_fma__DOT__kind__2__e))
                         ? ((0U == vlSelf->__Vfunc_sh4_fpu_fma__DOT__kind__2__f)
                             ? 0U : ((IData)(vlSelf->__Vfunc_sh4_fpu_fma__DOT__kind__2__dn)
                                      ? 0U : 5U)) : 1U));
            }(), (IData)(vlSelf->__Vfunc_sh4_fpu_fma__DOT__kind__2__Vfuncout))
                                     : 0U);
    vlSelf->sh4_fpu_fma__DOT__sp_s = ((vlSelf->sh4_fpu_fma__DOT__pa 
                                       ^ vlSelf->sh4_fpu_fma__DOT__pb) 
                                      >> 0x1fU);
    vlSelf->sh4_fpu_fma__DOT__sc_s = (vlSelf->sh4_fpu_fma__DOT__cc 
                                      >> 0x1fU);
    vlSelf->sh4_fpu_fma__DOT__sp_v = 1U;
    vlSelf->sh4_fpu_fma__DOT__sp_res = 0U;
    vlSelf->sh4_fpu_fma__DOT__sp_fl = 0U;
    if ((((4U == (IData)(sh4_fpu_fma__DOT__ka)) | (4U 
                                                   == (IData)(sh4_fpu_fma__DOT__kb))) 
         | (4U == (IData)(vlSelf->sh4_fpu_fma__DOT__kc)))) {
        vlSelf->sh4_fpu_fma__DOT__sp_res = 0x7fbfffffU;
        vlSelf->sh4_fpu_fma__DOT__sp_fl = (0x10U | (IData)(vlSelf->sh4_fpu_fma__DOT__sp_fl));
    } else if ((((3U == (IData)(sh4_fpu_fma__DOT__ka)) 
                 | (3U == (IData)(sh4_fpu_fma__DOT__kb))) 
                | (3U == (IData)(vlSelf->sh4_fpu_fma__DOT__kc)))) {
        vlSelf->sh4_fpu_fma__DOT__sp_res = 0x7fbfffffU;
    } else if ((((5U == (IData)(sh4_fpu_fma__DOT__ka)) 
                 | (5U == (IData)(sh4_fpu_fma__DOT__kb))) 
                | (5U == (IData)(vlSelf->sh4_fpu_fma__DOT__kc)))) {
        vlSelf->sh4_fpu_fma__DOT__sp_fl = (0x20U | (IData)(vlSelf->sh4_fpu_fma__DOT__sp_fl));
    } else if ((((2U == (IData)(sh4_fpu_fma__DOT__ka)) 
                 & (0U == (IData)(sh4_fpu_fma__DOT__kb))) 
                | ((0U == (IData)(sh4_fpu_fma__DOT__ka)) 
                   & (2U == (IData)(sh4_fpu_fma__DOT__kb))))) {
        vlSelf->sh4_fpu_fma__DOT__sp_res = 0x7fbfffffU;
        vlSelf->sh4_fpu_fma__DOT__sp_fl = (0x10U | (IData)(vlSelf->sh4_fpu_fma__DOT__sp_fl));
    } else if (((2U == (IData)(sh4_fpu_fma__DOT__ka)) 
                | (2U == (IData)(sh4_fpu_fma__DOT__kb)))) {
        if (((2U == (IData)(vlSelf->sh4_fpu_fma__DOT__kc)) 
             & ((IData)(vlSelf->sh4_fpu_fma__DOT__sc_s) 
                != (IData)(vlSelf->sh4_fpu_fma__DOT__sp_s)))) {
            vlSelf->sh4_fpu_fma__DOT__sp_res = 0x7fbfffffU;
            vlSelf->sh4_fpu_fma__DOT__sp_fl = (0x10U 
                                               | (IData)(vlSelf->sh4_fpu_fma__DOT__sp_fl));
        } else {
            vlSelf->sh4_fpu_fma__DOT__sp_res = (0x7f800000U 
                                                | ((IData)(vlSelf->sh4_fpu_fma__DOT__sp_s) 
                                                   << 0x1fU));
        }
    } else if ((2U == (IData)(vlSelf->sh4_fpu_fma__DOT__kc))) {
        vlSelf->sh4_fpu_fma__DOT__sp_res = (0x7f800000U 
                                            | ((IData)(vlSelf->sh4_fpu_fma__DOT__sc_s) 
                                               << 0x1fU));
    } else if (((0U == (IData)(sh4_fpu_fma__DOT__ka)) 
                | (0U == (IData)(sh4_fpu_fma__DOT__kb)))) {
        vlSelf->sh4_fpu_fma__DOT__sp_res = ((IData)(vlSelf->sh4_fpu_fma__DOT__has_c)
                                             ? ((0U 
                                                 == (IData)(vlSelf->sh4_fpu_fma__DOT__kc))
                                                 ? 
                                                (((IData)(vlSelf->sh4_fpu_fma__DOT__sp_s) 
                                                  & (IData)(vlSelf->sh4_fpu_fma__DOT__sc_s)) 
                                                 << 0x1fU)
                                                 : vlSelf->sh4_fpu_fma__DOT__cc)
                                             : ((IData)(vlSelf->sh4_fpu_fma__DOT__sp_s) 
                                                << 0x1fU));
    } else {
        vlSelf->sh4_fpu_fma__DOT__sp_v = 0U;
    }
}

void VTOP___024root___eval_ico(VTOP___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    VTOP__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    VTOP___024root___eval_ico\n"); );
    // Body
    if ((1ULL & vlSelf->__VicoTriggered.word(0U))) {
        VTOP___024root___ico_sequent__TOP__0(vlSelf);
    }
}

void VTOP___024root___eval_triggers__ico(VTOP___024root* vlSelf);

bool VTOP___024root___eval_phase__ico(VTOP___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    VTOP__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    VTOP___024root___eval_phase__ico\n"); );
    // Init
    CData/*0:0*/ __VicoExecute;
    // Body
    VTOP___024root___eval_triggers__ico(vlSelf);
    __VicoExecute = vlSelf->__VicoTriggered.any();
    if (__VicoExecute) {
        VTOP___024root___eval_ico(vlSelf);
    }
    return (__VicoExecute);
}

void VTOP___024root___eval_act(VTOP___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    VTOP__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    VTOP___024root___eval_act\n"); );
}

VL_INLINE_OPT void VTOP___024root___nba_sequent__TOP__0(VTOP___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    VTOP__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    VTOP___024root___nba_sequent__TOP__0\n"); );
    // Init
    SData/*9:0*/ sh4_fpu_fma__DOT__dd_a;
    sh4_fpu_fma__DOT__dd_a = 0;
    SData/*9:0*/ sh4_fpu_fma__DOT__dd_b;
    sh4_fpu_fma__DOT__dd_b = 0;
    VlWide<4>/*99:0*/ sh4_fpu_fma__DOT__s100;
    VL_ZERO_W(100, sh4_fpu_fma__DOT__s100);
    VlWide<4>/*99:0*/ sh4_fpu_fma__DOT__lost_mask;
    VL_ZERO_W(100, sh4_fpu_fma__DOT__lost_mask);
    IData/*23:0*/ sh4_fpu_fma__DOT__m24;
    sh4_fpu_fma__DOT__m24 = 0;
    IData/*23:0*/ sh4_fpu_fma__DOT__mr;
    sh4_fpu_fma__DOT__mr = 0;
    CData/*0:0*/ sh4_fpu_fma__DOT__guard;
    sh4_fpu_fma__DOT__guard = 0;
    CData/*0:0*/ sh4_fpu_fma__DOT__sticky;
    sh4_fpu_fma__DOT__sticky = 0;
    CData/*0:0*/ sh4_fpu_fma__DOT__up;
    sh4_fpu_fma__DOT__up = 0;
    CData/*0:0*/ sh4_fpu_fma__DOT__carry;
    sh4_fpu_fma__DOT__carry = 0;
    SData/*9:0*/ sh4_fpu_fma__DOT__ex6;
    sh4_fpu_fma__DOT__ex6 = 0;
    IData/*31:0*/ sh4_fpu_fma__DOT__unnamedblk1__DOT__i;
    sh4_fpu_fma__DOT__unnamedblk1__DOT__i = 0;
    VlWide<4>/*127:0*/ __Vtemp_6;
    VlWide<4>/*127:0*/ __Vtemp_8;
    VlWide<4>/*127:0*/ __Vtemp_9;
    VlWide<4>/*127:0*/ __Vtemp_17;
    VlWide<4>/*127:0*/ __Vtemp_19;
    VlWide<4>/*127:0*/ __Vtemp_20;
    // Body
    vlSelf->sh4_fpu_fma__DOT__d3b = vlSelf->sh4_fpu_fma__DOT__d3;
    vlSelf->sh4_fpu_fma__DOT__rm6a = vlSelf->sh4_fpu_fma__DOT__rm5;
    vlSelf->out_v = ((IData)(vlSelf->sh4_fpu_fma__DOT__v6a) 
                     & (~ (IData)(vlSelf->rst)));
    vlSelf->sh4_fpu_fma__DOT__sl6a = vlSelf->sh4_fpu_fma__DOT__sl5;
    if (vlSelf->sh4_fpu_fma__DOT__sp6a) {
        vlSelf->out_flags = vlSelf->sh4_fpu_fma__DOT__spfl6a;
        vlSelf->out_res = vlSelf->sh4_fpu_fma__DOT__spres6a;
    } else {
        vlSelf->out_flags = vlSelf->sh4_fpu_fma__DOT__fl6;
        vlSelf->out_res = vlSelf->sh4_fpu_fma__DOT__res6;
    }
    vlSelf->sh4_fpu_fma__DOT__s3b = ((IData)(vlSelf->sh4_fpu_fma__DOT__cz3)
                                      ? 0ULL : ((IData)(vlSelf->sh4_fpu_fma__DOT__sw3)
                                                 ? vlSelf->sh4_fpu_fma__DOT__pn3
                                                 : vlSelf->sh4_fpu_fma__DOT__cn3));
    vlSelf->sh4_fpu_fma__DOT__ex6a = vlSelf->sh4_fpu_fma__DOT__ex5;
    vlSelf->sh4_fpu_fma__DOT__zero6a = vlSelf->sh4_fpu_fma__DOT__zero5;
    vlSelf->sh4_fpu_fma__DOT__sticky6a = (0U != ((vlSelf->sh4_fpu_fma__DOT__dn5[0U] 
                                                  | vlSelf->sh4_fpu_fma__DOT__dn5[1U]) 
                                                 | (0xfffU 
                                                    & vlSelf->sh4_fpu_fma__DOT__dn5[2U])));
    vlSelf->sh4_fpu_fma__DOT__guard6a = (1U & (vlSelf->sh4_fpu_fma__DOT__dn5[2U] 
                                               >> 0xcU));
    vlSelf->sh4_fpu_fma__DOT__m24_6a = (0xffffffU & 
                                        ((vlSelf->sh4_fpu_fma__DOT__dn5[3U] 
                                          << 0x13U) 
                                         | (vlSelf->sh4_fpu_fma__DOT__dn5[2U] 
                                            >> 0xdU)));
    vlSelf->sh4_fpu_fma__DOT__d3 = (VL_LTS_III(10, 0x78U, (IData)(vlSelf->sh4_fpu_fma__DOT__dd))
                                     ? 0x78U : (0x7fU 
                                                & (IData)(vlSelf->sh4_fpu_fma__DOT__dd)));
    vlSelf->sh4_fpu_fma__DOT__rm5 = vlSelf->sh4_fpu_fma__DOT__rm5a;
    vlSelf->sh4_fpu_fma__DOT__v6a = ((IData)(vlSelf->sh4_fpu_fma__DOT__v5) 
                                     & (~ (IData)(vlSelf->rst)));
    vlSelf->sh4_fpu_fma__DOT__sl5 = vlSelf->sh4_fpu_fma__DOT__sl5a;
    vlSelf->sh4_fpu_fma__DOT__spfl6a = vlSelf->sh4_fpu_fma__DOT__spfl5;
    vlSelf->sh4_fpu_fma__DOT__spres6a = vlSelf->sh4_fpu_fma__DOT__spres5;
    vlSelf->sh4_fpu_fma__DOT__sp6a = vlSelf->sh4_fpu_fma__DOT__sp5;
    vlSelf->sh4_fpu_fma__DOT__cz3 = vlSelf->sh4_fpu_fma__DOT__cz3a;
    vlSelf->sh4_fpu_fma__DOT__ex5 = (0x3ffU & (((IData)(1U) 
                                                + (IData)(vlSelf->sh4_fpu_fma__DOT__el5a)) 
                                               - (IData)(vlSelf->sh4_fpu_fma__DOT__lz5a)));
    vlSelf->sh4_fpu_fma__DOT__zero5 = (0U == (((vlSelf->sh4_fpu_fma__DOT__d5a[0U] 
                                                | vlSelf->sh4_fpu_fma__DOT__d5a[1U]) 
                                               | vlSelf->sh4_fpu_fma__DOT__d5a[2U]) 
                                              | vlSelf->sh4_fpu_fma__DOT__d5a[3U]));
    sh4_fpu_fma__DOT__m24 = vlSelf->sh4_fpu_fma__DOT__m24_6a;
    sh4_fpu_fma__DOT__guard = vlSelf->sh4_fpu_fma__DOT__guard6a;
    sh4_fpu_fma__DOT__sticky = vlSelf->sh4_fpu_fma__DOT__sticky6a;
    sh4_fpu_fma__DOT__up = (((~ (IData)(vlSelf->sh4_fpu_fma__DOT__rm6a)) 
                             & (IData)(sh4_fpu_fma__DOT__guard)) 
                            & ((IData)(sh4_fpu_fma__DOT__sticky) 
                               | sh4_fpu_fma__DOT__m24));
    sh4_fpu_fma__DOT__carry = (1U & ((sh4_fpu_fma__DOT__m24 
                                      + (IData)(sh4_fpu_fma__DOT__up)) 
                                     >> 0x18U));
    sh4_fpu_fma__DOT__mr = (0xffffffU & (sh4_fpu_fma__DOT__m24 
                                         + (IData)(sh4_fpu_fma__DOT__up)));
    if (sh4_fpu_fma__DOT__carry) {
        sh4_fpu_fma__DOT__ex6 = (0x3ffU & ((IData)(1U) 
                                           + (IData)(vlSelf->sh4_fpu_fma__DOT__ex6a)));
        sh4_fpu_fma__DOT__mr = 0x800000U;
    } else {
        sh4_fpu_fma__DOT__ex6 = (0x3ffU & (IData)(vlSelf->sh4_fpu_fma__DOT__ex6a));
    }
    vlSelf->sh4_fpu_fma__DOT__fl6 = 0U;
    vlSelf->sh4_fpu_fma__DOT__res6 = 0U;
    if (vlSelf->sh4_fpu_fma__DOT__zero6a) {
        vlSelf->sh4_fpu_fma__DOT__res6 = 0U;
    } else if (VL_GTES_III(32, 0U, VL_EXTENDS_II(32,10, (IData)(sh4_fpu_fma__DOT__ex6)))) {
        vlSelf->sh4_fpu_fma__DOT__res6 = ((IData)(vlSelf->sh4_fpu_fma__DOT__sl6a) 
                                          << 0x1fU);
        vlSelf->sh4_fpu_fma__DOT__fl6 = (3U | (IData)(vlSelf->sh4_fpu_fma__DOT__fl6));
    } else if (VL_LTES_III(32, 0xffU, VL_EXTENDS_II(32,10, (IData)(sh4_fpu_fma__DOT__ex6)))) {
        vlSelf->sh4_fpu_fma__DOT__res6 = ((IData)(vlSelf->sh4_fpu_fma__DOT__rm6a)
                                           ? (0x7f7fffffU 
                                              | ((IData)(vlSelf->sh4_fpu_fma__DOT__sl6a) 
                                                 << 0x1fU))
                                           : (0x7f800000U 
                                              | ((IData)(vlSelf->sh4_fpu_fma__DOT__sl6a) 
                                                 << 0x1fU)));
        vlSelf->sh4_fpu_fma__DOT__fl6 = (4U | (IData)(vlSelf->sh4_fpu_fma__DOT__fl6));
        vlSelf->sh4_fpu_fma__DOT__fl6 = (1U | (IData)(vlSelf->sh4_fpu_fma__DOT__fl6));
    } else {
        vlSelf->sh4_fpu_fma__DOT__res6 = (((IData)(vlSelf->sh4_fpu_fma__DOT__sl6a) 
                                           << 0x1fU) 
                                          | ((0x7f800000U 
                                              & ((IData)(sh4_fpu_fma__DOT__ex6) 
                                                 << 0x17U)) 
                                             | (0x7fffffU 
                                                & sh4_fpu_fma__DOT__mr)));
        vlSelf->sh4_fpu_fma__DOT__fl6 = ((0x3eU & (IData)(vlSelf->sh4_fpu_fma__DOT__fl6)) 
                                         | ((IData)(sh4_fpu_fma__DOT__guard) 
                                            | (IData)(sh4_fpu_fma__DOT__sticky)));
    }
    VL_SHIFTL_WWI(101,101,7, __Vtemp_6, vlSelf->sh4_fpu_fma__DOT__d5a, (IData)(vlSelf->sh4_fpu_fma__DOT__lz5a));
    vlSelf->sh4_fpu_fma__DOT__dn5[0U] = __Vtemp_6[0U];
    vlSelf->sh4_fpu_fma__DOT__dn5[1U] = __Vtemp_6[1U];
    vlSelf->sh4_fpu_fma__DOT__dn5[2U] = __Vtemp_6[2U];
    vlSelf->sh4_fpu_fma__DOT__dn5[3U] = (0x1fU & __Vtemp_6[3U]);
    vlSelf->sh4_fpu_fma__DOT__rm5a = vlSelf->sh4_fpu_fma__DOT__rm4b;
    vlSelf->sh4_fpu_fma__DOT__v5 = ((IData)(vlSelf->sh4_fpu_fma__DOT__v5a) 
                                    & (~ (IData)(vlSelf->rst)));
    vlSelf->sh4_fpu_fma__DOT__sl5a = vlSelf->sh4_fpu_fma__DOT__sl4b;
    vlSelf->sh4_fpu_fma__DOT__spfl5 = vlSelf->sh4_fpu_fma__DOT__spfl5a;
    vlSelf->sh4_fpu_fma__DOT__spres5 = vlSelf->sh4_fpu_fma__DOT__spres5a;
    vlSelf->sh4_fpu_fma__DOT__sp5 = vlSelf->sh4_fpu_fma__DOT__sp5a;
    vlSelf->sh4_fpu_fma__DOT__cz3a = vlSelf->sh4_fpu_fma__DOT__cz2;
    vlSelf->sh4_fpu_fma__DOT__el5a = vlSelf->sh4_fpu_fma__DOT__el4b;
    vlSelf->sh4_fpu_fma__DOT__lz5a = vlSelf->sh4_fpu_fma__DOT__lz;
    vlSelf->sh4_fpu_fma__DOT__d5a[0U] = vlSelf->sh4_fpu_fma__DOT__d4b[0U];
    vlSelf->sh4_fpu_fma__DOT__d5a[1U] = vlSelf->sh4_fpu_fma__DOT__d4b[1U];
    vlSelf->sh4_fpu_fma__DOT__d5a[2U] = vlSelf->sh4_fpu_fma__DOT__d4b[2U];
    vlSelf->sh4_fpu_fma__DOT__d5a[3U] = vlSelf->sh4_fpu_fma__DOT__d4b[3U];
    vlSelf->sh4_fpu_fma__DOT__rm4b = vlSelf->sh4_fpu_fma__DOT__rm4;
    vlSelf->sh4_fpu_fma__DOT__v5a = ((IData)(vlSelf->sh4_fpu_fma__DOT__v4b) 
                                     & (~ (IData)(vlSelf->rst)));
    vlSelf->sh4_fpu_fma__DOT__sl4b = vlSelf->sh4_fpu_fma__DOT__sl4;
    vlSelf->sh4_fpu_fma__DOT__spfl5a = vlSelf->sh4_fpu_fma__DOT__spfl4b;
    vlSelf->sh4_fpu_fma__DOT__spres5a = vlSelf->sh4_fpu_fma__DOT__spres4b;
    vlSelf->sh4_fpu_fma__DOT__sp5a = vlSelf->sh4_fpu_fma__DOT__sp4b;
    vlSelf->sh4_fpu_fma__DOT__cz2 = vlSelf->sh4_fpu_fma__DOT__cz1;
    vlSelf->sh4_fpu_fma__DOT__el4b = vlSelf->sh4_fpu_fma__DOT__el4;
    VL_SUB_W(4, __Vtemp_8, vlSelf->sh4_fpu_fma__DOT__ll4, vlSelf->sh4_fpu_fma__DOT__ss4);
    VL_ADD_W(4, __Vtemp_9, vlSelf->sh4_fpu_fma__DOT__ll4, vlSelf->sh4_fpu_fma__DOT__ss4);
    if (vlSelf->sh4_fpu_fma__DOT__eff4) {
        vlSelf->sh4_fpu_fma__DOT__d4b[0U] = __Vtemp_8[0U];
        vlSelf->sh4_fpu_fma__DOT__d4b[1U] = __Vtemp_8[1U];
        vlSelf->sh4_fpu_fma__DOT__d4b[2U] = __Vtemp_8[2U];
        vlSelf->sh4_fpu_fma__DOT__d4b[3U] = (0x1fU 
                                             & __Vtemp_8[3U]);
    } else {
        vlSelf->sh4_fpu_fma__DOT__d4b[0U] = __Vtemp_9[0U];
        vlSelf->sh4_fpu_fma__DOT__d4b[1U] = __Vtemp_9[1U];
        vlSelf->sh4_fpu_fma__DOT__d4b[2U] = __Vtemp_9[2U];
        vlSelf->sh4_fpu_fma__DOT__d4b[3U] = (0x1fU 
                                             & __Vtemp_9[3U]);
    }
    vlSelf->sh4_fpu_fma__DOT__rm4 = vlSelf->sh4_fpu_fma__DOT__rm3b;
    vlSelf->sh4_fpu_fma__DOT__v4b = ((IData)(vlSelf->sh4_fpu_fma__DOT__v4) 
                                     & (~ (IData)(vlSelf->rst)));
    vlSelf->sh4_fpu_fma__DOT__sl4 = vlSelf->sh4_fpu_fma__DOT__sl3b;
    vlSelf->sh4_fpu_fma__DOT__spfl4b = vlSelf->sh4_fpu_fma__DOT__spfl4;
    vlSelf->sh4_fpu_fma__DOT__spres4b = vlSelf->sh4_fpu_fma__DOT__spres4;
    vlSelf->sh4_fpu_fma__DOT__sp4b = vlSelf->sh4_fpu_fma__DOT__sp4;
    vlSelf->sh4_fpu_fma__DOT__cz1 = (0U == (IData)(vlSelf->sh4_fpu_fma__DOT__kc));
    vlSelf->sh4_fpu_fma__DOT__el4 = vlSelf->sh4_fpu_fma__DOT__el3b;
    vlSelf->sh4_fpu_fma__DOT__lz = 0x65U;
    sh4_fpu_fma__DOT__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x64U, sh4_fpu_fma__DOT__unnamedblk1__DOT__i)) {
        if (((0x64U >= (0x7fU & sh4_fpu_fma__DOT__unnamedblk1__DOT__i)) 
             && (1U & (vlSelf->sh4_fpu_fma__DOT__d4b[
                       (3U & (sh4_fpu_fma__DOT__unnamedblk1__DOT__i 
                              >> 5U))] >> (0x1fU & sh4_fpu_fma__DOT__unnamedblk1__DOT__i))))) {
            vlSelf->sh4_fpu_fma__DOT__lz = (0x7fU & 
                                            ((IData)(0x64U) 
                                             - sh4_fpu_fma__DOT__unnamedblk1__DOT__i));
        }
        sh4_fpu_fma__DOT__unnamedblk1__DOT__i = ((IData)(1U) 
                                                 + sh4_fpu_fma__DOT__unnamedblk1__DOT__i);
    }
    vlSelf->sh4_fpu_fma__DOT__ss4[0U] = ((0xfffffffeU 
                                          & vlSelf->sh4_fpu_fma__DOT__ssh[0U]) 
                                         | (1U & (vlSelf->sh4_fpu_fma__DOT__ssh[0U] 
                                                  | (IData)(vlSelf->sh4_fpu_fma__DOT__stk))));
    vlSelf->sh4_fpu_fma__DOT__ss4[1U] = ((1U & vlSelf->sh4_fpu_fma__DOT__ssh[1U]) 
                                         | (0xfffffffeU 
                                            & vlSelf->sh4_fpu_fma__DOT__ssh[1U]));
    vlSelf->sh4_fpu_fma__DOT__ss4[2U] = ((1U & vlSelf->sh4_fpu_fma__DOT__ssh[2U]) 
                                         | (0xfffffffeU 
                                            & vlSelf->sh4_fpu_fma__DOT__ssh[2U]));
    vlSelf->sh4_fpu_fma__DOT__ss4[3U] = ((1U & vlSelf->sh4_fpu_fma__DOT__ssh[3U]) 
                                         | (0xeU & 
                                            vlSelf->sh4_fpu_fma__DOT__ssh[3U]));
    vlSelf->sh4_fpu_fma__DOT__eff4 = vlSelf->sh4_fpu_fma__DOT__eff3b;
    vlSelf->sh4_fpu_fma__DOT__ll4[0U] = 0U;
    vlSelf->sh4_fpu_fma__DOT__ll4[1U] = ((IData)(vlSelf->sh4_fpu_fma__DOT__l3b) 
                                         << 0x14U);
    vlSelf->sh4_fpu_fma__DOT__ll4[2U] = (((IData)(vlSelf->sh4_fpu_fma__DOT__l3b) 
                                          >> 0xcU) 
                                         | ((IData)(
                                                    (vlSelf->sh4_fpu_fma__DOT__l3b 
                                                     >> 0x20U)) 
                                            << 0x14U));
    vlSelf->sh4_fpu_fma__DOT__ll4[3U] = ((IData)((vlSelf->sh4_fpu_fma__DOT__l3b 
                                                  >> 0x20U)) 
                                         >> 0xcU);
    sh4_fpu_fma__DOT__s100[0U] = 0U;
    sh4_fpu_fma__DOT__s100[1U] = ((IData)(vlSelf->sh4_fpu_fma__DOT__s3b) 
                                  << 0x14U);
    sh4_fpu_fma__DOT__s100[2U] = (((IData)(vlSelf->sh4_fpu_fma__DOT__s3b) 
                                   >> 0xcU) | ((IData)(
                                                       (vlSelf->sh4_fpu_fma__DOT__s3b 
                                                        >> 0x20U)) 
                                               << 0x14U));
    sh4_fpu_fma__DOT__s100[3U] = ((IData)((vlSelf->sh4_fpu_fma__DOT__s3b 
                                           >> 0x20U)) 
                                  >> 0xcU);
    VL_SHIFTR_WWI(100,100,7, __Vtemp_17, sh4_fpu_fma__DOT__s100, (IData)(vlSelf->sh4_fpu_fma__DOT__d3b));
    vlSelf->sh4_fpu_fma__DOT__ssh[0U] = __Vtemp_17[0U];
    vlSelf->sh4_fpu_fma__DOT__ssh[1U] = __Vtemp_17[1U];
    vlSelf->sh4_fpu_fma__DOT__ssh[2U] = __Vtemp_17[2U];
    vlSelf->sh4_fpu_fma__DOT__ssh[3U] = (0xfU & __Vtemp_17[3U]);
    __Vtemp_19[0U] = 0xffffffffU;
    __Vtemp_19[1U] = 0xffffffffU;
    __Vtemp_19[2U] = 0xffffffffU;
    __Vtemp_19[3U] = 0xfU;
    VL_SHIFTL_WWI(100,100,7, __Vtemp_20, __Vtemp_19, (IData)(vlSelf->sh4_fpu_fma__DOT__d3b));
    sh4_fpu_fma__DOT__lost_mask[0U] = (~ __Vtemp_20[0U]);
    sh4_fpu_fma__DOT__lost_mask[1U] = (~ __Vtemp_20[1U]);
    sh4_fpu_fma__DOT__lost_mask[2U] = (~ __Vtemp_20[2U]);
    sh4_fpu_fma__DOT__lost_mask[3U] = (0xfU & (~ __Vtemp_20[3U]));
    vlSelf->sh4_fpu_fma__DOT__stk = (0U != ((((sh4_fpu_fma__DOT__s100[0U] 
                                               & sh4_fpu_fma__DOT__lost_mask[0U]) 
                                              | (sh4_fpu_fma__DOT__s100[1U] 
                                                 & sh4_fpu_fma__DOT__lost_mask[1U])) 
                                             | (sh4_fpu_fma__DOT__s100[2U] 
                                                & sh4_fpu_fma__DOT__lost_mask[2U])) 
                                            | (sh4_fpu_fma__DOT__s100[3U] 
                                               & sh4_fpu_fma__DOT__lost_mask[3U])));
    vlSelf->sh4_fpu_fma__DOT__rm3b = vlSelf->sh4_fpu_fma__DOT__rm3;
    vlSelf->sh4_fpu_fma__DOT__v4 = ((IData)(vlSelf->sh4_fpu_fma__DOT__v3b) 
                                    & (~ (IData)(vlSelf->rst)));
    if (vlSelf->sh4_fpu_fma__DOT__sw3) {
        vlSelf->sh4_fpu_fma__DOT__sl3b = vlSelf->sh4_fpu_fma__DOT__s_c3;
        vlSelf->sh4_fpu_fma__DOT__el3b = vlSelf->sh4_fpu_fma__DOT__ec3;
        vlSelf->sh4_fpu_fma__DOT__l3b = vlSelf->sh4_fpu_fma__DOT__cn3;
    } else {
        vlSelf->sh4_fpu_fma__DOT__sl3b = vlSelf->sh4_fpu_fma__DOT__s_p3;
        vlSelf->sh4_fpu_fma__DOT__el3b = vlSelf->sh4_fpu_fma__DOT__ep3;
        vlSelf->sh4_fpu_fma__DOT__l3b = vlSelf->sh4_fpu_fma__DOT__pn3;
    }
    vlSelf->sh4_fpu_fma__DOT__spfl4 = vlSelf->sh4_fpu_fma__DOT__spfl3b;
    vlSelf->sh4_fpu_fma__DOT__spres4 = vlSelf->sh4_fpu_fma__DOT__spres3b;
    vlSelf->sh4_fpu_fma__DOT__sp4 = vlSelf->sh4_fpu_fma__DOT__sp3b;
    vlSelf->sh4_fpu_fma__DOT__eff3b = ((IData)(vlSelf->sh4_fpu_fma__DOT__s_p3) 
                                       ^ (IData)(vlSelf->sh4_fpu_fma__DOT__s_c3));
    vlSelf->sh4_fpu_fma__DOT__rm3 = vlSelf->sh4_fpu_fma__DOT__rm3a;
    vlSelf->sh4_fpu_fma__DOT__v3b = ((IData)(vlSelf->sh4_fpu_fma__DOT__v3) 
                                     & (~ (IData)(vlSelf->rst)));
    vlSelf->sh4_fpu_fma__DOT__spfl3b = vlSelf->sh4_fpu_fma__DOT__spfl3;
    vlSelf->sh4_fpu_fma__DOT__spres3b = vlSelf->sh4_fpu_fma__DOT__spres3;
    vlSelf->sh4_fpu_fma__DOT__sp3b = vlSelf->sh4_fpu_fma__DOT__sp3;
    vlSelf->sh4_fpu_fma__DOT__ec3 = vlSelf->sh4_fpu_fma__DOT__ec3a;
    vlSelf->sh4_fpu_fma__DOT__ep3 = vlSelf->sh4_fpu_fma__DOT__ep3a;
    vlSelf->sh4_fpu_fma__DOT__s_p3 = vlSelf->sh4_fpu_fma__DOT__s_p3a;
    vlSelf->sh4_fpu_fma__DOT__s_c3 = vlSelf->sh4_fpu_fma__DOT__s_c3a;
    vlSelf->sh4_fpu_fma__DOT__sw3 = vlSelf->sh4_fpu_fma__DOT__swap;
    vlSelf->sh4_fpu_fma__DOT__cn3 = vlSelf->sh4_fpu_fma__DOT__cn3a;
    vlSelf->sh4_fpu_fma__DOT__pn3 = vlSelf->sh4_fpu_fma__DOT__pn3a;
    vlSelf->sh4_fpu_fma__DOT__rm3a = vlSelf->sh4_fpu_fma__DOT__rm2;
    vlSelf->sh4_fpu_fma__DOT__v3 = ((IData)(vlSelf->sh4_fpu_fma__DOT__v3a) 
                                    & (~ (IData)(vlSelf->rst)));
    vlSelf->sh4_fpu_fma__DOT__spfl3 = vlSelf->sh4_fpu_fma__DOT__spfl3a;
    vlSelf->sh4_fpu_fma__DOT__spres3 = vlSelf->sh4_fpu_fma__DOT__spres3a;
    vlSelf->sh4_fpu_fma__DOT__sp3 = vlSelf->sh4_fpu_fma__DOT__sp3a;
    vlSelf->sh4_fpu_fma__DOT__ec3a = vlSelf->sh4_fpu_fma__DOT__ec2;
    vlSelf->sh4_fpu_fma__DOT__ep3a = (0x3ffU & ((IData)(vlSelf->sh4_fpu_fma__DOT__ep2) 
                                                + (1U 
                                                   & (IData)(
                                                             (vlSelf->sh4_fpu_fma__DOT__pm2 
                                                              >> 0x2fU)))));
    vlSelf->sh4_fpu_fma__DOT__s_p3a = vlSelf->sh4_fpu_fma__DOT__s_p2;
    vlSelf->sh4_fpu_fma__DOT__s_c3a = vlSelf->sh4_fpu_fma__DOT__s_c2;
    vlSelf->sh4_fpu_fma__DOT__cn3a = ((QData)((IData)(vlSelf->sh4_fpu_fma__DOT__mc2)) 
                                      << 0x18U);
    vlSelf->sh4_fpu_fma__DOT__pn3a = ((1U & (IData)(
                                                    (vlSelf->sh4_fpu_fma__DOT__pm2 
                                                     >> 0x2fU)))
                                       ? vlSelf->sh4_fpu_fma__DOT__pm2
                                       : (0xfffffffffffeULL 
                                          & (vlSelf->sh4_fpu_fma__DOT__pm2 
                                             << 1U)));
    vlSelf->sh4_fpu_fma__DOT__rm2 = vlSelf->sh4_fpu_fma__DOT__rm1;
    vlSelf->sh4_fpu_fma__DOT__v3a = ((IData)(vlSelf->sh4_fpu_fma__DOT__v2) 
                                     & (~ (IData)(vlSelf->rst)));
    vlSelf->sh4_fpu_fma__DOT__spfl3a = vlSelf->sh4_fpu_fma__DOT__spfl2;
    vlSelf->sh4_fpu_fma__DOT__spres3a = vlSelf->sh4_fpu_fma__DOT__spres2;
    vlSelf->sh4_fpu_fma__DOT__sp3a = vlSelf->sh4_fpu_fma__DOT__sp2;
    vlSelf->sh4_fpu_fma__DOT__ec2 = vlSelf->sh4_fpu_fma__DOT__ec1;
    vlSelf->sh4_fpu_fma__DOT__ep2 = vlSelf->sh4_fpu_fma__DOT__ep1;
    vlSelf->sh4_fpu_fma__DOT__s_p2 = vlSelf->sh4_fpu_fma__DOT__s_p1;
    vlSelf->sh4_fpu_fma__DOT__s_c2 = vlSelf->sh4_fpu_fma__DOT__s_c1;
    vlSelf->sh4_fpu_fma__DOT__mc2 = vlSelf->sh4_fpu_fma__DOT__mc1;
    vlSelf->sh4_fpu_fma__DOT__swap = ((~ (IData)(vlSelf->sh4_fpu_fma__DOT__cz3a)) 
                                      & (VL_GTS_III(10, (IData)(vlSelf->sh4_fpu_fma__DOT__ec3a), (IData)(vlSelf->sh4_fpu_fma__DOT__ep3a)) 
                                         | (((IData)(vlSelf->sh4_fpu_fma__DOT__ec3a) 
                                             == (IData)(vlSelf->sh4_fpu_fma__DOT__ep3a)) 
                                            & (vlSelf->sh4_fpu_fma__DOT__cn3a 
                                               > vlSelf->sh4_fpu_fma__DOT__pn3a))));
    sh4_fpu_fma__DOT__dd_a = (0x3ffU & ((IData)(vlSelf->sh4_fpu_fma__DOT__ec3a) 
                                        - (IData)(vlSelf->sh4_fpu_fma__DOT__ep3a)));
    sh4_fpu_fma__DOT__dd_b = (0x3ffU & ((IData)(vlSelf->sh4_fpu_fma__DOT__ep3a) 
                                        - (IData)(vlSelf->sh4_fpu_fma__DOT__ec3a)));
    vlSelf->sh4_fpu_fma__DOT__dd = ((IData)(vlSelf->sh4_fpu_fma__DOT__swap)
                                     ? (IData)(sh4_fpu_fma__DOT__dd_a)
                                     : (IData)(sh4_fpu_fma__DOT__dd_b));
    vlSelf->sh4_fpu_fma__DOT__pm2 = (0xffffffffffffULL 
                                     & ((QData)((IData)(vlSelf->sh4_fpu_fma__DOT__ma1)) 
                                        * (QData)((IData)(vlSelf->sh4_fpu_fma__DOT__mb1))));
    vlSelf->sh4_fpu_fma__DOT__rm1 = vlSelf->in_rm;
    vlSelf->sh4_fpu_fma__DOT__v2 = ((IData)(vlSelf->sh4_fpu_fma__DOT__v1) 
                                    & (~ (IData)(vlSelf->rst)));
    vlSelf->sh4_fpu_fma__DOT__spfl2 = vlSelf->sh4_fpu_fma__DOT__spfl1;
    vlSelf->sh4_fpu_fma__DOT__spres2 = vlSelf->sh4_fpu_fma__DOT__spres1;
    vlSelf->sh4_fpu_fma__DOT__sp2 = vlSelf->sh4_fpu_fma__DOT__sp1;
    vlSelf->sh4_fpu_fma__DOT__ec1 = (0xffU & (vlSelf->sh4_fpu_fma__DOT__cc 
                                              >> 0x17U));
    vlSelf->sh4_fpu_fma__DOT__ep1 = (0x3ffU & (((0xffU 
                                                 & (vlSelf->sh4_fpu_fma__DOT__pa 
                                                    >> 0x17U)) 
                                                + (0xffU 
                                                   & (vlSelf->sh4_fpu_fma__DOT__pb 
                                                      >> 0x17U))) 
                                               - (IData)(0x7fU)));
    vlSelf->sh4_fpu_fma__DOT__s_p1 = vlSelf->sh4_fpu_fma__DOT__sp_s;
    vlSelf->sh4_fpu_fma__DOT__s_c1 = vlSelf->sh4_fpu_fma__DOT__sc_s;
    vlSelf->sh4_fpu_fma__DOT__mc1 = (0x800000U | (0x7fffffU 
                                                  & vlSelf->sh4_fpu_fma__DOT__cc));
    vlSelf->sh4_fpu_fma__DOT__ma1 = (0x800000U | (0x7fffffU 
                                                  & vlSelf->sh4_fpu_fma__DOT__pa));
    vlSelf->sh4_fpu_fma__DOT__mb1 = (0x800000U | (0x7fffffU 
                                                  & vlSelf->sh4_fpu_fma__DOT__pb));
    vlSelf->sh4_fpu_fma__DOT__v1 = ((IData)(vlSelf->in_v) 
                                    & (~ (IData)(vlSelf->rst)));
    vlSelf->sh4_fpu_fma__DOT__spfl1 = vlSelf->sh4_fpu_fma__DOT__sp_fl;
    vlSelf->sh4_fpu_fma__DOT__spres1 = vlSelf->sh4_fpu_fma__DOT__sp_res;
    vlSelf->sh4_fpu_fma__DOT__sp1 = vlSelf->sh4_fpu_fma__DOT__sp_v;
}

void VTOP___024root___eval_nba(VTOP___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    VTOP__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    VTOP___024root___eval_nba\n"); );
    // Body
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VTOP___024root___nba_sequent__TOP__0(vlSelf);
    }
}

void VTOP___024root___eval_triggers__act(VTOP___024root* vlSelf);

bool VTOP___024root___eval_phase__act(VTOP___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    VTOP__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    VTOP___024root___eval_phase__act\n"); );
    // Init
    VlTriggerVec<1> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    VTOP___024root___eval_triggers__act(vlSelf);
    __VactExecute = vlSelf->__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelf->__VactTriggered, vlSelf->__VnbaTriggered);
        vlSelf->__VnbaTriggered.thisOr(vlSelf->__VactTriggered);
        VTOP___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

bool VTOP___024root___eval_phase__nba(VTOP___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    VTOP__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    VTOP___024root___eval_phase__nba\n"); );
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelf->__VnbaTriggered.any();
    if (__VnbaExecute) {
        VTOP___024root___eval_nba(vlSelf);
        vlSelf->__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void VTOP___024root___dump_triggers__ico(VTOP___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void VTOP___024root___dump_triggers__nba(VTOP___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void VTOP___024root___dump_triggers__act(VTOP___024root* vlSelf);
#endif  // VL_DEBUG

void VTOP___024root___eval(VTOP___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    VTOP__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    VTOP___024root___eval\n"); );
    // Init
    IData/*31:0*/ __VicoIterCount;
    CData/*0:0*/ __VicoContinue;
    IData/*31:0*/ __VnbaIterCount;
    CData/*0:0*/ __VnbaContinue;
    // Body
    __VicoIterCount = 0U;
    vlSelf->__VicoFirstIteration = 1U;
    __VicoContinue = 1U;
    while (__VicoContinue) {
        if (VL_UNLIKELY((0x64U < __VicoIterCount))) {
#ifdef VL_DEBUG
            VTOP___024root___dump_triggers__ico(vlSelf);
#endif
            VL_FATAL_MT("../../rtl/sh4_fpu_fma.sv", 9, "", "Input combinational region did not converge.");
        }
        __VicoIterCount = ((IData)(1U) + __VicoIterCount);
        __VicoContinue = 0U;
        if (VTOP___024root___eval_phase__ico(vlSelf)) {
            __VicoContinue = 1U;
        }
        vlSelf->__VicoFirstIteration = 0U;
    }
    __VnbaIterCount = 0U;
    __VnbaContinue = 1U;
    while (__VnbaContinue) {
        if (VL_UNLIKELY((0x64U < __VnbaIterCount))) {
#ifdef VL_DEBUG
            VTOP___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("../../rtl/sh4_fpu_fma.sv", 9, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelf->__VactIterCount = 0U;
        vlSelf->__VactContinue = 1U;
        while (vlSelf->__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelf->__VactIterCount))) {
#ifdef VL_DEBUG
                VTOP___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("../../rtl/sh4_fpu_fma.sv", 9, "", "Active region did not converge.");
            }
            vlSelf->__VactIterCount = ((IData)(1U) 
                                       + vlSelf->__VactIterCount);
            vlSelf->__VactContinue = 0U;
            if (VTOP___024root___eval_phase__act(vlSelf)) {
                vlSelf->__VactContinue = 1U;
            }
        }
        if (VTOP___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void VTOP___024root___eval_debug_assertions(VTOP___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    VTOP__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    VTOP___024root___eval_debug_assertions\n"); );
    // Body
    if (VL_UNLIKELY((vlSelf->clk & 0xfeU))) {
        Verilated::overWidthError("clk");}
    if (VL_UNLIKELY((vlSelf->rst & 0xfeU))) {
        Verilated::overWidthError("rst");}
    if (VL_UNLIKELY((vlSelf->in_v & 0xfeU))) {
        Verilated::overWidthError("in_v");}
    if (VL_UNLIKELY((vlSelf->in_op & 0xfcU))) {
        Verilated::overWidthError("in_op");}
    if (VL_UNLIKELY((vlSelf->in_rm & 0xfeU))) {
        Verilated::overWidthError("in_rm");}
    if (VL_UNLIKELY((vlSelf->in_dn & 0xfeU))) {
        Verilated::overWidthError("in_dn");}
}
#endif  // VL_DEBUG
