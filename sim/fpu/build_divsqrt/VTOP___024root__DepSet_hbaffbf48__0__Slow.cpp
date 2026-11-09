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
            VL_FATAL_MT("../../rtl/sh4_fpu_divsqrt.sv", 3, "", "Settle region did not converge.");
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
    CData/*2:0*/ sh4_fpu_divsqrt__DOT__ka;
    sh4_fpu_divsqrt__DOT__ka = 0;
    CData/*2:0*/ sh4_fpu_divsqrt__DOT__kb;
    sh4_fpu_divsqrt__DOT__kb = 0;
    QData/*37:0*/ sh4_fpu_divsqrt__DOT__rp;
    sh4_fpu_divsqrt__DOT__rp = 0;
    CData/*2:0*/ __Vfunc_kind__0__Vfuncout;
    __Vfunc_kind__0__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_kind__0__x;
    __Vfunc_kind__0__x = 0;
    CData/*0:0*/ __Vfunc_kind__0__dn;
    __Vfunc_kind__0__dn = 0;
    CData/*7:0*/ __Vfunc_kind__0__e;
    __Vfunc_kind__0__e = 0;
    IData/*22:0*/ __Vfunc_kind__0__f;
    __Vfunc_kind__0__f = 0;
    CData/*2:0*/ __Vfunc_kind__1__Vfuncout;
    __Vfunc_kind__1__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_kind__1__x;
    __Vfunc_kind__1__x = 0;
    CData/*0:0*/ __Vfunc_kind__1__dn;
    __Vfunc_kind__1__dn = 0;
    CData/*7:0*/ __Vfunc_kind__1__e;
    __Vfunc_kind__1__e = 0;
    IData/*22:0*/ __Vfunc_kind__1__f;
    __Vfunc_kind__1__f = 0;
    QData/*37:0*/ __Vfunc_rnd_pack__2__Vfuncout;
    __Vfunc_rnd_pack__2__Vfuncout = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__2__s;
    __Vfunc_rnd_pack__2__s = 0;
    SData/*9:0*/ __Vfunc_rnd_pack__2__ex;
    __Vfunc_rnd_pack__2__ex = 0;
    IData/*23:0*/ __Vfunc_rnd_pack__2__m24;
    __Vfunc_rnd_pack__2__m24 = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__2__guard;
    __Vfunc_rnd_pack__2__guard = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__2__sticky;
    __Vfunc_rnd_pack__2__sticky = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__2__rm;
    __Vfunc_rnd_pack__2__rm = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__2__up;
    __Vfunc_rnd_pack__2__up = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__2__carry;
    __Vfunc_rnd_pack__2__carry = 0;
    IData/*23:0*/ __Vfunc_rnd_pack__2__mr;
    __Vfunc_rnd_pack__2__mr = 0;
    SData/*9:0*/ __Vfunc_rnd_pack__2__e6;
    __Vfunc_rnd_pack__2__e6 = 0;
    CData/*5:0*/ __Vfunc_rnd_pack__2__fl;
    __Vfunc_rnd_pack__2__fl = 0;
    IData/*31:0*/ __Vfunc_rnd_pack__2__res;
    __Vfunc_rnd_pack__2__res = 0;
    // Body
    vlSelf->busy = (1U == (IData)(vlSelf->sh4_fpu_divsqrt__DOT__st));
    if (vlSelf->sh4_fpu_divsqrt__DOT__sq) {
        vlSelf->sh4_fpu_divsqrt__DOT__trial = (1U | 
                                               (vlSelf->sh4_fpu_divsqrt__DOT__root 
                                                << 2U));
        vlSelf->sh4_fpu_divsqrt__DOT__ge = (((0xffffffcU 
                                              & (vlSelf->sh4_fpu_divsqrt__DOT__rem 
                                                 << 2U)) 
                                             | (3U 
                                                & (IData)(
                                                          (vlSelf->sh4_fpu_divsqrt__DOT__rad 
                                                           >> 0x32U)))) 
                                            >= vlSelf->sh4_fpu_divsqrt__DOT__trial);
        vlSelf->sh4_fpu_divsqrt__DOT__q_n = vlSelf->sh4_fpu_divsqrt__DOT__q;
        vlSelf->sh4_fpu_divsqrt__DOT__rem_n = (0xfffffffU 
                                               & ((IData)(vlSelf->sh4_fpu_divsqrt__DOT__ge)
                                                   ? 
                                                  (((0xffffffcU 
                                                     & (vlSelf->sh4_fpu_divsqrt__DOT__rem 
                                                        << 2U)) 
                                                    | (3U 
                                                       & (IData)(
                                                                 (vlSelf->sh4_fpu_divsqrt__DOT__rad 
                                                                  >> 0x32U)))) 
                                                   - vlSelf->sh4_fpu_divsqrt__DOT__trial)
                                                   : 
                                                  ((0xffffffcU 
                                                    & (vlSelf->sh4_fpu_divsqrt__DOT__rem 
                                                       << 2U)) 
                                                   | (3U 
                                                      & (IData)(
                                                                (vlSelf->sh4_fpu_divsqrt__DOT__rad 
                                                                 >> 0x32U))))));
        vlSelf->sh4_fpu_divsqrt__DOT__root_n = ((0x3fffffeU 
                                                 & (vlSelf->sh4_fpu_divsqrt__DOT__root 
                                                    << 1U)) 
                                                | (IData)(vlSelf->sh4_fpu_divsqrt__DOT__ge));
        vlSelf->sh4_fpu_divsqrt__DOT__m24 = (0xffffffU 
                                             & (vlSelf->sh4_fpu_divsqrt__DOT__root 
                                                >> 2U));
        vlSelf->sh4_fpu_divsqrt__DOT__guard = (1U & 
                                               (vlSelf->sh4_fpu_divsqrt__DOT__root 
                                                >> 1U));
        vlSelf->sh4_fpu_divsqrt__DOT__sticky = (1U 
                                                & (vlSelf->sh4_fpu_divsqrt__DOT__root 
                                                   | (0U 
                                                      != vlSelf->sh4_fpu_divsqrt__DOT__rem)));
        vlSelf->sh4_fpu_divsqrt__DOT__ex_f = vlSelf->sh4_fpu_divsqrt__DOT__ex_r;
    } else {
        vlSelf->sh4_fpu_divsqrt__DOT__ge = (vlSelf->sh4_fpu_divsqrt__DOT__rem 
                                            >= vlSelf->sh4_fpu_divsqrt__DOT__dv);
        vlSelf->sh4_fpu_divsqrt__DOT__rem_n = (0xfffffffU 
                                               & VL_SHIFTL_III(28,28,32, 
                                                               ((IData)(vlSelf->sh4_fpu_divsqrt__DOT__ge)
                                                                 ? 
                                                                (vlSelf->sh4_fpu_divsqrt__DOT__rem 
                                                                 - vlSelf->sh4_fpu_divsqrt__DOT__dv)
                                                                 : vlSelf->sh4_fpu_divsqrt__DOT__rem), 1U));
        vlSelf->sh4_fpu_divsqrt__DOT__root_n = vlSelf->sh4_fpu_divsqrt__DOT__root;
        vlSelf->sh4_fpu_divsqrt__DOT__trial = 0U;
        vlSelf->sh4_fpu_divsqrt__DOT__q_n = ((0x7fffffeU 
                                              & (vlSelf->sh4_fpu_divsqrt__DOT__q 
                                                 << 1U)) 
                                             | (IData)(vlSelf->sh4_fpu_divsqrt__DOT__ge));
        if ((0x4000000U & vlSelf->sh4_fpu_divsqrt__DOT__q)) {
            vlSelf->sh4_fpu_divsqrt__DOT__m24 = (0xffffffU 
                                                 & (vlSelf->sh4_fpu_divsqrt__DOT__q 
                                                    >> 3U));
            vlSelf->sh4_fpu_divsqrt__DOT__guard = (1U 
                                                   & (vlSelf->sh4_fpu_divsqrt__DOT__q 
                                                      >> 2U));
            vlSelf->sh4_fpu_divsqrt__DOT__sticky = 
                ((0U != (3U & vlSelf->sh4_fpu_divsqrt__DOT__q)) 
                 | (0U != vlSelf->sh4_fpu_divsqrt__DOT__rem));
            vlSelf->sh4_fpu_divsqrt__DOT__ex_f = vlSelf->sh4_fpu_divsqrt__DOT__ex_r;
        } else {
            vlSelf->sh4_fpu_divsqrt__DOT__m24 = (0xffffffU 
                                                 & (vlSelf->sh4_fpu_divsqrt__DOT__q 
                                                    >> 2U));
            vlSelf->sh4_fpu_divsqrt__DOT__guard = (1U 
                                                   & (vlSelf->sh4_fpu_divsqrt__DOT__q 
                                                      >> 1U));
            vlSelf->sh4_fpu_divsqrt__DOT__sticky = 
                (1U & (vlSelf->sh4_fpu_divsqrt__DOT__q 
                       | (0U != vlSelf->sh4_fpu_divsqrt__DOT__rem)));
            vlSelf->sh4_fpu_divsqrt__DOT__ex_f = (0x3ffU 
                                                  & ((IData)(vlSelf->sh4_fpu_divsqrt__DOT__ex_r) 
                                                     - (IData)(1U)));
        }
    }
    __Vfunc_kind__0__dn = vlSelf->in_dn;
    __Vfunc_kind__0__x = vlSelf->in_a;
    __Vfunc_kind__0__e = (0xffU & (__Vfunc_kind__0__x 
                                   >> 0x17U));
    __Vfunc_kind__0__f = (0x7fffffU & __Vfunc_kind__0__x);
    __Vfunc_kind__0__Vfuncout = ((0xffU == (IData)(__Vfunc_kind__0__e))
                                  ? ((0U == __Vfunc_kind__0__f)
                                      ? 2U : ((0x400000U 
                                               & __Vfunc_kind__0__f)
                                               ? 4U
                                               : 3U))
                                  : ((0U == (IData)(__Vfunc_kind__0__e))
                                      ? ((0U == __Vfunc_kind__0__f)
                                          ? 0U : ((IData)(__Vfunc_kind__0__dn)
                                                   ? 0U
                                                   : 5U))
                                      : 1U));
    sh4_fpu_divsqrt__DOT__ka = __Vfunc_kind__0__Vfuncout;
    __Vfunc_kind__1__dn = vlSelf->in_dn;
    __Vfunc_kind__1__x = vlSelf->in_b;
    __Vfunc_kind__1__e = (0xffU & (__Vfunc_kind__1__x 
                                   >> 0x17U));
    __Vfunc_kind__1__f = (0x7fffffU & __Vfunc_kind__1__x);
    __Vfunc_kind__1__Vfuncout = ((0xffU == (IData)(__Vfunc_kind__1__e))
                                  ? ((0U == __Vfunc_kind__1__f)
                                      ? 2U : ((0x400000U 
                                               & __Vfunc_kind__1__f)
                                               ? 4U
                                               : 3U))
                                  : ((0U == (IData)(__Vfunc_kind__1__e))
                                      ? ((0U == __Vfunc_kind__1__f)
                                          ? 0U : ((IData)(__Vfunc_kind__1__dn)
                                                   ? 0U
                                                   : 5U))
                                      : 1U));
    sh4_fpu_divsqrt__DOT__kb = __Vfunc_kind__1__Vfuncout;
    vlSelf->sh4_fpu_divsqrt__DOT__sp_v = 1U;
    vlSelf->sh4_fpu_divsqrt__DOT__sp_res = 0U;
    vlSelf->sh4_fpu_divsqrt__DOT__sp_fl = 0U;
    if (vlSelf->in_sqrt) {
        vlSelf->sh4_fpu_divsqrt__DOT__s_r = (1U & (vlSelf->in_a 
                                                   >> 0x1fU));
        if ((4U == (IData)(sh4_fpu_divsqrt__DOT__ka))) {
            vlSelf->sh4_fpu_divsqrt__DOT__sp_res = 0x7fbfffffU;
            vlSelf->sh4_fpu_divsqrt__DOT__sp_fl = (0x10U 
                                                   | (IData)(vlSelf->sh4_fpu_divsqrt__DOT__sp_fl));
        } else if ((3U == (IData)(sh4_fpu_divsqrt__DOT__ka))) {
            vlSelf->sh4_fpu_divsqrt__DOT__sp_res = 0x7fbfffffU;
        } else if ((5U == (IData)(sh4_fpu_divsqrt__DOT__ka))) {
            vlSelf->sh4_fpu_divsqrt__DOT__sp_fl = (0x20U 
                                                   | (IData)(vlSelf->sh4_fpu_divsqrt__DOT__sp_fl));
        } else if ((0U == (IData)(sh4_fpu_divsqrt__DOT__ka))) {
            vlSelf->sh4_fpu_divsqrt__DOT__sp_res = 
                (0x80000000U & vlSelf->in_a);
        } else if ((vlSelf->in_a >> 0x1fU)) {
            vlSelf->sh4_fpu_divsqrt__DOT__sp_res = 0x7fbfffffU;
            vlSelf->sh4_fpu_divsqrt__DOT__sp_fl = (0x10U 
                                                   | (IData)(vlSelf->sh4_fpu_divsqrt__DOT__sp_fl));
        } else if ((2U == (IData)(sh4_fpu_divsqrt__DOT__ka))) {
            vlSelf->sh4_fpu_divsqrt__DOT__sp_res = vlSelf->in_a;
        } else {
            vlSelf->sh4_fpu_divsqrt__DOT__sp_v = 0U;
        }
    } else {
        vlSelf->sh4_fpu_divsqrt__DOT__s_r = (1U & (
                                                   (vlSelf->in_a 
                                                    ^ vlSelf->in_b) 
                                                   >> 0x1fU));
        if (((4U == (IData)(sh4_fpu_divsqrt__DOT__ka)) 
             | (4U == (IData)(sh4_fpu_divsqrt__DOT__kb)))) {
            vlSelf->sh4_fpu_divsqrt__DOT__sp_res = 0x7fbfffffU;
            vlSelf->sh4_fpu_divsqrt__DOT__sp_fl = (0x10U 
                                                   | (IData)(vlSelf->sh4_fpu_divsqrt__DOT__sp_fl));
        } else if (((3U == (IData)(sh4_fpu_divsqrt__DOT__ka)) 
                    | (3U == (IData)(sh4_fpu_divsqrt__DOT__kb)))) {
            vlSelf->sh4_fpu_divsqrt__DOT__sp_res = 0x7fbfffffU;
        } else if (((5U == (IData)(sh4_fpu_divsqrt__DOT__ka)) 
                    | (5U == (IData)(sh4_fpu_divsqrt__DOT__kb)))) {
            vlSelf->sh4_fpu_divsqrt__DOT__sp_fl = (0x20U 
                                                   | (IData)(vlSelf->sh4_fpu_divsqrt__DOT__sp_fl));
        } else if ((((0U == (IData)(sh4_fpu_divsqrt__DOT__ka)) 
                     & (0U == (IData)(sh4_fpu_divsqrt__DOT__kb))) 
                    | ((2U == (IData)(sh4_fpu_divsqrt__DOT__ka)) 
                       & (2U == (IData)(sh4_fpu_divsqrt__DOT__kb))))) {
            vlSelf->sh4_fpu_divsqrt__DOT__sp_res = 0x7fbfffffU;
            vlSelf->sh4_fpu_divsqrt__DOT__sp_fl = (0x10U 
                                                   | (IData)(vlSelf->sh4_fpu_divsqrt__DOT__sp_fl));
        } else if ((2U == (IData)(sh4_fpu_divsqrt__DOT__ka))) {
            vlSelf->sh4_fpu_divsqrt__DOT__sp_res = 
                (0x7f800000U | ((IData)(vlSelf->sh4_fpu_divsqrt__DOT__s_r) 
                                << 0x1fU));
        } else if ((2U == (IData)(sh4_fpu_divsqrt__DOT__kb))) {
            vlSelf->sh4_fpu_divsqrt__DOT__sp_res = 
                ((IData)(vlSelf->sh4_fpu_divsqrt__DOT__s_r) 
                 << 0x1fU);
        } else if ((0U == (IData)(sh4_fpu_divsqrt__DOT__kb))) {
            vlSelf->sh4_fpu_divsqrt__DOT__sp_res = 
                (0x7f800000U | ((IData)(vlSelf->sh4_fpu_divsqrt__DOT__s_r) 
                                << 0x1fU));
            vlSelf->sh4_fpu_divsqrt__DOT__sp_fl = (8U 
                                                   | (IData)(vlSelf->sh4_fpu_divsqrt__DOT__sp_fl));
        } else if ((0U == (IData)(sh4_fpu_divsqrt__DOT__ka))) {
            vlSelf->sh4_fpu_divsqrt__DOT__sp_res = 
                ((IData)(vlSelf->sh4_fpu_divsqrt__DOT__s_r) 
                 << 0x1fU);
        } else {
            vlSelf->sh4_fpu_divsqrt__DOT__sp_v = 0U;
        }
    }
    __Vfunc_rnd_pack__2__rm = vlSelf->sh4_fpu_divsqrt__DOT__rm_r;
    __Vfunc_rnd_pack__2__sticky = vlSelf->sh4_fpu_divsqrt__DOT__sticky;
    __Vfunc_rnd_pack__2__guard = vlSelf->sh4_fpu_divsqrt__DOT__guard;
    __Vfunc_rnd_pack__2__m24 = vlSelf->sh4_fpu_divsqrt__DOT__m24;
    __Vfunc_rnd_pack__2__ex = vlSelf->sh4_fpu_divsqrt__DOT__ex_f;
    __Vfunc_rnd_pack__2__s = vlSelf->sh4_fpu_divsqrt__DOT__s_q;
    __Vfunc_rnd_pack__2__up = (((~ (IData)(__Vfunc_rnd_pack__2__rm)) 
                                & (IData)(__Vfunc_rnd_pack__2__guard)) 
                               & ((IData)(__Vfunc_rnd_pack__2__sticky) 
                                  | __Vfunc_rnd_pack__2__m24));
    __Vfunc_rnd_pack__2__carry = (1U & ((__Vfunc_rnd_pack__2__m24 
                                         + (IData)(__Vfunc_rnd_pack__2__up)) 
                                        >> 0x18U));
    __Vfunc_rnd_pack__2__mr = (0xffffffU & (__Vfunc_rnd_pack__2__m24 
                                            + (IData)(__Vfunc_rnd_pack__2__up)));
    if (__Vfunc_rnd_pack__2__carry) {
        __Vfunc_rnd_pack__2__e6 = (0x3ffU & ((IData)(1U) 
                                             + (IData)(__Vfunc_rnd_pack__2__ex)));
        __Vfunc_rnd_pack__2__mr = 0x800000U;
    } else {
        __Vfunc_rnd_pack__2__e6 = (0x3ffU & (IData)(__Vfunc_rnd_pack__2__ex));
    }
    __Vfunc_rnd_pack__2__fl = 0U;
    __Vfunc_rnd_pack__2__res = 0U;
    if (VL_GTES_III(32, 0U, VL_EXTENDS_II(32,10, (IData)(__Vfunc_rnd_pack__2__e6)))) {
        __Vfunc_rnd_pack__2__res = ((IData)(__Vfunc_rnd_pack__2__s) 
                                    << 0x1fU);
        __Vfunc_rnd_pack__2__fl = (3U | (IData)(__Vfunc_rnd_pack__2__fl));
    } else if (VL_LTES_III(32, 0xffU, VL_EXTENDS_II(32,10, (IData)(__Vfunc_rnd_pack__2__e6)))) {
        __Vfunc_rnd_pack__2__res = ((IData)(__Vfunc_rnd_pack__2__rm)
                                     ? (0x7f7fffffU 
                                        | ((IData)(__Vfunc_rnd_pack__2__s) 
                                           << 0x1fU))
                                     : (0x7f800000U 
                                        | ((IData)(__Vfunc_rnd_pack__2__s) 
                                           << 0x1fU)));
        __Vfunc_rnd_pack__2__fl = (4U | (IData)(__Vfunc_rnd_pack__2__fl));
        __Vfunc_rnd_pack__2__fl = (1U | (IData)(__Vfunc_rnd_pack__2__fl));
    } else {
        __Vfunc_rnd_pack__2__res = (((IData)(__Vfunc_rnd_pack__2__s) 
                                     << 0x1fU) | ((0x7f800000U 
                                                   & ((IData)(__Vfunc_rnd_pack__2__e6) 
                                                      << 0x17U)) 
                                                  | (0x7fffffU 
                                                     & __Vfunc_rnd_pack__2__mr)));
        __Vfunc_rnd_pack__2__fl = ((0x3eU & (IData)(__Vfunc_rnd_pack__2__fl)) 
                                   | ((IData)(__Vfunc_rnd_pack__2__guard) 
                                      | (IData)(__Vfunc_rnd_pack__2__sticky)));
    }
    __Vfunc_rnd_pack__2__Vfuncout = (((QData)((IData)(__Vfunc_rnd_pack__2__fl)) 
                                      << 0x20U) | (QData)((IData)(__Vfunc_rnd_pack__2__res)));
    sh4_fpu_divsqrt__DOT__rp = __Vfunc_rnd_pack__2__Vfuncout;
    if (vlSelf->sh4_fpu_divsqrt__DOT__spec) {
        vlSelf->out_res = vlSelf->sh4_fpu_divsqrt__DOT__res_r;
        vlSelf->out_flags = (0x3fU & (IData)(vlSelf->sh4_fpu_divsqrt__DOT__fl_r));
    } else {
        vlSelf->out_res = (IData)(sh4_fpu_divsqrt__DOT__rp);
        vlSelf->out_flags = (0x3fU & (IData)((sh4_fpu_divsqrt__DOT__rp 
                                              >> 0x20U)));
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
    vlSelf->in_sqrt = VL_RAND_RESET_I(1);
    vlSelf->in_a = VL_RAND_RESET_I(32);
    vlSelf->in_b = VL_RAND_RESET_I(32);
    vlSelf->in_rm = VL_RAND_RESET_I(1);
    vlSelf->in_dn = VL_RAND_RESET_I(1);
    vlSelf->busy = VL_RAND_RESET_I(1);
    vlSelf->out_v = VL_RAND_RESET_I(1);
    vlSelf->out_res = VL_RAND_RESET_I(32);
    vlSelf->out_flags = VL_RAND_RESET_I(6);
    vlSelf->sh4_fpu_divsqrt__DOT__sp_v = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_divsqrt__DOT__sp_res = VL_RAND_RESET_I(32);
    vlSelf->sh4_fpu_divsqrt__DOT__sp_fl = VL_RAND_RESET_I(6);
    vlSelf->sh4_fpu_divsqrt__DOT__s_r = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_divsqrt__DOT__st = VL_RAND_RESET_I(2);
    vlSelf->sh4_fpu_divsqrt__DOT__sq = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_divsqrt__DOT__rm_r = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_divsqrt__DOT__s_q = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_divsqrt__DOT__cnt = VL_RAND_RESET_I(5);
    vlSelf->sh4_fpu_divsqrt__DOT__rem = VL_RAND_RESET_I(28);
    vlSelf->sh4_fpu_divsqrt__DOT__q = VL_RAND_RESET_I(27);
    vlSelf->sh4_fpu_divsqrt__DOT__dv = VL_RAND_RESET_I(24);
    vlSelf->sh4_fpu_divsqrt__DOT__rad = VL_RAND_RESET_Q(52);
    vlSelf->sh4_fpu_divsqrt__DOT__ex_r = VL_RAND_RESET_I(10);
    vlSelf->sh4_fpu_divsqrt__DOT__root = VL_RAND_RESET_I(26);
    vlSelf->sh4_fpu_divsqrt__DOT__trial = VL_RAND_RESET_I(28);
    vlSelf->sh4_fpu_divsqrt__DOT__rem_n = VL_RAND_RESET_I(28);
    vlSelf->sh4_fpu_divsqrt__DOT__ge = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_divsqrt__DOT__q_n = VL_RAND_RESET_I(27);
    vlSelf->sh4_fpu_divsqrt__DOT__root_n = VL_RAND_RESET_I(26);
    vlSelf->sh4_fpu_divsqrt__DOT__guard = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_divsqrt__DOT__sticky = VL_RAND_RESET_I(1);
    vlSelf->sh4_fpu_divsqrt__DOT__m24 = VL_RAND_RESET_I(24);
    vlSelf->sh4_fpu_divsqrt__DOT__ex_f = VL_RAND_RESET_I(10);
    vlSelf->sh4_fpu_divsqrt__DOT__res_r = VL_RAND_RESET_I(32);
    vlSelf->sh4_fpu_divsqrt__DOT__fl_r = VL_RAND_RESET_I(6);
    vlSelf->sh4_fpu_divsqrt__DOT__spec = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__clk__0 = VL_RAND_RESET_I(1);
}
