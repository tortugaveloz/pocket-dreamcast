// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See VTOP.h for the primary calling header

#include "VTOP__pch.h"
#include "VTOP___024root.h"

VL_ATTR_COLD void VTOP___024root___eval_static(VTOP___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    VTOP__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    VTOP___024root___eval_static\n"); );
}

VL_ATTR_COLD void VTOP___024root___eval_initial(VTOP___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    VTOP__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    VTOP___024root___eval_initial\n"); );
    // Body
    vlSelf->__Vtrigprevexpr___TOP__clk__0 = vlSelf->clk;
}

VL_ATTR_COLD void VTOP___024root___eval_final(VTOP___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    VTOP__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    VTOP___024root___eval_final\n"); );
}

#ifdef VL_DEBUG
VL_ATTR_COLD void VTOP___024root___dump_triggers__stl(VTOP___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD bool VTOP___024root___eval_phase__stl(VTOP___024root* vlSelf);

VL_ATTR_COLD void VTOP___024root___eval_settle(VTOP___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    VTOP__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    VTOP___024root___eval_settle\n"); );
    // Init
    IData/*31:0*/ __VstlIterCount;
    CData/*0:0*/ __VstlContinue;
    // Body
    __VstlIterCount = 0U;
    vlSelf->__VstlFirstIteration = 1U;
    __VstlContinue = 1U;
    while (__VstlContinue) {
        if (VL_UNLIKELY((0x64U < __VstlIterCount))) {
#ifdef VL_DEBUG
            VTOP___024root___dump_triggers__stl(vlSelf);
#endif
            VL_FATAL_MT("../../rtl/sh4_fpu_fma.sv", 9, "", "Settle region did not converge.");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        __VstlContinue = 0U;
        if (VTOP___024root___eval_phase__stl(vlSelf)) {
            __VstlContinue = 1U;
        }
        vlSelf->__VstlFirstIteration = 0U;
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void VTOP___024root___dump_triggers__stl(VTOP___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    VTOP__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    VTOP___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VstlTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        VL_DBG_MSGF("         'stl' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void VTOP___024root___stl_sequent__TOP__0(VTOP___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    VTOP__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    VTOP___024root___stl_sequent__TOP__0\n"); );
    // Init
    CData/*2:0*/ sh4_fpu_fma__DOT__ka;
    sh4_fpu_fma__DOT__ka = 0;
    CData/*2:0*/ sh4_fpu_fma__DOT__kb;
    sh4_fpu_fma__DOT__kb = 0;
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
    VlWide<4>/*127:0*/ __Vtemp_3;
    VlWide<4>/*127:0*/ __Vtemp_5;
    VlWide<4>/*127:0*/ __Vtemp_6;
    // Body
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
    VL_SHIFTR_WWI(100,100,7, __Vtemp_3, sh4_fpu_fma__DOT__s100, (IData)(vlSelf->sh4_fpu_fma__DOT__d3b));
    vlSelf->sh4_fpu_fma__DOT__ssh[0U] = __Vtemp_3[0U];
    vlSelf->sh4_fpu_fma__DOT__ssh[1U] = __Vtemp_3[1U];
    vlSelf->sh4_fpu_fma__DOT__ssh[2U] = __Vtemp_3[2U];
    vlSelf->sh4_fpu_fma__DOT__ssh[3U] = (0xfU & __Vtemp_3[3U]);
    __Vtemp_5[0U] = 0xffffffffU;
    __Vtemp_5[1U] = 0xffffffffU;
    __Vtemp_5[2U] = 0xffffffffU;
    __Vtemp_5[3U] = 0xfU;
    VL_SHIFTL_WWI(100,100,7, __Vtemp_6, __Vtemp_5, (IData)(vlSelf->sh4_fpu_fma__DOT__d3b));
    sh4_fpu_fma__DOT__lost_mask[0U] = (~ __Vtemp_6[0U]);
    sh4_fpu_fma__DOT__lost_mask[1U] = (~ __Vtemp_6[1U]);
    sh4_fpu_fma__DOT__lost_mask[2U] = (~ __Vtemp_6[2U]);
    sh4_fpu_fma__DOT__lost_mask[3U] = (0xfU & (~ __Vtemp_6[3U]));
    vlSelf->sh4_fpu_fma__DOT__stk = (0U != ((((sh4_fpu_fma__DOT__s100[0U] 
                                               & sh4_fpu_fma__DOT__lost_mask[0U]) 
                                              | (sh4_fpu_fma__DOT__s100[1U] 
                                                 & sh4_fpu_fma__DOT__lost_mask[1U])) 
                                             | (sh4_fpu_fma__DOT__s100[2U] 
                                                & sh4_fpu_fma__DOT__lost_mask[2U])) 
                                            | (sh4_fpu_fma__DOT__s100[3U] 
                                               & sh4_fpu_fma__DOT__lost_mask[3U])));
    vlSelf->sh4_fpu_fma__DOT__pn = ((1U & (IData)((vlSelf->sh4_fpu_fma__DOT__pm2 
                                                   >> 0x2fU)))
                                     ? vlSelf->sh4_fpu_fma__DOT__pm2
                                     : (0xfffffffffffeULL 
                                        & (vlSelf->sh4_fpu_fma__DOT__pm2 
                                           << 1U)));
    vlSelf->sh4_fpu_fma__DOT__ep_n = (0x3ffU & ((IData)(vlSelf->sh4_fpu_fma__DOT__ep2) 
                                                + (1U 
                                                   & (IData)(
                                                             (vlSelf->sh4_fpu_fma__DOT__pm2 
                                                              >> 0x2fU)))));
    vlSelf->sh4_fpu_fma__DOT__cn = ((QData)((IData)(vlSelf->sh4_fpu_fma__DOT__mc2)) 
                                    << 0x18U);
    vlSelf->sh4_fpu_fma__DOT__ecx = vlSelf->sh4_fpu_fma__DOT__ec2;
    vlSelf->sh4_fpu_fma__DOT__swap = ((~ (IData)(vlSelf->sh4_fpu_fma__DOT__cz2)) 
                                      & (VL_GTS_III(10, (IData)(vlSelf->sh4_fpu_fma__DOT__ecx), (IData)(vlSelf->sh4_fpu_fma__DOT__ep_n)) 
                                         | (((IData)(vlSelf->sh4_fpu_fma__DOT__ecx) 
                                             == (IData)(vlSelf->sh4_fpu_fma__DOT__ep_n)) 
                                            & (vlSelf->sh4_fpu_fma__DOT__cn 
                                               > vlSelf->sh4_fpu_fma__DOT__pn))));
    sh4_fpu_fma__DOT__dd_a = (0x3ffU & ((IData)(vlSelf->sh4_fpu_fma__DOT__ecx) 
                                        - (IData)(vlSelf->sh4_fpu_fma__DOT__ep_n)));
    sh4_fpu_fma__DOT__dd_b = (0x3ffU & ((IData)(vlSelf->sh4_fpu_fma__DOT__ep_n) 
                                        - (IData)(vlSelf->sh4_fpu_fma__DOT__ecx)));
    vlSelf->sh4_fpu_fma__DOT__dd = ((IData)(vlSelf->sh4_fpu_fma__DOT__swap)
                                     ? (IData)(sh4_fpu_fma__DOT__dd_a)
                                     : (IData)(sh4_fpu_fma__DOT__dd_b));
    sh4_fpu_fma__DOT__m24 = (0xffffffU & ((vlSelf->sh4_fpu_fma__DOT__dn5[3U] 
                                           << 0x13U) 
                                          | (vlSelf->sh4_fpu_fma__DOT__dn5[2U] 
                                             >> 0xdU)));
    sh4_fpu_fma__DOT__guard = (1U & (vlSelf->sh4_fpu_fma__DOT__dn5[2U] 
                                     >> 0xcU));
    sh4_fpu_fma__DOT__sticky = (0U != ((vlSelf->sh4_fpu_fma__DOT__dn5[0U] 
                                        | vlSelf->sh4_fpu_fma__DOT__dn5[1U]) 
                                       | (0xfffU & 
                                          vlSelf->sh4_fpu_fma__DOT__dn5[2U])));
    sh4_fpu_fma__DOT__up = (((~ (IData)(vlSelf->sh4_fpu_fma__DOT__rm5)) 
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
                                           + (IData)(vlSelf->sh4_fpu_fma__DOT__ex5)));
        sh4_fpu_fma__DOT__mr = 0x800000U;
    } else {
        sh4_fpu_fma__DOT__ex6 = (0x3ffU & (IData)(vlSelf->sh4_fpu_fma__DOT__ex5));
    }
    vlSelf->sh4_fpu_fma__DOT__fl6 = 0U;
    vlSelf->sh4_fpu_fma__DOT__res6 = 0U;
    if (vlSelf->sh4_fpu_fma__DOT__zero5) {
        vlSelf->sh4_fpu_fma__DOT__res6 = 0U;
    } else if (VL_GTES_III(32, 0U, VL_EXTENDS_II(32,10, (IData)(sh4_fpu_fma__DOT__ex6)))) {
        vlSelf->sh4_fpu_fma__DOT__res6 = ((IData)(vlSelf->sh4_fpu_fma__DOT__sl5) 
                                          << 0x1fU);
        vlSelf->sh4_fpu_fma__DOT__fl6 = (3U | (IData)(vlSelf->sh4_fpu_fma__DOT__fl6));
    } else if (VL_LTES_III(32, 0xffU, VL_EXTENDS_II(32,10, (IData)(sh4_fpu_fma__DOT__ex6)))) {
        vlSelf->sh4_fpu_fma__DOT__res6 = ((IData)(vlSelf->sh4_fpu_fma__DOT__rm5)
                                           ? (0x7f7fffffU 
                                              | ((IData)(vlSelf->sh4_fpu_fma__DOT__sl5) 
                                                 << 0x1fU))
                                           : (0x7f800000U 
                                              | ((IData)(vlSelf->sh4_fpu_fma__DOT__sl5) 
                                                 << 0x1fU)));
        vlSelf->sh4_fpu_fma__DOT__fl6 = (4U | (IData)(vlSelf->sh4_fpu_fma__DOT__fl6));
        vlSelf->sh4_fpu_fma__DOT__fl6 = (1U | (IData)(vlSelf->sh4_fpu_fma__DOT__fl6));
    } else {
        vlSelf->sh4_fpu_fma__DOT__res6 = (((IData)(vlSelf->sh4_fpu_fma__DOT__sl5) 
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

VL_ATTR_COLD void VTOP___024root___eval_stl(VTOP___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    VTOP__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    VTOP___024root___eval_stl\n"); );
    // Body
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        VTOP___024root___stl_sequent__TOP__0(vlSelf);
    }
}

VL_ATTR_COLD void VTOP___024root___eval_triggers__stl(VTOP___024root* vlSelf);

VL_ATTR_COLD bool VTOP___024root___eval_phase__stl(VTOP___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    VTOP__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    VTOP___024root___eval_phase__stl\n"); );
    // Init
    CData/*0:0*/ __VstlExecute;
    // Body
    VTOP___024root___eval_triggers__stl(vlSelf);
    __VstlExecute = vlSelf->__VstlTriggered.any();
    if (__VstlExecute) {
        VTOP___024root___eval_stl(vlSelf);
    }
    return (__VstlExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void VTOP___024root___dump_triggers__ico(VTOP___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    VTOP__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    VTOP___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VicoTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VicoTriggered.word(0U))) {
        VL_DBG_MSGF("         'ico' region trigger index 0 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void VTOP___024root___dump_triggers__act(VTOP___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    VTOP__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    VTOP___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VactTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 0 is active: @(posedge clk)\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void VTOP___024root___dump_triggers__nba(VTOP___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    VTOP__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    VTOP___024root___dump_triggers__nba\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VnbaTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 0 is active: @(posedge clk)\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void VTOP___024root___ctor_var_reset(VTOP___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    VTOP__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    VTOP___024root___ctor_var_reset\n"); );
    // Body
    vlSelf->clk = VL_RAND_RESET_I(1);
    vlSelf->rst = VL_RAND_RESET_I(1);
    vlSelf->in_v = VL_RAND_RESET_I(1);
    vlSelf->in_op = VL_RAND_RESET_I(2);
    vlSelf->in_a = VL_RAND_RESET_I(32);
    vlSelf->in_b = VL_RAND_RESET_I(32);
    vlSelf->in_c = VL_RAND_RESET_I(32);
    vlSelf->in_rm = VL_RAND_RESET_I(1);
    vlSelf->in_dn = VL_RAND_RESET_I(1);
    vlSelf->out_v = VL_RAND_RESET_I(1);
    vlSelf->out_res = VL_RAND_RESET_I(32);
    vlSelf->out_flags = VL_RAND_RESET_I(6);
    vlSelf->sh4_fpu_fma__DOT__pa = VL_RAND_RESET_I(32);
    vlSelf->sh4_fpu_fma__DOT__pb = VL_RAND_RESET_I(32);
    vlSelf->sh4_fpu_fma__DOT__cc = VL_RAND_RESET_I(32);
    vlSelf->sh4_fpu_fma__DOT__has_c = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__kc = VL_RAND_RESET_I(3);
    vlSelf->sh4_fpu_fma__DOT__sp_v = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__sp_res = VL_RAND_RESET_I(32);
    vlSelf->sh4_fpu_fma__DOT__sp_fl = VL_RAND_RESET_I(6);
    vlSelf->sh4_fpu_fma__DOT__sp_s = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__sc_s = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__v1 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__sp1 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__rm1 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__spres1 = VL_RAND_RESET_I(32);
    vlSelf->sh4_fpu_fma__DOT__spfl1 = VL_RAND_RESET_I(6);
    vlSelf->sh4_fpu_fma__DOT__s_p1 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__s_c1 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__cz1 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__ep1 = VL_RAND_RESET_I(10);
    vlSelf->sh4_fpu_fma__DOT__ec1 = VL_RAND_RESET_I(8);
    vlSelf->sh4_fpu_fma__DOT__ma1 = VL_RAND_RESET_I(24);
    vlSelf->sh4_fpu_fma__DOT__mb1 = VL_RAND_RESET_I(24);
    vlSelf->sh4_fpu_fma__DOT__mc1 = VL_RAND_RESET_I(24);
    vlSelf->sh4_fpu_fma__DOT__v2 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__sp2 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__rm2 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__s_p2 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__s_c2 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__cz2 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__spres2 = VL_RAND_RESET_I(32);
    vlSelf->sh4_fpu_fma__DOT__spfl2 = VL_RAND_RESET_I(6);
    vlSelf->sh4_fpu_fma__DOT__ep2 = VL_RAND_RESET_I(10);
    vlSelf->sh4_fpu_fma__DOT__ec2 = VL_RAND_RESET_I(8);
    vlSelf->sh4_fpu_fma__DOT__mc2 = VL_RAND_RESET_I(24);
    vlSelf->sh4_fpu_fma__DOT__pm2 = VL_RAND_RESET_Q(48);
    vlSelf->sh4_fpu_fma__DOT__v3 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__sp3 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__rm3 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__cz3 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__sw3 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__spres3 = VL_RAND_RESET_I(32);
    vlSelf->sh4_fpu_fma__DOT__spfl3 = VL_RAND_RESET_I(6);
    vlSelf->sh4_fpu_fma__DOT__pn3 = VL_RAND_RESET_Q(48);
    vlSelf->sh4_fpu_fma__DOT__cn3 = VL_RAND_RESET_Q(48);
    vlSelf->sh4_fpu_fma__DOT__ep3 = VL_RAND_RESET_I(10);
    vlSelf->sh4_fpu_fma__DOT__ec3 = VL_RAND_RESET_I(10);
    vlSelf->sh4_fpu_fma__DOT__d3 = VL_RAND_RESET_I(7);
    vlSelf->sh4_fpu_fma__DOT__s_p3 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__s_c3 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__pn = VL_RAND_RESET_Q(48);
    vlSelf->sh4_fpu_fma__DOT__ep_n = VL_RAND_RESET_I(10);
    vlSelf->sh4_fpu_fma__DOT__cn = VL_RAND_RESET_Q(48);
    vlSelf->sh4_fpu_fma__DOT__swap = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__dd = VL_RAND_RESET_I(10);
    vlSelf->sh4_fpu_fma__DOT__ecx = VL_RAND_RESET_I(10);
    vlSelf->sh4_fpu_fma__DOT__v3b = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__sp3b = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__rm3b = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__eff3b = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__sl3b = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__spres3b = VL_RAND_RESET_I(32);
    vlSelf->sh4_fpu_fma__DOT__spfl3b = VL_RAND_RESET_I(6);
    vlSelf->sh4_fpu_fma__DOT__l3b = VL_RAND_RESET_Q(48);
    vlSelf->sh4_fpu_fma__DOT__s3b = VL_RAND_RESET_Q(48);
    vlSelf->sh4_fpu_fma__DOT__el3b = VL_RAND_RESET_I(10);
    vlSelf->sh4_fpu_fma__DOT__d3b = VL_RAND_RESET_I(7);
    vlSelf->sh4_fpu_fma__DOT__v4 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__sp4 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__rm4 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__sl4 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__eff4 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__spres4 = VL_RAND_RESET_I(32);
    vlSelf->sh4_fpu_fma__DOT__spfl4 = VL_RAND_RESET_I(6);
    VL_RAND_RESET_W(101, vlSelf->sh4_fpu_fma__DOT__ll4);
    VL_RAND_RESET_W(101, vlSelf->sh4_fpu_fma__DOT__ss4);
    vlSelf->sh4_fpu_fma__DOT__el4 = VL_RAND_RESET_I(10);
    VL_RAND_RESET_W(100, vlSelf->sh4_fpu_fma__DOT__ssh);
    vlSelf->sh4_fpu_fma__DOT__stk = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__v4b = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__sp4b = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__rm4b = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__sl4b = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__spres4b = VL_RAND_RESET_I(32);
    vlSelf->sh4_fpu_fma__DOT__spfl4b = VL_RAND_RESET_I(6);
    VL_RAND_RESET_W(101, vlSelf->sh4_fpu_fma__DOT__d4b);
    vlSelf->sh4_fpu_fma__DOT__el4b = VL_RAND_RESET_I(10);
    vlSelf->sh4_fpu_fma__DOT__v5a = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__sp5a = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__rm5a = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__sl5a = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__spres5a = VL_RAND_RESET_I(32);
    vlSelf->sh4_fpu_fma__DOT__spfl5a = VL_RAND_RESET_I(6);
    VL_RAND_RESET_W(101, vlSelf->sh4_fpu_fma__DOT__d5a);
    vlSelf->sh4_fpu_fma__DOT__el5a = VL_RAND_RESET_I(10);
    vlSelf->sh4_fpu_fma__DOT__lz5a = VL_RAND_RESET_I(7);
    vlSelf->sh4_fpu_fma__DOT__lz = VL_RAND_RESET_I(7);
    vlSelf->sh4_fpu_fma__DOT__v5 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__sp5 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__rm5 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__sl5 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__zero5 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_fma__DOT__spres5 = VL_RAND_RESET_I(32);
    vlSelf->sh4_fpu_fma__DOT__spfl5 = VL_RAND_RESET_I(6);
    VL_RAND_RESET_W(101, vlSelf->sh4_fpu_fma__DOT__dn5);
    vlSelf->sh4_fpu_fma__DOT__ex5 = VL_RAND_RESET_I(10);
    vlSelf->sh4_fpu_fma__DOT__res6 = VL_RAND_RESET_I(32);
    vlSelf->sh4_fpu_fma__DOT__fl6 = VL_RAND_RESET_I(6);
    vlSelf->__Vfunc_sh4_fpu_fma__DOT__kind__2__Vfuncout = VL_RAND_RESET_I(3);
    vlSelf->__Vfunc_sh4_fpu_fma__DOT__kind__2__x = VL_RAND_RESET_I(32);
    vlSelf->__Vfunc_sh4_fpu_fma__DOT__kind__2__dn = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_sh4_fpu_fma__DOT__kind__2__e = VL_RAND_RESET_I(8);
    vlSelf->__Vfunc_sh4_fpu_fma__DOT__kind__2__f = VL_RAND_RESET_I(23);
    vlSelf->__Vtrigprevexpr___TOP__clk__0 = VL_RAND_RESET_I(1);
}
