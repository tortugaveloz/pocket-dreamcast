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
    CData/*0:0*/ sh4_fpu_misc__DOT__a_z;
    sh4_fpu_misc__DOT__a_z = 0;
    CData/*0:0*/ sh4_fpu_misc__DOT__b_z;
    sh4_fpu_misc__DOT__b_z = 0;
    IData/*30:0*/ sh4_fpu_misc__DOT__ma;
    sh4_fpu_misc__DOT__ma = 0;
    IData/*30:0*/ sh4_fpu_misc__DOT__mb;
    sh4_fpu_misc__DOT__mb = 0;
    // Body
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
    vlSelf->sh4_fpu_misc__DOT__mi2 = ((0x96U <= (0xffU 
                                                 & (vlSelf->sh4_fpu_misc__DOT__a1 
                                                    >> 0x17U)))
                                       ? VL_SHIFTL_III(32,32,8, 
                                                       (0x800000U 
                                                        | (0x7fffffU 
                                                           & vlSelf->sh4_fpu_misc__DOT__a1)), 
                                                       (0xffU 
                                                        & ((vlSelf->sh4_fpu_misc__DOT__a1 
                                                            >> 0x17U) 
                                                           - (IData)(0x96U))))
                                       : VL_SHIFTR_III(32,32,8, 
                                                       (0x800000U 
                                                        | (0x7fffffU 
                                                           & vlSelf->sh4_fpu_misc__DOT__a1)), 
                                                       (0xffU 
                                                        & ((IData)(0x96U) 
                                                           - 
                                                           (vlSelf->sh4_fpu_misc__DOT__a1 
                                                            >> 0x17U)))));
    vlSelf->sh4_fpu_misc__DOT__cls2 = vlSelf->sh4_fpu_misc__DOT__cls1;
    vlSelf->out_v = ((IData)(vlSelf->sh4_fpu_misc__DOT__v3) 
                     & (~ (IData)(vlSelf->rst)));
    vlSelf->sh4_fpu_misc__DOT__lz3 = vlSelf->sh4_fpu_misc__DOT__lz2;
    vlSelf->sh4_fpu_misc__DOT__rm3 = vlSelf->sh4_fpu_misc__DOT__rm2;
    vlSelf->sh4_fpu_misc__DOT__a_zero3 = vlSelf->sh4_fpu_misc__DOT__a_zero2;
    vlSelf->out_res = 0U;
    vlSelf->sh4_fpu_misc__DOT__fs3 = vlSelf->sh4_fpu_misc__DOT__fs2;
    vlSelf->sh4_fpu_misc__DOT__sh3 = VL_SHIFTL_III(32,32,6, vlSelf->sh4_fpu_misc__DOT__mag2, (IData)(vlSelf->sh4_fpu_misc__DOT__lz2));
    vlSelf->out_t = 0U;
    if ((0U != (IData)(vlSelf->sh4_fpu_misc__DOT__op3))) {
        if ((1U != (IData)(vlSelf->sh4_fpu_misc__DOT__op3))) {
            vlSelf->out_t = vlSelf->sh4_fpu_misc__DOT__t3;
        }
    }
    vlSelf->out_flags = 0U;
    if ((0U == (IData)(vlSelf->sh4_fpu_misc__DOT__op3))) {
        vlSelf->out_res = (IData)(vlSelf->sh4_fpu_misc__DOT__rp_f);
        vlSelf->out_flags = (0x3fU & (IData)((vlSelf->sh4_fpu_misc__DOT__rp_f 
                                              >> 0x20U)));
    } else if ((1U == (IData)(vlSelf->sh4_fpu_misc__DOT__op3))) {
        vlSelf->out_res = vlSelf->sh4_fpu_misc__DOT__tr3;
        vlSelf->out_flags = (0x3fU & (IData)(vlSelf->sh4_fpu_misc__DOT__tfl3));
    } else {
        vlSelf->out_flags = (0x3fU & (IData)(vlSelf->sh4_fpu_misc__DOT__fl3));
    }
    vlSelf->sh4_fpu_misc__DOT__cls1 = (((~ (vlSelf->in_a 
                                            >> 0x1fU)) 
                                        & (0x7f800000U 
                                           < (0x7fffffffU 
                                              & vlSelf->in_a)))
                                        ? 0U : (((~ 
                                                  (vlSelf->in_a 
                                                   >> 0x1fU)) 
                                                 & (0x4effffffU 
                                                    < 
                                                    (0x7fffffffU 
                                                     & vlSelf->in_a)))
                                                 ? 1U
                                                 : 
                                                (((vlSelf->in_a 
                                                   >> 0x1fU) 
                                                  & (0x4f000000U 
                                                     < 
                                                     (0x7fffffffU 
                                                      & vlSelf->in_a)))
                                                  ? 2U
                                                  : 
                                                 ((0x7fU 
                                                   > 
                                                   (0xffU 
                                                    & (vlSelf->in_a 
                                                       >> 0x17U)))
                                                   ? 3U
                                                   : 4U))));
    vlSelf->sh4_fpu_misc__DOT__v3 = ((IData)(vlSelf->sh4_fpu_misc__DOT__v2) 
                                     & (~ (IData)(vlSelf->rst)));
    vlSelf->sh4_fpu_misc__DOT__rm2 = vlSelf->sh4_fpu_misc__DOT__rm1;
    vlSelf->sh4_fpu_misc__DOT__a_zero2 = (0U == vlSelf->sh4_fpu_misc__DOT__a1);
    vlSelf->sh4_fpu_misc__DOT__tr3 = vlSelf->sh4_fpu_misc__DOT__t_res;
    vlSelf->sh4_fpu_misc__DOT__fs2 = vlSelf->sh4_fpu_misc__DOT__fs1;
    vlSelf->sh4_fpu_misc__DOT__lz2 = vlSelf->sh4_fpu_misc__DOT__lzc;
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
    vlSelf->sh4_fpu_misc__DOT__mag2 = vlSelf->sh4_fpu_misc__DOT__mag1;
    vlSelf->sh4_fpu_misc__DOT__t3 = vlSelf->sh4_fpu_misc__DOT__t2;
    vlSelf->sh4_fpu_misc__DOT__tfl3 = vlSelf->sh4_fpu_misc__DOT__t_fl;
    vlSelf->sh4_fpu_misc__DOT__op3 = vlSelf->sh4_fpu_misc__DOT__op2;
    vlSelf->sh4_fpu_misc__DOT__fl3 = vlSelf->sh4_fpu_misc__DOT__fl2;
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
    vlSelf->sh4_fpu_misc__DOT__v2 = ((IData)(vlSelf->sh4_fpu_misc__DOT__v1) 
                                     & (~ (IData)(vlSelf->rst)));
    vlSelf->sh4_fpu_misc__DOT__rm1 = vlSelf->in_rm;
    vlSelf->sh4_fpu_misc__DOT__a1 = vlSelf->in_a;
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
    if ((vlSelf->in_a >> 0x1fU)) {
        vlSelf->sh4_fpu_misc__DOT__fs1 = 1U;
        vlSelf->sh4_fpu_misc__DOT__mag1 = ((IData)(1U) 
                                           + (~ vlSelf->in_a));
    } else {
        vlSelf->sh4_fpu_misc__DOT__fs1 = 0U;
        vlSelf->sh4_fpu_misc__DOT__mag1 = vlSelf->in_a;
    }
    vlSelf->sh4_fpu_misc__DOT__t2 = vlSelf->sh4_fpu_misc__DOT__t1;
    vlSelf->sh4_fpu_misc__DOT__op2 = vlSelf->sh4_fpu_misc__DOT__op1;
    vlSelf->sh4_fpu_misc__DOT__fl2 = vlSelf->sh4_fpu_misc__DOT__fl1;
    vlSelf->sh4_fpu_misc__DOT__v1 = ((IData)(vlSelf->in_v) 
                                     & (~ (IData)(vlSelf->rst)));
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
    vlSelf->sh4_fpu_misc__DOT__t1 = (((1U & (IData)(vlSelf->in_op))
                                       ? (IData)(vlSelf->sh4_fpu_misc__DOT__gt)
                                       : (IData)(vlSelf->sh4_fpu_misc__DOT__eq)) 
                                     & (~ ((IData)(vlSelf->sh4_fpu_misc__DOT__a_nan) 
                                           | (IData)(vlSelf->sh4_fpu_misc__DOT__b_nan))));
    vlSelf->sh4_fpu_misc__DOT__op1 = vlSelf->in_op;
    vlSelf->sh4_fpu_misc__DOT__fl1 = 0U;
    vlSelf->sh4_fpu_misc__DOT__fl1 = ((0x2fU & (IData)(vlSelf->sh4_fpu_misc__DOT__fl1)) 
                                      | (((IData)(vlSelf->sh4_fpu_misc__DOT__a_snan) 
                                          | (IData)(vlSelf->sh4_fpu_misc__DOT__b_snan)) 
                                         << 4U));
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
            VL_FATAL_MT("../../rtl/sh4_fpu_misc.sv", 2, "", "Input combinational region did not converge.");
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
            VL_FATAL_MT("../../rtl/sh4_fpu_misc.sv", 2, "", "NBA region did not converge.");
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
                VL_FATAL_MT("../../rtl/sh4_fpu_misc.sv", 2, "", "Active region did not converge.");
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
