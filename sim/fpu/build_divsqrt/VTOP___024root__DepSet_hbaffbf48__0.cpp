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
    CData/*2:0*/ sh4_fpu_divsqrt__DOT__ka;
    sh4_fpu_divsqrt__DOT__ka = 0;
    CData/*2:0*/ sh4_fpu_divsqrt__DOT__kb;
    sh4_fpu_divsqrt__DOT__kb = 0;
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
    // Body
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
    CData/*2:0*/ __Vdly__sh4_fpu_divsqrt__DOT__st;
    __Vdly__sh4_fpu_divsqrt__DOT__st = 0;
    CData/*4:0*/ __Vdly__sh4_fpu_divsqrt__DOT__cnt;
    __Vdly__sh4_fpu_divsqrt__DOT__cnt = 0;
    // Body
    __Vdly__sh4_fpu_divsqrt__DOT__cnt = vlSelf->sh4_fpu_divsqrt__DOT__cnt;
    __Vdly__sh4_fpu_divsqrt__DOT__st = vlSelf->sh4_fpu_divsqrt__DOT__st;
    vlSelf->out_v = 0U;
    if (vlSelf->rst) {
        __Vdly__sh4_fpu_divsqrt__DOT__st = 0U;
    } else if ((4U & (IData)(vlSelf->sh4_fpu_divsqrt__DOT__st))) {
        if ((2U & (IData)(vlSelf->sh4_fpu_divsqrt__DOT__st))) {
            __Vdly__sh4_fpu_divsqrt__DOT__st = 0U;
        } else if ((1U & (IData)(vlSelf->sh4_fpu_divsqrt__DOT__st))) {
            __Vdly__sh4_fpu_divsqrt__DOT__st = 0U;
        } else {
            vlSelf->out_v = 1U;
            __Vdly__sh4_fpu_divsqrt__DOT__st = 0U;
        }
    } else if ((2U & (IData)(vlSelf->sh4_fpu_divsqrt__DOT__st))) {
        if ((1U & (IData)(vlSelf->sh4_fpu_divsqrt__DOT__st))) {
            if (vlSelf->sh4_fpu_divsqrt__DOT__spec) {
                vlSelf->sh4_fpu_divsqrt__DOT__res_o 
                    = vlSelf->sh4_fpu_divsqrt__DOT__res_r;
                vlSelf->sh4_fpu_divsqrt__DOT__fl_o 
                    = (0x3fU & (IData)(vlSelf->sh4_fpu_divsqrt__DOT__fl_r));
            } else {
                vlSelf->sh4_fpu_divsqrt__DOT__res_o 
                    = (IData)(vlSelf->sh4_fpu_divsqrt__DOT__rp);
                vlSelf->sh4_fpu_divsqrt__DOT__fl_o 
                    = (0x3fU & (IData)((vlSelf->sh4_fpu_divsqrt__DOT__rp 
                                        >> 0x20U)));
            }
            __Vdly__sh4_fpu_divsqrt__DOT__st = 4U;
        } else {
            vlSelf->sh4_fpu_divsqrt__DOT__rem_nz = 
                (0U != vlSelf->sh4_fpu_divsqrt__DOT__rem);
            __Vdly__sh4_fpu_divsqrt__DOT__st = 3U;
        }
    } else if ((1U & (IData)(vlSelf->sh4_fpu_divsqrt__DOT__st))) {
        __Vdly__sh4_fpu_divsqrt__DOT__cnt = (0x1fU 
                                             & ((IData)(vlSelf->sh4_fpu_divsqrt__DOT__cnt) 
                                                - (IData)(1U)));
        if (vlSelf->sh4_fpu_divsqrt__DOT__sq) {
            vlSelf->sh4_fpu_divsqrt__DOT__rad = (0xffffffffffffcULL 
                                                 & (vlSelf->sh4_fpu_divsqrt__DOT__rad 
                                                    << 2U));
        }
        vlSelf->sh4_fpu_divsqrt__DOT__rem = vlSelf->sh4_fpu_divsqrt__DOT__rem_n;
        vlSelf->sh4_fpu_divsqrt__DOT__q = vlSelf->sh4_fpu_divsqrt__DOT__q_n;
        vlSelf->sh4_fpu_divsqrt__DOT__root = vlSelf->sh4_fpu_divsqrt__DOT__root_n;
        if ((1U == (IData)(vlSelf->sh4_fpu_divsqrt__DOT__cnt))) {
            __Vdly__sh4_fpu_divsqrt__DOT__st = 2U;
        }
    } else if (vlSelf->in_v) {
        vlSelf->sh4_fpu_divsqrt__DOT__sq = vlSelf->in_sqrt;
        vlSelf->sh4_fpu_divsqrt__DOT__rm_r = vlSelf->in_rm;
        vlSelf->sh4_fpu_divsqrt__DOT__s_q = vlSelf->sh4_fpu_divsqrt__DOT__s_r;
        if (vlSelf->sh4_fpu_divsqrt__DOT__sp_v) {
            vlSelf->sh4_fpu_divsqrt__DOT__res_r = vlSelf->sh4_fpu_divsqrt__DOT__sp_res;
            vlSelf->sh4_fpu_divsqrt__DOT__fl_r = vlSelf->sh4_fpu_divsqrt__DOT__sp_fl;
            __Vdly__sh4_fpu_divsqrt__DOT__st = 3U;
        } else {
            __Vdly__sh4_fpu_divsqrt__DOT__st = 1U;
            if (vlSelf->in_sqrt) {
                __Vdly__sh4_fpu_divsqrt__DOT__cnt = 0x1aU;
                vlSelf->sh4_fpu_divsqrt__DOT__rem = 0U;
                vlSelf->sh4_fpu_divsqrt__DOT__rad = 
                    (0xfffffffffffffULL & ((0x800000U 
                                            & vlSelf->in_a)
                                            ? VL_SHIFTL_QQI(52,52,32, 
                                                            (0x800000ULL 
                                                             | (QData)((IData)(
                                                                               (0x7fffffU 
                                                                                & vlSelf->in_a)))), 0x1bU)
                                            : VL_SHIFTL_QQI(52,52,32, 
                                                            (0x800000ULL 
                                                             | (QData)((IData)(
                                                                               (0x7fffffU 
                                                                                & vlSelf->in_a)))), 0x1cU)));
                vlSelf->sh4_fpu_divsqrt__DOT__ex_r 
                    = (0x1ffU & VL_SHIFTR_III(9,9,32, 
                                              (0x1ffU 
                                               & ((IData)(0x7fU) 
                                                  + 
                                                  (0xffU 
                                                   & (vlSelf->in_a 
                                                      >> 0x17U)))), 1U));
            } else {
                __Vdly__sh4_fpu_divsqrt__DOT__cnt = 0x1bU;
                vlSelf->sh4_fpu_divsqrt__DOT__rem = 
                    (0x800000U | (0x7fffffU & vlSelf->in_a));
                vlSelf->sh4_fpu_divsqrt__DOT__ex_r 
                    = (0x3ffU & ((IData)(0x7fU) + (
                                                   (0xffU 
                                                    & (vlSelf->in_a 
                                                       >> 0x17U)) 
                                                   - 
                                                   (0xffU 
                                                    & (vlSelf->in_b 
                                                       >> 0x17U)))));
            }
            vlSelf->sh4_fpu_divsqrt__DOT__q = 0U;
            vlSelf->sh4_fpu_divsqrt__DOT__root = 0U;
            vlSelf->sh4_fpu_divsqrt__DOT__dv = (0x800000U 
                                                | (0x7fffffU 
                                                   & vlSelf->in_b));
        }
    }
    vlSelf->sh4_fpu_divsqrt__DOT__cnt = __Vdly__sh4_fpu_divsqrt__DOT__cnt;
    vlSelf->out_res = vlSelf->sh4_fpu_divsqrt__DOT__res_o;
    vlSelf->out_flags = vlSelf->sh4_fpu_divsqrt__DOT__fl_o;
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
                                                   | (IData)(vlSelf->sh4_fpu_divsqrt__DOT__rem_nz)));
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
                 | (IData)(vlSelf->sh4_fpu_divsqrt__DOT__rem_nz));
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
                       | (IData)(vlSelf->sh4_fpu_divsqrt__DOT__rem_nz)));
            vlSelf->sh4_fpu_divsqrt__DOT__ex_f = (0x3ffU 
                                                  & ((IData)(vlSelf->sh4_fpu_divsqrt__DOT__ex_r) 
                                                     - (IData)(1U)));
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
    vlSelf->sh4_fpu_divsqrt__DOT__rp = __Vfunc_rnd_pack__2__Vfuncout;
    if ((((0U == (IData)(vlSelf->sh4_fpu_divsqrt__DOT__st)) 
          & (IData)(vlSelf->in_v)) & (IData)(vlSelf->sh4_fpu_divsqrt__DOT__sp_v))) {
        vlSelf->sh4_fpu_divsqrt__DOT__spec = 1U;
    } else if (((0U == (IData)(vlSelf->sh4_fpu_divsqrt__DOT__st)) 
                & (IData)(vlSelf->in_v))) {
        vlSelf->sh4_fpu_divsqrt__DOT__spec = 0U;
    }
    vlSelf->sh4_fpu_divsqrt__DOT__st = __Vdly__sh4_fpu_divsqrt__DOT__st;
    vlSelf->busy = (1U == (IData)(vlSelf->sh4_fpu_divsqrt__DOT__st));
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
            VL_FATAL_MT("../../rtl/sh4_fpu_divsqrt.sv", 3, "", "Input combinational region did not converge.");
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
            VL_FATAL_MT("../../rtl/sh4_fpu_divsqrt.sv", 3, "", "NBA region did not converge.");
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
                VL_FATAL_MT("../../rtl/sh4_fpu_divsqrt.sv", 3, "", "Active region did not converge.");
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
    if (VL_UNLIKELY((vlSelf->in_sqrt & 0xfeU))) {
        Verilated::overWidthError("in_sqrt");}
    if (VL_UNLIKELY((vlSelf->in_rm & 0xfeU))) {
        Verilated::overWidthError("in_rm");}
    if (VL_UNLIKELY((vlSelf->in_dn & 0xfeU))) {
        Verilated::overWidthError("in_dn");}
}
#endif  // VL_DEBUG
