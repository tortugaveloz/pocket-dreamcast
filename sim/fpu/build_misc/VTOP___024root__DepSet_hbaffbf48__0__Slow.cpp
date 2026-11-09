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
            VL_FATAL_MT("../../rtl/sh4_fpu_misc.sv", 2, "", "Settle region did not converge.");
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
    CData/*0:0*/ sh4_fpu_misc__DOT__a_z;
    sh4_fpu_misc__DOT__a_z = 0;
    CData/*0:0*/ sh4_fpu_misc__DOT__b_z;
    sh4_fpu_misc__DOT__b_z = 0;
    IData/*30:0*/ sh4_fpu_misc__DOT__ma;
    sh4_fpu_misc__DOT__ma = 0;
    IData/*30:0*/ sh4_fpu_misc__DOT__mb;
    sh4_fpu_misc__DOT__mb = 0;
    QData/*37:0*/ __Vfunc_rnd_pack__0__Vfuncout;
    __Vfunc_rnd_pack__0__Vfuncout = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__0__s;
    __Vfunc_rnd_pack__0__s = 0;
    SData/*9:0*/ __Vfunc_rnd_pack__0__ex;
    __Vfunc_rnd_pack__0__ex = 0;
    IData/*23:0*/ __Vfunc_rnd_pack__0__m24;
    __Vfunc_rnd_pack__0__m24 = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__0__guard;
    __Vfunc_rnd_pack__0__guard = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__0__sticky;
    __Vfunc_rnd_pack__0__sticky = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__0__rm;
    __Vfunc_rnd_pack__0__rm = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__0__up;
    __Vfunc_rnd_pack__0__up = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__0__carry;
    __Vfunc_rnd_pack__0__carry = 0;
    IData/*23:0*/ __Vfunc_rnd_pack__0__mr;
    __Vfunc_rnd_pack__0__mr = 0;
    SData/*9:0*/ __Vfunc_rnd_pack__0__e6;
    __Vfunc_rnd_pack__0__e6 = 0;
    CData/*5:0*/ __Vfunc_rnd_pack__0__fl;
    __Vfunc_rnd_pack__0__fl = 0;
    IData/*31:0*/ __Vfunc_rnd_pack__0__res;
    __Vfunc_rnd_pack__0__res = 0;
    // Body
    vlSelf->sh4_fpu_misc__DOT__lzc = 0x20U;
    if ((1U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 0x1fU;
    }
    if ((2U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 0x1eU;
    }
    if ((4U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 0x1dU;
    }
    if ((8U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 0x1cU;
    }
    if ((0x10U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 0x1bU;
    }
    if ((0x20U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 0x1aU;
    }
    if ((0x40U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 0x19U;
    }
    if ((0x80U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 0x18U;
    }
    if ((0x100U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 0x17U;
    }
    if ((0x200U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 0x16U;
    }
    if ((0x400U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 0x15U;
    }
    if ((0x800U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 0x14U;
    }
    if ((0x1000U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 0x13U;
    }
    if ((0x2000U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 0x12U;
    }
    if ((0x4000U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 0x11U;
    }
    if ((0x8000U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 0x10U;
    }
    if ((0x10000U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 0xfU;
    }
    if ((0x20000U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 0xeU;
    }
    if ((0x40000U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 0xdU;
    }
    if ((0x80000U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 0xcU;
    }
    if ((0x100000U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 0xbU;
    }
    if ((0x200000U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 0xaU;
    }
    if ((0x400000U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 9U;
    }
    if ((0x800000U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 8U;
    }
    if ((0x1000000U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 7U;
    }
    if ((0x2000000U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 6U;
    }
    if ((0x4000000U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 5U;
    }
    if ((0x8000000U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 4U;
    }
    if ((0x10000000U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 3U;
    }
    if ((0x20000000U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 2U;
    }
    if ((0x40000000U & vlSelf->sh4_fpu_misc__DOT__mag1)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 1U;
    }
    if ((vlSelf->sh4_fpu_misc__DOT__mag1 >> 0x1fU)) {
        vlSelf->sh4_fpu_misc__DOT__lzc = 0U;
    }
    vlSelf->sh4_fpu_misc__DOT__t_fl = 0U;
    if ((1U & (~ ((IData)(vlSelf->sh4_fpu_misc__DOT__cls2) 
                  >> 2U)))) {
        if ((2U & (IData)(vlSelf->sh4_fpu_misc__DOT__cls2))) {
            if ((1U & (~ (IData)(vlSelf->sh4_fpu_misc__DOT__cls2)))) {
                vlSelf->sh4_fpu_misc__DOT__t_fl = (0x10U 
                                                   | (IData)(vlSelf->sh4_fpu_misc__DOT__t_fl));
            }
        } else {
            vlSelf->sh4_fpu_misc__DOT__t_fl = (0x10U 
                                               | (IData)(vlSelf->sh4_fpu_misc__DOT__t_fl));
        }
    }
    vlSelf->sh4_fpu_misc__DOT__t_res = ((4U & (IData)(vlSelf->sh4_fpu_misc__DOT__cls2))
                                         ? ((IData)(vlSelf->sh4_fpu_misc__DOT__fs2)
                                             ? ((IData)(1U) 
                                                + (~ vlSelf->sh4_fpu_misc__DOT__mi2))
                                             : vlSelf->sh4_fpu_misc__DOT__mi2)
                                         : ((2U & (IData)(vlSelf->sh4_fpu_misc__DOT__cls2))
                                             ? ((1U 
                                                 & (IData)(vlSelf->sh4_fpu_misc__DOT__cls2))
                                                 ? 0U
                                                 : 0x80000000U)
                                             : ((1U 
                                                 & (IData)(vlSelf->sh4_fpu_misc__DOT__cls2))
                                                 ? 0x7fffffffU
                                                 : 0x80000000U)));
    sh4_fpu_misc__DOT__ma = (0x7fffffffU & vlSelf->in_a);
    sh4_fpu_misc__DOT__mb = (0x7fffffffU & vlSelf->in_b);
    vlSelf->sh4_fpu_misc__DOT__a_nan = (0x7f800000U 
                                        < sh4_fpu_misc__DOT__ma);
    vlSelf->sh4_fpu_misc__DOT__b_nan = (0x7f800000U 
                                        < sh4_fpu_misc__DOT__mb);
    vlSelf->sh4_fpu_misc__DOT__a_snan = ((IData)(vlSelf->sh4_fpu_misc__DOT__a_nan) 
                                         & (vlSelf->in_a 
                                            >> 0x16U));
    vlSelf->sh4_fpu_misc__DOT__b_snan = ((IData)(vlSelf->sh4_fpu_misc__DOT__b_nan) 
                                         & (vlSelf->in_b 
                                            >> 0x16U));
    sh4_fpu_misc__DOT__a_z = (0U == sh4_fpu_misc__DOT__ma);
    sh4_fpu_misc__DOT__b_z = (0U == sh4_fpu_misc__DOT__mb);
    vlSelf->sh4_fpu_misc__DOT__eq = (((IData)(sh4_fpu_misc__DOT__a_z) 
                                      & (IData)(sh4_fpu_misc__DOT__b_z)) 
                                     | (vlSelf->in_a 
                                        == vlSelf->in_b));
    vlSelf->sh4_fpu_misc__DOT__gt = (1U & (((vlSelf->in_a 
                                             >> 0x1fU) 
                                            != (vlSelf->in_b 
                                                >> 0x1fU))
                                            ? ((~ (vlSelf->in_a 
                                                   >> 0x1fU)) 
                                               & (~ 
                                                  ((IData)(sh4_fpu_misc__DOT__a_z) 
                                                   & (IData)(sh4_fpu_misc__DOT__b_z))))
                                            : ((vlSelf->in_a 
                                                >> 0x1fU)
                                                ? (sh4_fpu_misc__DOT__ma 
                                                   < sh4_fpu_misc__DOT__mb)
                                                : (sh4_fpu_misc__DOT__ma 
                                                   > sh4_fpu_misc__DOT__mb))));
    __Vfunc_rnd_pack__0__rm = vlSelf->sh4_fpu_misc__DOT__rm3;
    __Vfunc_rnd_pack__0__sticky = (0U != (0x7fU & vlSelf->sh4_fpu_misc__DOT__sh3));
    __Vfunc_rnd_pack__0__guard = (1U & (vlSelf->sh4_fpu_misc__DOT__sh3 
                                        >> 7U));
    __Vfunc_rnd_pack__0__m24 = (vlSelf->sh4_fpu_misc__DOT__sh3 
                                >> 8U);
    __Vfunc_rnd_pack__0__ex = (0x3ffU & ((IData)(0x9eU) 
                                         - (IData)(vlSelf->sh4_fpu_misc__DOT__lz3)));
    __Vfunc_rnd_pack__0__s = vlSelf->sh4_fpu_misc__DOT__fs3;
    __Vfunc_rnd_pack__0__up = (((~ (IData)(__Vfunc_rnd_pack__0__rm)) 
                                & (IData)(__Vfunc_rnd_pack__0__guard)) 
                               & ((IData)(__Vfunc_rnd_pack__0__sticky) 
                                  | __Vfunc_rnd_pack__0__m24));
    __Vfunc_rnd_pack__0__carry = (1U & ((__Vfunc_rnd_pack__0__m24 
                                         + (IData)(__Vfunc_rnd_pack__0__up)) 
                                        >> 0x18U));
    __Vfunc_rnd_pack__0__mr = (0xffffffU & (__Vfunc_rnd_pack__0__m24 
                                            + (IData)(__Vfunc_rnd_pack__0__up)));
    if (__Vfunc_rnd_pack__0__carry) {
        __Vfunc_rnd_pack__0__e6 = (0x3ffU & ((IData)(1U) 
                                             + (IData)(__Vfunc_rnd_pack__0__ex)));
        __Vfunc_rnd_pack__0__mr = 0x800000U;
    } else {
        __Vfunc_rnd_pack__0__e6 = (0x3ffU & (IData)(__Vfunc_rnd_pack__0__ex));
    }
    __Vfunc_rnd_pack__0__fl = 0U;
    __Vfunc_rnd_pack__0__res = 0U;
    if (VL_GTES_III(32, 0U, VL_EXTENDS_II(32,10, (IData)(__Vfunc_rnd_pack__0__e6)))) {
        __Vfunc_rnd_pack__0__res = ((IData)(__Vfunc_rnd_pack__0__s) 
                                    << 0x1fU);
        __Vfunc_rnd_pack__0__fl = (3U | (IData)(__Vfunc_rnd_pack__0__fl));
    } else if (VL_LTES_III(32, 0xffU, VL_EXTENDS_II(32,10, (IData)(__Vfunc_rnd_pack__0__e6)))) {
        __Vfunc_rnd_pack__0__res = ((IData)(__Vfunc_rnd_pack__0__rm)
                                     ? (0x7f7fffffU 
                                        | ((IData)(__Vfunc_rnd_pack__0__s) 
                                           << 0x1fU))
                                     : (0x7f800000U 
                                        | ((IData)(__Vfunc_rnd_pack__0__s) 
                                           << 0x1fU)));
        __Vfunc_rnd_pack__0__fl = (4U | (IData)(__Vfunc_rnd_pack__0__fl));
        __Vfunc_rnd_pack__0__fl = (1U | (IData)(__Vfunc_rnd_pack__0__fl));
    } else {
        __Vfunc_rnd_pack__0__res = (((IData)(__Vfunc_rnd_pack__0__s) 
                                     << 0x1fU) | ((0x7f800000U 
                                                   & ((IData)(__Vfunc_rnd_pack__0__e6) 
                                                      << 0x17U)) 
                                                  | (0x7fffffU 
                                                     & __Vfunc_rnd_pack__0__mr)));
        __Vfunc_rnd_pack__0__fl = ((0x3eU & (IData)(__Vfunc_rnd_pack__0__fl)) 
                                   | ((IData)(__Vfunc_rnd_pack__0__guard) 
                                      | (IData)(__Vfunc_rnd_pack__0__sticky)));
    }
    __Vfunc_rnd_pack__0__Vfuncout = (((QData)((IData)(__Vfunc_rnd_pack__0__fl)) 
                                      << 0x20U) | (QData)((IData)(__Vfunc_rnd_pack__0__res)));
    vlSelf->sh4_fpu_misc__DOT__rp_f = __Vfunc_rnd_pack__0__Vfuncout;
    if (vlSelf->sh4_fpu_misc__DOT__a_zero3) {
        vlSelf->sh4_fpu_misc__DOT__rp_f = 0ULL;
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
    vlSelf->in_rm = VL_RAND_RESET_I(1);
    vlSelf->in_dn = VL_RAND_RESET_I(1);
    vlSelf->out_v = VL_RAND_RESET_I(1);
    vlSelf->out_res = VL_RAND_RESET_I(32);
    vlSelf->out_flags = VL_RAND_RESET_I(6);
    vlSelf->out_t = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_misc__DOT__v1 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_misc__DOT__fs1 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_misc__DOT__rm1 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_misc__DOT__op1 = VL_RAND_RESET_I(2);
    vlSelf->sh4_fpu_misc__DOT__mag1 = VL_RAND_RESET_I(32);
    vlSelf->sh4_fpu_misc__DOT__a1 = VL_RAND_RESET_I(32);
    vlSelf->sh4_fpu_misc__DOT__cls1 = VL_RAND_RESET_I(3);
    vlSelf->sh4_fpu_misc__DOT__t1 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_misc__DOT__fl1 = VL_RAND_RESET_I(6);
    vlSelf->sh4_fpu_misc__DOT__a_nan = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_misc__DOT__b_nan = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_misc__DOT__a_snan = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_misc__DOT__b_snan = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_misc__DOT__eq = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_misc__DOT__gt = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_misc__DOT__v2 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_misc__DOT__fs2 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_misc__DOT__rm2 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_misc__DOT__op2 = VL_RAND_RESET_I(2);
    vlSelf->sh4_fpu_misc__DOT__mag2 = VL_RAND_RESET_I(32);
    vlSelf->sh4_fpu_misc__DOT__mi2 = VL_RAND_RESET_I(32);
    vlSelf->sh4_fpu_misc__DOT__lz2 = VL_RAND_RESET_I(6);
    vlSelf->sh4_fpu_misc__DOT__cls2 = VL_RAND_RESET_I(3);
    vlSelf->sh4_fpu_misc__DOT__t2 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_misc__DOT__fl2 = VL_RAND_RESET_I(6);
    vlSelf->sh4_fpu_misc__DOT__a_zero2 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_misc__DOT__lzc = VL_RAND_RESET_I(6);
    vlSelf->sh4_fpu_misc__DOT__v3 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_misc__DOT__fs3 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_misc__DOT__rm3 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_misc__DOT__op3 = VL_RAND_RESET_I(2);
    vlSelf->sh4_fpu_misc__DOT__sh3 = VL_RAND_RESET_I(32);
    vlSelf->sh4_fpu_misc__DOT__tr3 = VL_RAND_RESET_I(32);
    vlSelf->sh4_fpu_misc__DOT__lz3 = VL_RAND_RESET_I(6);
    vlSelf->sh4_fpu_misc__DOT__fl3 = VL_RAND_RESET_I(6);
    vlSelf->sh4_fpu_misc__DOT__tfl3 = VL_RAND_RESET_I(6);
    vlSelf->sh4_fpu_misc__DOT__t3 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_misc__DOT__a_zero3 = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_misc__DOT__t_res = VL_RAND_RESET_I(32);
    vlSelf->sh4_fpu_misc__DOT__t_fl = VL_RAND_RESET_I(6);
    vlSelf->sh4_fpu_misc__DOT__rp_f = VL_RAND_RESET_Q(38);
    vlSelf->__Vtrigprevexpr___TOP__clk__0 = VL_RAND_RESET_I(1);
}
