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
    CData/*0:0*/ sh4_fpu_misc__DOT__fs;
    sh4_fpu_misc__DOT__fs = 0;
    IData/*31:0*/ sh4_fpu_misc__DOT__mag;
    sh4_fpu_misc__DOT__mag = 0;
    IData/*31:0*/ sh4_fpu_misc__DOT__sh;
    sh4_fpu_misc__DOT__sh = 0;
    CData/*5:0*/ sh4_fpu_misc__DOT__lz;
    sh4_fpu_misc__DOT__lz = 0;
    CData/*7:0*/ sh4_fpu_misc__DOT__e;
    sh4_fpu_misc__DOT__e = 0;
    IData/*23:0*/ sh4_fpu_misc__DOT__m24;
    sh4_fpu_misc__DOT__m24 = 0;
    IData/*31:0*/ sh4_fpu_misc__DOT__mi;
    sh4_fpu_misc__DOT__mi = 0;
    IData/*30:0*/ sh4_fpu_misc__DOT__mg;
    sh4_fpu_misc__DOT__mg = 0;
    CData/*0:0*/ sh4_fpu_misc__DOT__a_snan;
    sh4_fpu_misc__DOT__a_snan = 0;
    CData/*0:0*/ sh4_fpu_misc__DOT__b_snan;
    sh4_fpu_misc__DOT__b_snan = 0;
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
    sh4_fpu_misc__DOT__mg = (0x7fffffffU & vlSelf->in_a);
    sh4_fpu_misc__DOT__e = (0xffU & (vlSelf->in_a >> 0x17U));
    sh4_fpu_misc__DOT__m24 = (0x800000U | (0x7fffffU 
                                           & vlSelf->in_a));
    sh4_fpu_misc__DOT__mi = ((0x96U <= (IData)(sh4_fpu_misc__DOT__e))
                              ? VL_SHIFTL_III(32,32,8, sh4_fpu_misc__DOT__m24, 
                                              (0xffU 
                                               & ((IData)(sh4_fpu_misc__DOT__e) 
                                                  - (IData)(0x96U))))
                              : VL_SHIFTR_III(32,32,8, sh4_fpu_misc__DOT__m24, 
                                              (0xffU 
                                               & ((IData)(0x96U) 
                                                  - (IData)(sh4_fpu_misc__DOT__e)))));
    vlSelf->sh4_fpu_misc__DOT__t_fl = 0U;
    if (((~ (vlSelf->in_a >> 0x1fU)) & (0x7f800000U 
                                        < sh4_fpu_misc__DOT__mg))) {
        vlSelf->sh4_fpu_misc__DOT__t_res = 0x80000000U;
        vlSelf->sh4_fpu_misc__DOT__t_fl = (0x10U | (IData)(vlSelf->sh4_fpu_misc__DOT__t_fl));
    } else if (((~ (vlSelf->in_a >> 0x1fU)) & (0x4effffffU 
                                               < sh4_fpu_misc__DOT__mg))) {
        vlSelf->sh4_fpu_misc__DOT__t_res = 0x7fffffffU;
        vlSelf->sh4_fpu_misc__DOT__t_fl = (0x10U | (IData)(vlSelf->sh4_fpu_misc__DOT__t_fl));
    } else if (((vlSelf->in_a >> 0x1fU) & (0x4f000000U 
                                           < sh4_fpu_misc__DOT__mg))) {
        vlSelf->sh4_fpu_misc__DOT__t_res = 0x80000000U;
        vlSelf->sh4_fpu_misc__DOT__t_fl = (0x10U | (IData)(vlSelf->sh4_fpu_misc__DOT__t_fl));
    } else {
        vlSelf->sh4_fpu_misc__DOT__t_res = ((0x7fU 
                                             > (IData)(sh4_fpu_misc__DOT__e))
                                             ? 0U : 
                                            ((vlSelf->in_a 
                                              >> 0x1fU)
                                              ? ((IData)(1U) 
                                                 + 
                                                 (~ sh4_fpu_misc__DOT__mi))
                                              : sh4_fpu_misc__DOT__mi));
    }
    sh4_fpu_misc__DOT__ma = (0x7fffffffU & vlSelf->in_a);
    sh4_fpu_misc__DOT__mb = (0x7fffffffU & vlSelf->in_b);
    vlSelf->sh4_fpu_misc__DOT__a_nan = (0x7f800000U 
                                        < sh4_fpu_misc__DOT__ma);
    vlSelf->sh4_fpu_misc__DOT__b_nan = (0x7f800000U 
                                        < sh4_fpu_misc__DOT__mb);
    sh4_fpu_misc__DOT__a_snan = ((IData)(vlSelf->sh4_fpu_misc__DOT__a_nan) 
                                 & (vlSelf->in_a >> 0x16U));
    sh4_fpu_misc__DOT__b_snan = ((IData)(vlSelf->sh4_fpu_misc__DOT__b_nan) 
                                 & (vlSelf->in_b >> 0x16U));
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
    vlSelf->sh4_fpu_misc__DOT__inval = ((IData)(sh4_fpu_misc__DOT__a_snan) 
                                        | (IData)(sh4_fpu_misc__DOT__b_snan));
    sh4_fpu_misc__DOT__fs = (vlSelf->in_a >> 0x1fU);
    sh4_fpu_misc__DOT__mag = ((IData)(sh4_fpu_misc__DOT__fs)
                               ? ((IData)(1U) + (~ vlSelf->in_a))
                               : vlSelf->in_a);
    sh4_fpu_misc__DOT__lz = 0x20U;
    if ((1U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 0x1fU;
    }
    if ((2U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 0x1eU;
    }
    if ((4U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 0x1dU;
    }
    if ((8U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 0x1cU;
    }
    if ((0x10U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 0x1bU;
    }
    if ((0x20U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 0x1aU;
    }
    if ((0x40U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 0x19U;
    }
    if ((0x80U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 0x18U;
    }
    if ((0x100U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 0x17U;
    }
    if ((0x200U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 0x16U;
    }
    if ((0x400U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 0x15U;
    }
    if ((0x800U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 0x14U;
    }
    if ((0x1000U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 0x13U;
    }
    if ((0x2000U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 0x12U;
    }
    if ((0x4000U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 0x11U;
    }
    if ((0x8000U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 0x10U;
    }
    if ((0x10000U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 0xfU;
    }
    if ((0x20000U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 0xeU;
    }
    if ((0x40000U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 0xdU;
    }
    if ((0x80000U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 0xcU;
    }
    if ((0x100000U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 0xbU;
    }
    if ((0x200000U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 0xaU;
    }
    if ((0x400000U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 9U;
    }
    if ((0x800000U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 8U;
    }
    if ((0x1000000U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 7U;
    }
    if ((0x2000000U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 6U;
    }
    if ((0x4000000U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 5U;
    }
    if ((0x8000000U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 4U;
    }
    if ((0x10000000U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 3U;
    }
    if ((0x20000000U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 2U;
    }
    if ((0x40000000U & sh4_fpu_misc__DOT__mag)) {
        sh4_fpu_misc__DOT__lz = 1U;
    }
    if ((sh4_fpu_misc__DOT__mag >> 0x1fU)) {
        sh4_fpu_misc__DOT__lz = 0U;
    }
    sh4_fpu_misc__DOT__sh = VL_SHIFTL_III(32,32,6, sh4_fpu_misc__DOT__mag, (IData)(sh4_fpu_misc__DOT__lz));
    __Vfunc_rnd_pack__0__rm = vlSelf->in_rm;
    __Vfunc_rnd_pack__0__sticky = (0U != (0x7fU & sh4_fpu_misc__DOT__sh));
    __Vfunc_rnd_pack__0__guard = (1U & (sh4_fpu_misc__DOT__sh 
                                        >> 7U));
    __Vfunc_rnd_pack__0__m24 = (sh4_fpu_misc__DOT__sh 
                                >> 8U);
    __Vfunc_rnd_pack__0__ex = (0x3ffU & ((IData)(0x9eU) 
                                         - (IData)(sh4_fpu_misc__DOT__lz)));
    __Vfunc_rnd_pack__0__s = sh4_fpu_misc__DOT__fs;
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
    if ((0U == vlSelf->in_a)) {
        vlSelf->sh4_fpu_misc__DOT__rp_f = 0ULL;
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
    // Body
    vlSelf->out_v = ((IData)(vlSelf->in_v) & (~ (IData)(vlSelf->rst)));
    vlSelf->out_res = 0U;
    vlSelf->out_flags = 0U;
    if ((0U == (IData)(vlSelf->in_op))) {
        vlSelf->out_res = (IData)(vlSelf->sh4_fpu_misc__DOT__rp_f);
        vlSelf->out_flags = (0x3fU & (IData)((vlSelf->sh4_fpu_misc__DOT__rp_f 
                                              >> 0x20U)));
    } else if ((1U == (IData)(vlSelf->in_op))) {
        vlSelf->out_res = vlSelf->sh4_fpu_misc__DOT__t_res;
        vlSelf->out_flags = vlSelf->sh4_fpu_misc__DOT__t_fl;
    } else {
        vlSelf->out_flags = ((0x2fU & (IData)(vlSelf->out_flags)) 
                             | ((IData)(vlSelf->sh4_fpu_misc__DOT__inval) 
                                << 4U));
    }
    vlSelf->out_t = 0U;
    if ((0U != (IData)(vlSelf->in_op))) {
        if ((1U != (IData)(vlSelf->in_op))) {
            vlSelf->out_t = ((2U == (IData)(vlSelf->in_op))
                              ? ((~ ((IData)(vlSelf->sh4_fpu_misc__DOT__a_nan) 
                                     | (IData)(vlSelf->sh4_fpu_misc__DOT__b_nan))) 
                                 & (IData)(vlSelf->sh4_fpu_misc__DOT__eq))
                              : ((~ ((IData)(vlSelf->sh4_fpu_misc__DOT__a_nan) 
                                     | (IData)(vlSelf->sh4_fpu_misc__DOT__b_nan))) 
                                 & (IData)(vlSelf->sh4_fpu_misc__DOT__gt)));
        }
    }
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
