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
    vlSelf->sh4_fpu_dot__DOT__x[0U] = vlSelf->in_x[0U];
    __Vfunc_kind__0__dn = vlSelf->in_dn;
    __Vfunc_kind__0__x = vlSelf->sh4_fpu_dot__DOT__x
        [0U];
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
    vlSelf->sh4_fpu_dot__DOT__kx[0U] = __Vfunc_kind__0__Vfuncout;
    vlSelf->sh4_fpu_dot__DOT__x[1U] = vlSelf->in_x[1U];
    __Vfunc_kind__0__dn = vlSelf->in_dn;
    __Vfunc_kind__0__x = vlSelf->sh4_fpu_dot__DOT__x
        [1U];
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
    vlSelf->sh4_fpu_dot__DOT__kx[1U] = __Vfunc_kind__0__Vfuncout;
    vlSelf->sh4_fpu_dot__DOT__x[2U] = vlSelf->in_x[2U];
    __Vfunc_kind__0__dn = vlSelf->in_dn;
    __Vfunc_kind__0__x = vlSelf->sh4_fpu_dot__DOT__x
        [2U];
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
    vlSelf->sh4_fpu_dot__DOT__kx[2U] = __Vfunc_kind__0__Vfuncout;
    vlSelf->sh4_fpu_dot__DOT__x[3U] = vlSelf->in_x[3U];
    __Vfunc_kind__0__dn = vlSelf->in_dn;
    __Vfunc_kind__0__x = vlSelf->sh4_fpu_dot__DOT__x
        [3U];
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
    vlSelf->sh4_fpu_dot__DOT__kx[3U] = __Vfunc_kind__0__Vfuncout;
    vlSelf->sh4_fpu_dot__DOT__y[0U] = vlSelf->in_y[0U];
    __Vfunc_kind__1__dn = vlSelf->in_dn;
    __Vfunc_kind__1__x = vlSelf->sh4_fpu_dot__DOT__y
        [0U];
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
    vlSelf->sh4_fpu_dot__DOT__ky[0U] = __Vfunc_kind__1__Vfuncout;
    vlSelf->sh4_fpu_dot__DOT__y[1U] = vlSelf->in_y[1U];
    __Vfunc_kind__1__dn = vlSelf->in_dn;
    __Vfunc_kind__1__x = vlSelf->sh4_fpu_dot__DOT__y
        [1U];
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
    vlSelf->sh4_fpu_dot__DOT__ky[1U] = __Vfunc_kind__1__Vfuncout;
    vlSelf->sh4_fpu_dot__DOT__y[2U] = vlSelf->in_y[2U];
    __Vfunc_kind__1__dn = vlSelf->in_dn;
    __Vfunc_kind__1__x = vlSelf->sh4_fpu_dot__DOT__y
        [2U];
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
    vlSelf->sh4_fpu_dot__DOT__ky[2U] = __Vfunc_kind__1__Vfuncout;
    vlSelf->sh4_fpu_dot__DOT__y[3U] = vlSelf->in_y[3U];
    __Vfunc_kind__1__dn = vlSelf->in_dn;
    __Vfunc_kind__1__x = vlSelf->sh4_fpu_dot__DOT__y
        [3U];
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
    vlSelf->sh4_fpu_dot__DOT__ky[3U] = __Vfunc_kind__1__Vfuncout;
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
    CData/*0:0*/ sh4_fpu_dot__DOT__any_snan;
    sh4_fpu_dot__DOT__any_snan = 0;
    CData/*0:0*/ sh4_fpu_dot__DOT__any_qnan;
    sh4_fpu_dot__DOT__any_qnan = 0;
    CData/*0:0*/ sh4_fpu_dot__DOT__any_den;
    sh4_fpu_dot__DOT__any_den = 0;
    CData/*0:0*/ sh4_fpu_dot__DOT__any_pinf;
    sh4_fpu_dot__DOT__any_pinf = 0;
    CData/*0:0*/ sh4_fpu_dot__DOT__any_ninf;
    sh4_fpu_dot__DOT__any_ninf = 0;
    CData/*0:0*/ sh4_fpu_dot__DOT__inf0;
    sh4_fpu_dot__DOT__inf0 = 0;
    CData/*0:0*/ sh4_fpu_dot__DOT__allz;
    sh4_fpu_dot__DOT__allz = 0;
    CData/*0:0*/ sh4_fpu_dot__DOT__zs;
    sh4_fpu_dot__DOT__zs = 0;
    SData/*9:0*/ sh4_fpu_dot__DOT__c0;
    sh4_fpu_dot__DOT__c0 = 0;
    SData/*9:0*/ sh4_fpu_dot__DOT__c1;
    sh4_fpu_dot__DOT__c1 = 0;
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
    CData/*2:0*/ __Vdlyvval__sh4_fpu_dot__DOT__ky1__v0;
    __Vdlyvval__sh4_fpu_dot__DOT__ky1__v0 = 0;
    CData/*2:0*/ __Vdlyvval__sh4_fpu_dot__DOT__ky1__v1;
    __Vdlyvval__sh4_fpu_dot__DOT__ky1__v1 = 0;
    CData/*2:0*/ __Vdlyvval__sh4_fpu_dot__DOT__ky1__v2;
    __Vdlyvval__sh4_fpu_dot__DOT__ky1__v2 = 0;
    CData/*2:0*/ __Vdlyvval__sh4_fpu_dot__DOT__ky1__v3;
    __Vdlyvval__sh4_fpu_dot__DOT__ky1__v3 = 0;
    CData/*2:0*/ __Vdlyvval__sh4_fpu_dot__DOT__kx1__v0;
    __Vdlyvval__sh4_fpu_dot__DOT__kx1__v0 = 0;
    CData/*2:0*/ __Vdlyvval__sh4_fpu_dot__DOT__kx1__v1;
    __Vdlyvval__sh4_fpu_dot__DOT__kx1__v1 = 0;
    CData/*2:0*/ __Vdlyvval__sh4_fpu_dot__DOT__kx1__v2;
    __Vdlyvval__sh4_fpu_dot__DOT__kx1__v2 = 0;
    CData/*2:0*/ __Vdlyvval__sh4_fpu_dot__DOT__kx1__v3;
    __Vdlyvval__sh4_fpu_dot__DOT__kx1__v3 = 0;
    IData/*23:0*/ __Vdlyvval__sh4_fpu_dot__DOT__mx1__v0;
    __Vdlyvval__sh4_fpu_dot__DOT__mx1__v0 = 0;
    IData/*23:0*/ __Vdlyvval__sh4_fpu_dot__DOT__mx1__v1;
    __Vdlyvval__sh4_fpu_dot__DOT__mx1__v1 = 0;
    IData/*23:0*/ __Vdlyvval__sh4_fpu_dot__DOT__mx1__v2;
    __Vdlyvval__sh4_fpu_dot__DOT__mx1__v2 = 0;
    IData/*23:0*/ __Vdlyvval__sh4_fpu_dot__DOT__mx1__v3;
    __Vdlyvval__sh4_fpu_dot__DOT__mx1__v3 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__sg1__v0;
    __Vdlyvval__sh4_fpu_dot__DOT__sg1__v0 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__sg1__v1;
    __Vdlyvval__sh4_fpu_dot__DOT__sg1__v1 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__sg1__v2;
    __Vdlyvval__sh4_fpu_dot__DOT__sg1__v2 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__sg1__v3;
    __Vdlyvval__sh4_fpu_dot__DOT__sg1__v3 = 0;
    IData/*23:0*/ __Vdlyvval__sh4_fpu_dot__DOT__my1__v0;
    __Vdlyvval__sh4_fpu_dot__DOT__my1__v0 = 0;
    IData/*23:0*/ __Vdlyvval__sh4_fpu_dot__DOT__my1__v1;
    __Vdlyvval__sh4_fpu_dot__DOT__my1__v1 = 0;
    IData/*23:0*/ __Vdlyvval__sh4_fpu_dot__DOT__my1__v2;
    __Vdlyvval__sh4_fpu_dot__DOT__my1__v2 = 0;
    IData/*23:0*/ __Vdlyvval__sh4_fpu_dot__DOT__my1__v3;
    __Vdlyvval__sh4_fpu_dot__DOT__my1__v3 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_fpu_dot__DOT__ep1__v0;
    __Vdlyvval__sh4_fpu_dot__DOT__ep1__v0 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_fpu_dot__DOT__ep1__v1;
    __Vdlyvval__sh4_fpu_dot__DOT__ep1__v1 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_fpu_dot__DOT__ep1__v2;
    __Vdlyvval__sh4_fpu_dot__DOT__ep1__v2 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_fpu_dot__DOT__ep1__v3;
    __Vdlyvval__sh4_fpu_dot__DOT__ep1__v3 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_fpu_dot__DOT__ep2__v0;
    __Vdlyvval__sh4_fpu_dot__DOT__ep2__v0 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_fpu_dot__DOT__ep2__v1;
    __Vdlyvval__sh4_fpu_dot__DOT__ep2__v1 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_fpu_dot__DOT__ep2__v2;
    __Vdlyvval__sh4_fpu_dot__DOT__ep2__v2 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_fpu_dot__DOT__ep2__v3;
    __Vdlyvval__sh4_fpu_dot__DOT__ep2__v3 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__ps2__v0;
    __Vdlyvval__sh4_fpu_dot__DOT__ps2__v0 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__ps2__v1;
    __Vdlyvval__sh4_fpu_dot__DOT__ps2__v1 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__ps2__v2;
    __Vdlyvval__sh4_fpu_dot__DOT__ps2__v2 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__ps2__v3;
    __Vdlyvval__sh4_fpu_dot__DOT__ps2__v3 = 0;
    QData/*47:0*/ __Vdlyvval__sh4_fpu_dot__DOT__pm2__v0;
    __Vdlyvval__sh4_fpu_dot__DOT__pm2__v0 = 0;
    QData/*47:0*/ __Vdlyvval__sh4_fpu_dot__DOT__pm2__v1;
    __Vdlyvval__sh4_fpu_dot__DOT__pm2__v1 = 0;
    QData/*47:0*/ __Vdlyvval__sh4_fpu_dot__DOT__pm2__v2;
    __Vdlyvval__sh4_fpu_dot__DOT__pm2__v2 = 0;
    QData/*47:0*/ __Vdlyvval__sh4_fpu_dot__DOT__pm2__v3;
    __Vdlyvval__sh4_fpu_dot__DOT__pm2__v3 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__pz2__v0;
    __Vdlyvval__sh4_fpu_dot__DOT__pz2__v0 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__pz2__v1;
    __Vdlyvval__sh4_fpu_dot__DOT__pz2__v1 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__pz2__v2;
    __Vdlyvval__sh4_fpu_dot__DOT__pz2__v2 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__pz2__v3;
    __Vdlyvval__sh4_fpu_dot__DOT__pz2__v3 = 0;
    QData/*47:0*/ __Vdlyvval__sh4_fpu_dot__DOT__pn3__v0;
    __Vdlyvval__sh4_fpu_dot__DOT__pn3__v0 = 0;
    QData/*47:0*/ __Vdlyvval__sh4_fpu_dot__DOT__pn3__v1;
    __Vdlyvval__sh4_fpu_dot__DOT__pn3__v1 = 0;
    QData/*47:0*/ __Vdlyvval__sh4_fpu_dot__DOT__pn3__v2;
    __Vdlyvval__sh4_fpu_dot__DOT__pn3__v2 = 0;
    QData/*47:0*/ __Vdlyvval__sh4_fpu_dot__DOT__pn3__v3;
    __Vdlyvval__sh4_fpu_dot__DOT__pn3__v3 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_fpu_dot__DOT__en3__v0;
    __Vdlyvval__sh4_fpu_dot__DOT__en3__v0 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_fpu_dot__DOT__en3__v1;
    __Vdlyvval__sh4_fpu_dot__DOT__en3__v1 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_fpu_dot__DOT__en3__v2;
    __Vdlyvval__sh4_fpu_dot__DOT__en3__v2 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_fpu_dot__DOT__en3__v3;
    __Vdlyvval__sh4_fpu_dot__DOT__en3__v3 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__ps3__v0;
    __Vdlyvval__sh4_fpu_dot__DOT__ps3__v0 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__ps3__v1;
    __Vdlyvval__sh4_fpu_dot__DOT__ps3__v1 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__ps3__v2;
    __Vdlyvval__sh4_fpu_dot__DOT__ps3__v2 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__ps3__v3;
    __Vdlyvval__sh4_fpu_dot__DOT__ps3__v3 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__pz3__v0;
    __Vdlyvval__sh4_fpu_dot__DOT__pz3__v0 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__pz3__v1;
    __Vdlyvval__sh4_fpu_dot__DOT__pz3__v1 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__pz3__v2;
    __Vdlyvval__sh4_fpu_dot__DOT__pz3__v2 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__pz3__v3;
    __Vdlyvval__sh4_fpu_dot__DOT__pz3__v3 = 0;
    QData/*47:0*/ __Vdlyvval__sh4_fpu_dot__DOT__pn4__v0;
    __Vdlyvval__sh4_fpu_dot__DOT__pn4__v0 = 0;
    QData/*47:0*/ __Vdlyvval__sh4_fpu_dot__DOT__pn4__v1;
    __Vdlyvval__sh4_fpu_dot__DOT__pn4__v1 = 0;
    QData/*47:0*/ __Vdlyvval__sh4_fpu_dot__DOT__pn4__v2;
    __Vdlyvval__sh4_fpu_dot__DOT__pn4__v2 = 0;
    QData/*47:0*/ __Vdlyvval__sh4_fpu_dot__DOT__pn4__v3;
    __Vdlyvval__sh4_fpu_dot__DOT__pn4__v3 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_fpu_dot__DOT__en4__v0;
    __Vdlyvval__sh4_fpu_dot__DOT__en4__v0 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_fpu_dot__DOT__en4__v1;
    __Vdlyvval__sh4_fpu_dot__DOT__en4__v1 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_fpu_dot__DOT__en4__v2;
    __Vdlyvval__sh4_fpu_dot__DOT__en4__v2 = 0;
    SData/*9:0*/ __Vdlyvval__sh4_fpu_dot__DOT__en4__v3;
    __Vdlyvval__sh4_fpu_dot__DOT__en4__v3 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__ps4__v0;
    __Vdlyvval__sh4_fpu_dot__DOT__ps4__v0 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__ps4__v1;
    __Vdlyvval__sh4_fpu_dot__DOT__ps4__v1 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__ps4__v2;
    __Vdlyvval__sh4_fpu_dot__DOT__ps4__v2 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__ps4__v3;
    __Vdlyvval__sh4_fpu_dot__DOT__ps4__v3 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__pz4__v0;
    __Vdlyvval__sh4_fpu_dot__DOT__pz4__v0 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__pz4__v1;
    __Vdlyvval__sh4_fpu_dot__DOT__pz4__v1 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__pz4__v2;
    __Vdlyvval__sh4_fpu_dot__DOT__pz4__v2 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__pz4__v3;
    __Vdlyvval__sh4_fpu_dot__DOT__pz4__v3 = 0;
    QData/*51:0*/ __Vdlyvval__sh4_fpu_dot__DOT__al5__v0;
    __Vdlyvval__sh4_fpu_dot__DOT__al5__v0 = 0;
    QData/*51:0*/ __Vdlyvval__sh4_fpu_dot__DOT__al5__v1;
    __Vdlyvval__sh4_fpu_dot__DOT__al5__v1 = 0;
    QData/*51:0*/ __Vdlyvval__sh4_fpu_dot__DOT__al5__v2;
    __Vdlyvval__sh4_fpu_dot__DOT__al5__v2 = 0;
    QData/*51:0*/ __Vdlyvval__sh4_fpu_dot__DOT__al5__v3;
    __Vdlyvval__sh4_fpu_dot__DOT__al5__v3 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__ps5__v0;
    __Vdlyvval__sh4_fpu_dot__DOT__ps5__v0 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__ps5__v1;
    __Vdlyvval__sh4_fpu_dot__DOT__ps5__v1 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__ps5__v2;
    __Vdlyvval__sh4_fpu_dot__DOT__ps5__v2 = 0;
    CData/*0:0*/ __Vdlyvval__sh4_fpu_dot__DOT__ps5__v3;
    __Vdlyvval__sh4_fpu_dot__DOT__ps5__v3 = 0;
    // Body
    __Vdlyvval__sh4_fpu_dot__DOT__ps4__v0 = vlSelf->sh4_fpu_dot__DOT__ps3
        [0U];
    __Vdlyvval__sh4_fpu_dot__DOT__ps4__v1 = vlSelf->sh4_fpu_dot__DOT__ps3
        [1U];
    __Vdlyvval__sh4_fpu_dot__DOT__ps4__v2 = vlSelf->sh4_fpu_dot__DOT__ps3
        [2U];
    __Vdlyvval__sh4_fpu_dot__DOT__ps4__v3 = vlSelf->sh4_fpu_dot__DOT__ps3
        [3U];
    __Vdlyvval__sh4_fpu_dot__DOT__ps3__v0 = vlSelf->sh4_fpu_dot__DOT__ps2
        [0U];
    __Vdlyvval__sh4_fpu_dot__DOT__ps3__v1 = vlSelf->sh4_fpu_dot__DOT__ps2
        [1U];
    __Vdlyvval__sh4_fpu_dot__DOT__ps3__v2 = vlSelf->sh4_fpu_dot__DOT__ps2
        [2U];
    __Vdlyvval__sh4_fpu_dot__DOT__ps3__v3 = vlSelf->sh4_fpu_dot__DOT__ps2
        [3U];
    __Vdlyvval__sh4_fpu_dot__DOT__ep2__v0 = vlSelf->sh4_fpu_dot__DOT__ep1
        [0U];
    __Vdlyvval__sh4_fpu_dot__DOT__ep2__v1 = vlSelf->sh4_fpu_dot__DOT__ep1
        [1U];
    __Vdlyvval__sh4_fpu_dot__DOT__ep2__v2 = vlSelf->sh4_fpu_dot__DOT__ep1
        [2U];
    __Vdlyvval__sh4_fpu_dot__DOT__ep2__v3 = vlSelf->sh4_fpu_dot__DOT__ep1
        [3U];
    __Vdlyvval__sh4_fpu_dot__DOT__pn3__v0 = ((1U & (IData)(
                                                           (vlSelf->sh4_fpu_dot__DOT__pm2
                                                            [0U] 
                                                            >> 0x2fU)))
                                              ? vlSelf->sh4_fpu_dot__DOT__pm2
                                             [0U] : 
                                             (0xfffffffffffeULL 
                                              & (vlSelf->sh4_fpu_dot__DOT__pm2
                                                 [0U] 
                                                 << 1U)));
    __Vdlyvval__sh4_fpu_dot__DOT__pn3__v1 = ((1U & (IData)(
                                                           (vlSelf->sh4_fpu_dot__DOT__pm2
                                                            [1U] 
                                                            >> 0x2fU)))
                                              ? vlSelf->sh4_fpu_dot__DOT__pm2
                                             [1U] : 
                                             (0xfffffffffffeULL 
                                              & (vlSelf->sh4_fpu_dot__DOT__pm2
                                                 [1U] 
                                                 << 1U)));
    __Vdlyvval__sh4_fpu_dot__DOT__pn3__v2 = ((1U & (IData)(
                                                           (vlSelf->sh4_fpu_dot__DOT__pm2
                                                            [2U] 
                                                            >> 0x2fU)))
                                              ? vlSelf->sh4_fpu_dot__DOT__pm2
                                             [2U] : 
                                             (0xfffffffffffeULL 
                                              & (vlSelf->sh4_fpu_dot__DOT__pm2
                                                 [2U] 
                                                 << 1U)));
    __Vdlyvval__sh4_fpu_dot__DOT__pn3__v3 = ((1U & (IData)(
                                                           (vlSelf->sh4_fpu_dot__DOT__pm2
                                                            [3U] 
                                                            >> 0x2fU)))
                                              ? vlSelf->sh4_fpu_dot__DOT__pm2
                                             [3U] : 
                                             (0xfffffffffffeULL 
                                              & (vlSelf->sh4_fpu_dot__DOT__pm2
                                                 [3U] 
                                                 << 1U)));
    __Vdlyvval__sh4_fpu_dot__DOT__pm2__v0 = (0xffffffffffffULL 
                                             & ((QData)((IData)(
                                                                vlSelf->sh4_fpu_dot__DOT__mx1
                                                                [0U])) 
                                                * (QData)((IData)(
                                                                  vlSelf->sh4_fpu_dot__DOT__my1
                                                                  [0U]))));
    __Vdlyvval__sh4_fpu_dot__DOT__pm2__v1 = (0xffffffffffffULL 
                                             & ((QData)((IData)(
                                                                vlSelf->sh4_fpu_dot__DOT__mx1
                                                                [1U])) 
                                                * (QData)((IData)(
                                                                  vlSelf->sh4_fpu_dot__DOT__my1
                                                                  [1U]))));
    __Vdlyvval__sh4_fpu_dot__DOT__pm2__v2 = (0xffffffffffffULL 
                                             & ((QData)((IData)(
                                                                vlSelf->sh4_fpu_dot__DOT__mx1
                                                                [2U])) 
                                                * (QData)((IData)(
                                                                  vlSelf->sh4_fpu_dot__DOT__my1
                                                                  [2U]))));
    __Vdlyvval__sh4_fpu_dot__DOT__pm2__v3 = (0xffffffffffffULL 
                                             & ((QData)((IData)(
                                                                vlSelf->sh4_fpu_dot__DOT__mx1
                                                                [3U])) 
                                                * (QData)((IData)(
                                                                  vlSelf->sh4_fpu_dot__DOT__my1
                                                                  [3U]))));
    __Vdlyvval__sh4_fpu_dot__DOT__my1__v0 = (0x800000U 
                                             | (0x7fffffU 
                                                & vlSelf->sh4_fpu_dot__DOT__y
                                                [0U]));
    __Vdlyvval__sh4_fpu_dot__DOT__my1__v1 = (0x800000U 
                                             | (0x7fffffU 
                                                & vlSelf->sh4_fpu_dot__DOT__y
                                                [1U]));
    __Vdlyvval__sh4_fpu_dot__DOT__my1__v2 = (0x800000U 
                                             | (0x7fffffU 
                                                & vlSelf->sh4_fpu_dot__DOT__y
                                                [2U]));
    __Vdlyvval__sh4_fpu_dot__DOT__my1__v3 = (0x800000U 
                                             | (0x7fffffU 
                                                & vlSelf->sh4_fpu_dot__DOT__y
                                                [3U]));
    __Vdlyvval__sh4_fpu_dot__DOT__mx1__v0 = (0x800000U 
                                             | (0x7fffffU 
                                                & vlSelf->sh4_fpu_dot__DOT__x
                                                [0U]));
    __Vdlyvval__sh4_fpu_dot__DOT__mx1__v1 = (0x800000U 
                                             | (0x7fffffU 
                                                & vlSelf->sh4_fpu_dot__DOT__x
                                                [1U]));
    __Vdlyvval__sh4_fpu_dot__DOT__mx1__v2 = (0x800000U 
                                             | (0x7fffffU 
                                                & vlSelf->sh4_fpu_dot__DOT__x
                                                [2U]));
    __Vdlyvval__sh4_fpu_dot__DOT__mx1__v3 = (0x800000U 
                                             | (0x7fffffU 
                                                & vlSelf->sh4_fpu_dot__DOT__x
                                                [3U]));
    __Vdlyvval__sh4_fpu_dot__DOT__ps5__v0 = vlSelf->sh4_fpu_dot__DOT__ps4
        [0U];
    __Vdlyvval__sh4_fpu_dot__DOT__ps5__v1 = vlSelf->sh4_fpu_dot__DOT__ps4
        [1U];
    __Vdlyvval__sh4_fpu_dot__DOT__ps5__v2 = vlSelf->sh4_fpu_dot__DOT__ps4
        [2U];
    __Vdlyvval__sh4_fpu_dot__DOT__ps5__v3 = vlSelf->sh4_fpu_dot__DOT__ps4
        [3U];
    __Vdlyvval__sh4_fpu_dot__DOT__ps2__v0 = vlSelf->sh4_fpu_dot__DOT__ps1
        [0U];
    __Vdlyvval__sh4_fpu_dot__DOT__ps2__v1 = vlSelf->sh4_fpu_dot__DOT__ps1
        [1U];
    __Vdlyvval__sh4_fpu_dot__DOT__ps2__v2 = vlSelf->sh4_fpu_dot__DOT__ps1
        [2U];
    __Vdlyvval__sh4_fpu_dot__DOT__ps2__v3 = vlSelf->sh4_fpu_dot__DOT__ps1
        [3U];
    __Vdlyvval__sh4_fpu_dot__DOT__al5__v0 = vlSelf->sh4_fpu_dot__DOT__al_c
        [0U];
    __Vdlyvval__sh4_fpu_dot__DOT__al5__v1 = vlSelf->sh4_fpu_dot__DOT__al_c
        [1U];
    __Vdlyvval__sh4_fpu_dot__DOT__al5__v2 = vlSelf->sh4_fpu_dot__DOT__al_c
        [2U];
    __Vdlyvval__sh4_fpu_dot__DOT__al5__v3 = vlSelf->sh4_fpu_dot__DOT__al_c
        [3U];
    __Vdlyvval__sh4_fpu_dot__DOT__pz2__v0 = vlSelf->sh4_fpu_dot__DOT__pz1
        [0U];
    __Vdlyvval__sh4_fpu_dot__DOT__pz2__v1 = vlSelf->sh4_fpu_dot__DOT__pz1
        [1U];
    __Vdlyvval__sh4_fpu_dot__DOT__pz2__v2 = vlSelf->sh4_fpu_dot__DOT__pz1
        [2U];
    __Vdlyvval__sh4_fpu_dot__DOT__pz2__v3 = vlSelf->sh4_fpu_dot__DOT__pz1
        [3U];
    __Vdlyvval__sh4_fpu_dot__DOT__ep1__v0 = (0x3ffU 
                                             & (((0xffU 
                                                  & (vlSelf->sh4_fpu_dot__DOT__x
                                                     [0U] 
                                                     >> 0x17U)) 
                                                 + 
                                                 (0xffU 
                                                  & (vlSelf->sh4_fpu_dot__DOT__y
                                                     [0U] 
                                                     >> 0x17U))) 
                                                - (IData)(0x7fU)));
    __Vdlyvval__sh4_fpu_dot__DOT__ep1__v1 = (0x3ffU 
                                             & (((0xffU 
                                                  & (vlSelf->sh4_fpu_dot__DOT__x
                                                     [1U] 
                                                     >> 0x17U)) 
                                                 + 
                                                 (0xffU 
                                                  & (vlSelf->sh4_fpu_dot__DOT__y
                                                     [1U] 
                                                     >> 0x17U))) 
                                                - (IData)(0x7fU)));
    __Vdlyvval__sh4_fpu_dot__DOT__ep1__v2 = (0x3ffU 
                                             & (((0xffU 
                                                  & (vlSelf->sh4_fpu_dot__DOT__x
                                                     [2U] 
                                                     >> 0x17U)) 
                                                 + 
                                                 (0xffU 
                                                  & (vlSelf->sh4_fpu_dot__DOT__y
                                                     [2U] 
                                                     >> 0x17U))) 
                                                - (IData)(0x7fU)));
    __Vdlyvval__sh4_fpu_dot__DOT__ep1__v3 = (0x3ffU 
                                             & (((0xffU 
                                                  & (vlSelf->sh4_fpu_dot__DOT__x
                                                     [3U] 
                                                     >> 0x17U)) 
                                                 + 
                                                 (0xffU 
                                                  & (vlSelf->sh4_fpu_dot__DOT__y
                                                     [3U] 
                                                     >> 0x17U))) 
                                                - (IData)(0x7fU)));
    __Vdlyvval__sh4_fpu_dot__DOT__pn4__v0 = vlSelf->sh4_fpu_dot__DOT__pn3
        [0U];
    __Vdlyvval__sh4_fpu_dot__DOT__pn4__v1 = vlSelf->sh4_fpu_dot__DOT__pn3
        [1U];
    __Vdlyvval__sh4_fpu_dot__DOT__pn4__v2 = vlSelf->sh4_fpu_dot__DOT__pn3
        [2U];
    __Vdlyvval__sh4_fpu_dot__DOT__pn4__v3 = vlSelf->sh4_fpu_dot__DOT__pn3
        [3U];
    __Vdlyvval__sh4_fpu_dot__DOT__pz3__v0 = vlSelf->sh4_fpu_dot__DOT__pz2
        [0U];
    __Vdlyvval__sh4_fpu_dot__DOT__pz3__v1 = vlSelf->sh4_fpu_dot__DOT__pz2
        [1U];
    __Vdlyvval__sh4_fpu_dot__DOT__pz3__v2 = vlSelf->sh4_fpu_dot__DOT__pz2
        [2U];
    __Vdlyvval__sh4_fpu_dot__DOT__pz3__v3 = vlSelf->sh4_fpu_dot__DOT__pz2
        [3U];
    __Vdlyvval__sh4_fpu_dot__DOT__pz4__v0 = vlSelf->sh4_fpu_dot__DOT__pz3
        [0U];
    __Vdlyvval__sh4_fpu_dot__DOT__pz4__v1 = vlSelf->sh4_fpu_dot__DOT__pz3
        [1U];
    __Vdlyvval__sh4_fpu_dot__DOT__pz4__v2 = vlSelf->sh4_fpu_dot__DOT__pz3
        [2U];
    __Vdlyvval__sh4_fpu_dot__DOT__pz4__v3 = vlSelf->sh4_fpu_dot__DOT__pz3
        [3U];
    __Vdlyvval__sh4_fpu_dot__DOT__en4__v0 = vlSelf->sh4_fpu_dot__DOT__en3
        [0U];
    __Vdlyvval__sh4_fpu_dot__DOT__en4__v1 = vlSelf->sh4_fpu_dot__DOT__en3
        [1U];
    __Vdlyvval__sh4_fpu_dot__DOT__en4__v2 = vlSelf->sh4_fpu_dot__DOT__en3
        [2U];
    __Vdlyvval__sh4_fpu_dot__DOT__en4__v3 = vlSelf->sh4_fpu_dot__DOT__en3
        [3U];
    __Vdlyvval__sh4_fpu_dot__DOT__en3__v0 = (0x3ffU 
                                             & (vlSelf->sh4_fpu_dot__DOT__ep2
                                                [0U] 
                                                + (1U 
                                                   & (IData)(
                                                             (vlSelf->sh4_fpu_dot__DOT__pm2
                                                              [0U] 
                                                              >> 0x2fU)))));
    __Vdlyvval__sh4_fpu_dot__DOT__en3__v1 = (0x3ffU 
                                             & (vlSelf->sh4_fpu_dot__DOT__ep2
                                                [1U] 
                                                + (1U 
                                                   & (IData)(
                                                             (vlSelf->sh4_fpu_dot__DOT__pm2
                                                              [1U] 
                                                              >> 0x2fU)))));
    __Vdlyvval__sh4_fpu_dot__DOT__en3__v2 = (0x3ffU 
                                             & (vlSelf->sh4_fpu_dot__DOT__ep2
                                                [2U] 
                                                + (1U 
                                                   & (IData)(
                                                             (vlSelf->sh4_fpu_dot__DOT__pm2
                                                              [2U] 
                                                              >> 0x2fU)))));
    __Vdlyvval__sh4_fpu_dot__DOT__en3__v3 = (0x3ffU 
                                             & (vlSelf->sh4_fpu_dot__DOT__ep2
                                                [3U] 
                                                + (1U 
                                                   & (IData)(
                                                             (vlSelf->sh4_fpu_dot__DOT__pm2
                                                              [3U] 
                                                              >> 0x2fU)))));
    __Vdlyvval__sh4_fpu_dot__DOT__sg1__v0 = ((vlSelf->sh4_fpu_dot__DOT__x
                                              [0U] 
                                              ^ vlSelf->sh4_fpu_dot__DOT__y
                                              [0U]) 
                                             >> 0x1fU);
    __Vdlyvval__sh4_fpu_dot__DOT__sg1__v1 = ((vlSelf->sh4_fpu_dot__DOT__x
                                              [1U] 
                                              ^ vlSelf->sh4_fpu_dot__DOT__y
                                              [1U]) 
                                             >> 0x1fU);
    __Vdlyvval__sh4_fpu_dot__DOT__sg1__v2 = ((vlSelf->sh4_fpu_dot__DOT__x
                                              [2U] 
                                              ^ vlSelf->sh4_fpu_dot__DOT__y
                                              [2U]) 
                                             >> 0x1fU);
    __Vdlyvval__sh4_fpu_dot__DOT__sg1__v3 = ((vlSelf->sh4_fpu_dot__DOT__x
                                              [3U] 
                                              ^ vlSelf->sh4_fpu_dot__DOT__y
                                              [3U]) 
                                             >> 0x1fU);
    __Vdlyvval__sh4_fpu_dot__DOT__kx1__v0 = vlSelf->sh4_fpu_dot__DOT__kx
        [0U];
    __Vdlyvval__sh4_fpu_dot__DOT__kx1__v1 = vlSelf->sh4_fpu_dot__DOT__kx
        [1U];
    __Vdlyvval__sh4_fpu_dot__DOT__kx1__v2 = vlSelf->sh4_fpu_dot__DOT__kx
        [2U];
    __Vdlyvval__sh4_fpu_dot__DOT__kx1__v3 = vlSelf->sh4_fpu_dot__DOT__kx
        [3U];
    __Vdlyvval__sh4_fpu_dot__DOT__ky1__v0 = vlSelf->sh4_fpu_dot__DOT__ky
        [0U];
    __Vdlyvval__sh4_fpu_dot__DOT__ky1__v1 = vlSelf->sh4_fpu_dot__DOT__ky
        [1U];
    __Vdlyvval__sh4_fpu_dot__DOT__ky1__v2 = vlSelf->sh4_fpu_dot__DOT__ky
        [2U];
    __Vdlyvval__sh4_fpu_dot__DOT__ky1__v3 = vlSelf->sh4_fpu_dot__DOT__ky
        [3U];
    vlSelf->sh4_fpu_dot__DOT__s10 = vlSelf->sh4_fpu_dot__DOT__s9;
    vlSelf->sh4_fpu_dot__DOT__mag10 = (0x3fffffffffffffULL 
                                       & (vlSelf->sh4_fpu_dot__DOT__mg9 
                                          << (IData)(vlSelf->sh4_fpu_dot__DOT__lz9)));
    vlSelf->sh4_fpu_dot__DOT__rm10 = vlSelf->sh4_fpu_dot__DOT__rm9;
    vlSelf->sh4_fpu_dot__DOT__ex10 = (0x3ffU & (((IData)(4U) 
                                                 + (IData)(vlSelf->sh4_fpu_dot__DOT__emax9)) 
                                                - (IData)(vlSelf->sh4_fpu_dot__DOT__lz9)));
    vlSelf->out_v = ((IData)(vlSelf->sh4_fpu_dot__DOT__v10) 
                     & (~ (IData)(vlSelf->rst)));
    if (vlSelf->sh4_fpu_dot__DOT__sp10) {
        vlSelf->out_flags = (0x3fU & (IData)(vlSelf->sh4_fpu_dot__DOT__spfl10));
        vlSelf->out_res = vlSelf->sh4_fpu_dot__DOT__spres10;
    } else if (vlSelf->sh4_fpu_dot__DOT__z10) {
        vlSelf->out_flags = (0x3fU & 1U);
        vlSelf->out_res = 0U;
    } else {
        vlSelf->out_flags = (0x3fU & (1U | (IData)(
                                                   (vlSelf->sh4_fpu_dot__DOT__rp 
                                                    >> 0x20U))));
        vlSelf->out_res = (IData)(vlSelf->sh4_fpu_dot__DOT__rp);
    }
    vlSelf->sh4_fpu_dot__DOT__ps3[0U] = __Vdlyvval__sh4_fpu_dot__DOT__ps3__v0;
    vlSelf->sh4_fpu_dot__DOT__ps3[1U] = __Vdlyvval__sh4_fpu_dot__DOT__ps3__v1;
    vlSelf->sh4_fpu_dot__DOT__ps3[2U] = __Vdlyvval__sh4_fpu_dot__DOT__ps3__v2;
    vlSelf->sh4_fpu_dot__DOT__ps3[3U] = __Vdlyvval__sh4_fpu_dot__DOT__ps3__v3;
    vlSelf->sh4_fpu_dot__DOT__my1[0U] = __Vdlyvval__sh4_fpu_dot__DOT__my1__v0;
    vlSelf->sh4_fpu_dot__DOT__my1[1U] = __Vdlyvval__sh4_fpu_dot__DOT__my1__v1;
    vlSelf->sh4_fpu_dot__DOT__my1[2U] = __Vdlyvval__sh4_fpu_dot__DOT__my1__v2;
    vlSelf->sh4_fpu_dot__DOT__my1[3U] = __Vdlyvval__sh4_fpu_dot__DOT__my1__v3;
    vlSelf->sh4_fpu_dot__DOT__mx1[0U] = __Vdlyvval__sh4_fpu_dot__DOT__mx1__v0;
    vlSelf->sh4_fpu_dot__DOT__mx1[1U] = __Vdlyvval__sh4_fpu_dot__DOT__mx1__v1;
    vlSelf->sh4_fpu_dot__DOT__mx1[2U] = __Vdlyvval__sh4_fpu_dot__DOT__mx1__v2;
    vlSelf->sh4_fpu_dot__DOT__mx1[3U] = __Vdlyvval__sh4_fpu_dot__DOT__mx1__v3;
    vlSelf->sh4_fpu_dot__DOT__ps4[0U] = __Vdlyvval__sh4_fpu_dot__DOT__ps4__v0;
    vlSelf->sh4_fpu_dot__DOT__ps4[1U] = __Vdlyvval__sh4_fpu_dot__DOT__ps4__v1;
    vlSelf->sh4_fpu_dot__DOT__ps4[2U] = __Vdlyvval__sh4_fpu_dot__DOT__ps4__v2;
    vlSelf->sh4_fpu_dot__DOT__ps4[3U] = __Vdlyvval__sh4_fpu_dot__DOT__ps4__v3;
    vlSelf->sh4_fpu_dot__DOT__ps5[0U] = __Vdlyvval__sh4_fpu_dot__DOT__ps5__v0;
    vlSelf->sh4_fpu_dot__DOT__ps5[1U] = __Vdlyvval__sh4_fpu_dot__DOT__ps5__v1;
    vlSelf->sh4_fpu_dot__DOT__ps5[2U] = __Vdlyvval__sh4_fpu_dot__DOT__ps5__v2;
    vlSelf->sh4_fpu_dot__DOT__ps5[3U] = __Vdlyvval__sh4_fpu_dot__DOT__ps5__v3;
    vlSelf->sh4_fpu_dot__DOT__ps2[0U] = __Vdlyvval__sh4_fpu_dot__DOT__ps2__v0;
    vlSelf->sh4_fpu_dot__DOT__ps2[1U] = __Vdlyvval__sh4_fpu_dot__DOT__ps2__v1;
    vlSelf->sh4_fpu_dot__DOT__ps2[2U] = __Vdlyvval__sh4_fpu_dot__DOT__ps2__v2;
    vlSelf->sh4_fpu_dot__DOT__ps2[3U] = __Vdlyvval__sh4_fpu_dot__DOT__ps2__v3;
    vlSelf->sh4_fpu_dot__DOT__al5[0U] = __Vdlyvval__sh4_fpu_dot__DOT__al5__v0;
    vlSelf->sh4_fpu_dot__DOT__al5[1U] = __Vdlyvval__sh4_fpu_dot__DOT__al5__v1;
    vlSelf->sh4_fpu_dot__DOT__al5[2U] = __Vdlyvval__sh4_fpu_dot__DOT__al5__v2;
    vlSelf->sh4_fpu_dot__DOT__al5[3U] = __Vdlyvval__sh4_fpu_dot__DOT__al5__v3;
    vlSelf->sh4_fpu_dot__DOT__ep1[0U] = __Vdlyvval__sh4_fpu_dot__DOT__ep1__v0;
    vlSelf->sh4_fpu_dot__DOT__ep1[1U] = __Vdlyvval__sh4_fpu_dot__DOT__ep1__v1;
    vlSelf->sh4_fpu_dot__DOT__ep1[2U] = __Vdlyvval__sh4_fpu_dot__DOT__ep1__v2;
    vlSelf->sh4_fpu_dot__DOT__ep1[3U] = __Vdlyvval__sh4_fpu_dot__DOT__ep1__v3;
    vlSelf->sh4_fpu_dot__DOT__pn3[0U] = __Vdlyvval__sh4_fpu_dot__DOT__pn3__v0;
    vlSelf->sh4_fpu_dot__DOT__pn3[1U] = __Vdlyvval__sh4_fpu_dot__DOT__pn3__v1;
    vlSelf->sh4_fpu_dot__DOT__pn3[2U] = __Vdlyvval__sh4_fpu_dot__DOT__pn3__v2;
    vlSelf->sh4_fpu_dot__DOT__pn3[3U] = __Vdlyvval__sh4_fpu_dot__DOT__pn3__v3;
    vlSelf->sh4_fpu_dot__DOT__pn4[0U] = __Vdlyvval__sh4_fpu_dot__DOT__pn4__v0;
    vlSelf->sh4_fpu_dot__DOT__pn4[1U] = __Vdlyvval__sh4_fpu_dot__DOT__pn4__v1;
    vlSelf->sh4_fpu_dot__DOT__pn4[2U] = __Vdlyvval__sh4_fpu_dot__DOT__pn4__v2;
    vlSelf->sh4_fpu_dot__DOT__pn4[3U] = __Vdlyvval__sh4_fpu_dot__DOT__pn4__v3;
    vlSelf->sh4_fpu_dot__DOT__pz2[0U] = __Vdlyvval__sh4_fpu_dot__DOT__pz2__v0;
    vlSelf->sh4_fpu_dot__DOT__pz2[1U] = __Vdlyvval__sh4_fpu_dot__DOT__pz2__v1;
    vlSelf->sh4_fpu_dot__DOT__pz2[2U] = __Vdlyvval__sh4_fpu_dot__DOT__pz2__v2;
    vlSelf->sh4_fpu_dot__DOT__pz2[3U] = __Vdlyvval__sh4_fpu_dot__DOT__pz2__v3;
    vlSelf->sh4_fpu_dot__DOT__pz3[0U] = __Vdlyvval__sh4_fpu_dot__DOT__pz3__v0;
    vlSelf->sh4_fpu_dot__DOT__pz3[1U] = __Vdlyvval__sh4_fpu_dot__DOT__pz3__v1;
    vlSelf->sh4_fpu_dot__DOT__pz3[2U] = __Vdlyvval__sh4_fpu_dot__DOT__pz3__v2;
    vlSelf->sh4_fpu_dot__DOT__pz3[3U] = __Vdlyvval__sh4_fpu_dot__DOT__pz3__v3;
    vlSelf->sh4_fpu_dot__DOT__pz4[0U] = __Vdlyvval__sh4_fpu_dot__DOT__pz4__v0;
    vlSelf->sh4_fpu_dot__DOT__pz4[1U] = __Vdlyvval__sh4_fpu_dot__DOT__pz4__v1;
    vlSelf->sh4_fpu_dot__DOT__pz4[2U] = __Vdlyvval__sh4_fpu_dot__DOT__pz4__v2;
    vlSelf->sh4_fpu_dot__DOT__pz4[3U] = __Vdlyvval__sh4_fpu_dot__DOT__pz4__v3;
    vlSelf->sh4_fpu_dot__DOT__en4[0U] = __Vdlyvval__sh4_fpu_dot__DOT__en4__v0;
    vlSelf->sh4_fpu_dot__DOT__en4[1U] = __Vdlyvval__sh4_fpu_dot__DOT__en4__v1;
    vlSelf->sh4_fpu_dot__DOT__en4[2U] = __Vdlyvval__sh4_fpu_dot__DOT__en4__v2;
    vlSelf->sh4_fpu_dot__DOT__en4[3U] = __Vdlyvval__sh4_fpu_dot__DOT__en4__v3;
    vlSelf->sh4_fpu_dot__DOT__ep2[0U] = __Vdlyvval__sh4_fpu_dot__DOT__ep2__v0;
    vlSelf->sh4_fpu_dot__DOT__ep2[1U] = __Vdlyvval__sh4_fpu_dot__DOT__ep2__v1;
    vlSelf->sh4_fpu_dot__DOT__ep2[2U] = __Vdlyvval__sh4_fpu_dot__DOT__ep2__v2;
    vlSelf->sh4_fpu_dot__DOT__ep2[3U] = __Vdlyvval__sh4_fpu_dot__DOT__ep2__v3;
    vlSelf->sh4_fpu_dot__DOT__pm2[0U] = __Vdlyvval__sh4_fpu_dot__DOT__pm2__v0;
    vlSelf->sh4_fpu_dot__DOT__pm2[1U] = __Vdlyvval__sh4_fpu_dot__DOT__pm2__v1;
    vlSelf->sh4_fpu_dot__DOT__pm2[2U] = __Vdlyvval__sh4_fpu_dot__DOT__pm2__v2;
    vlSelf->sh4_fpu_dot__DOT__pm2[3U] = __Vdlyvval__sh4_fpu_dot__DOT__pm2__v3;
    vlSelf->sh4_fpu_dot__DOT__en3[0U] = __Vdlyvval__sh4_fpu_dot__DOT__en3__v0;
    vlSelf->sh4_fpu_dot__DOT__en3[1U] = __Vdlyvval__sh4_fpu_dot__DOT__en3__v1;
    vlSelf->sh4_fpu_dot__DOT__en3[2U] = __Vdlyvval__sh4_fpu_dot__DOT__en3__v2;
    vlSelf->sh4_fpu_dot__DOT__en3[3U] = __Vdlyvval__sh4_fpu_dot__DOT__en3__v3;
    vlSelf->sh4_fpu_dot__DOT__sg1[0U] = __Vdlyvval__sh4_fpu_dot__DOT__sg1__v0;
    vlSelf->sh4_fpu_dot__DOT__sg1[1U] = __Vdlyvval__sh4_fpu_dot__DOT__sg1__v1;
    vlSelf->sh4_fpu_dot__DOT__sg1[2U] = __Vdlyvval__sh4_fpu_dot__DOT__sg1__v2;
    vlSelf->sh4_fpu_dot__DOT__sg1[3U] = __Vdlyvval__sh4_fpu_dot__DOT__sg1__v3;
    vlSelf->sh4_fpu_dot__DOT__kx1[0U] = __Vdlyvval__sh4_fpu_dot__DOT__kx1__v0;
    vlSelf->sh4_fpu_dot__DOT__kx1[1U] = __Vdlyvval__sh4_fpu_dot__DOT__kx1__v1;
    vlSelf->sh4_fpu_dot__DOT__kx1[2U] = __Vdlyvval__sh4_fpu_dot__DOT__kx1__v2;
    vlSelf->sh4_fpu_dot__DOT__kx1[3U] = __Vdlyvval__sh4_fpu_dot__DOT__kx1__v3;
    vlSelf->sh4_fpu_dot__DOT__ky1[0U] = __Vdlyvval__sh4_fpu_dot__DOT__ky1__v0;
    vlSelf->sh4_fpu_dot__DOT__ky1[1U] = __Vdlyvval__sh4_fpu_dot__DOT__ky1__v1;
    vlSelf->sh4_fpu_dot__DOT__ky1[2U] = __Vdlyvval__sh4_fpu_dot__DOT__ky1__v2;
    vlSelf->sh4_fpu_dot__DOT__ky1[3U] = __Vdlyvval__sh4_fpu_dot__DOT__ky1__v3;
    vlSelf->sh4_fpu_dot__DOT__ps1[0U] = vlSelf->sh4_fpu_dot__DOT__sg1
        [0U];
    vlSelf->sh4_fpu_dot__DOT__ps1[1U] = vlSelf->sh4_fpu_dot__DOT__sg1
        [1U];
    vlSelf->sh4_fpu_dot__DOT__ps1[2U] = vlSelf->sh4_fpu_dot__DOT__sg1
        [2U];
    vlSelf->sh4_fpu_dot__DOT__ps1[3U] = vlSelf->sh4_fpu_dot__DOT__sg1
        [3U];
    vlSelf->sh4_fpu_dot__DOT__pz1[0U] = ((0U == vlSelf->sh4_fpu_dot__DOT__kx1
                                          [0U]) | (0U 
                                                   == 
                                                   vlSelf->sh4_fpu_dot__DOT__ky1
                                                   [0U]));
    vlSelf->sh4_fpu_dot__DOT__pz1[1U] = ((0U == vlSelf->sh4_fpu_dot__DOT__kx1
                                          [1U]) | (0U 
                                                   == 
                                                   vlSelf->sh4_fpu_dot__DOT__ky1
                                                   [1U]));
    vlSelf->sh4_fpu_dot__DOT__pz1[2U] = ((0U == vlSelf->sh4_fpu_dot__DOT__kx1
                                          [2U]) | (0U 
                                                   == 
                                                   vlSelf->sh4_fpu_dot__DOT__ky1
                                                   [2U]));
    vlSelf->sh4_fpu_dot__DOT__pz1[3U] = ((0U == vlSelf->sh4_fpu_dot__DOT__kx1
                                          [3U]) | (0U 
                                                   == 
                                                   vlSelf->sh4_fpu_dot__DOT__ky1
                                                   [3U]));
    vlSelf->sh4_fpu_dot__DOT__s9 = vlSelf->sh4_fpu_dot__DOT__s8;
    vlSelf->sh4_fpu_dot__DOT__mg9 = vlSelf->sh4_fpu_dot__DOT__mg8;
    vlSelf->sh4_fpu_dot__DOT__rm9 = vlSelf->sh4_fpu_dot__DOT__rm8;
    vlSelf->sh4_fpu_dot__DOT__lz9 = vlSelf->sh4_fpu_dot__DOT__lzc;
    __Vfunc_rnd_pack__2__rm = vlSelf->sh4_fpu_dot__DOT__rm10;
    __Vfunc_rnd_pack__2__sticky = (0U != (0x1fffffffU 
                                          & (IData)(vlSelf->sh4_fpu_dot__DOT__mag10)));
    __Vfunc_rnd_pack__2__guard = (1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mag10 
                                                >> 0x1dU)));
    __Vfunc_rnd_pack__2__m24 = (0xffffffU & (IData)(
                                                    (vlSelf->sh4_fpu_dot__DOT__mag10 
                                                     >> 0x1eU)));
    __Vfunc_rnd_pack__2__ex = vlSelf->sh4_fpu_dot__DOT__ex10;
    __Vfunc_rnd_pack__2__s = vlSelf->sh4_fpu_dot__DOT__s10;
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
    vlSelf->sh4_fpu_dot__DOT__rp = __Vfunc_rnd_pack__2__Vfuncout;
    vlSelf->sh4_fpu_dot__DOT__emax9 = vlSelf->sh4_fpu_dot__DOT__emax8;
    vlSelf->sh4_fpu_dot__DOT__v10 = ((IData)(vlSelf->sh4_fpu_dot__DOT__v9) 
                                     & (~ (IData)(vlSelf->rst)));
    vlSelf->sh4_fpu_dot__DOT__spfl10 = vlSelf->sh4_fpu_dot__DOT__spfl9;
    vlSelf->sh4_fpu_dot__DOT__z10 = vlSelf->sh4_fpu_dot__DOT__z9;
    vlSelf->sh4_fpu_dot__DOT__spres10 = vlSelf->sh4_fpu_dot__DOT__spres9;
    vlSelf->sh4_fpu_dot__DOT__sp10 = vlSelf->sh4_fpu_dot__DOT__sp9;
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__sum7 
                       >> 0x35U)))) {
        vlSelf->sh4_fpu_dot__DOT__s8 = 1U;
        vlSelf->sh4_fpu_dot__DOT__mg8 = (0x3fffffffffffffULL 
                                         & (- vlSelf->sh4_fpu_dot__DOT__sum7));
    } else {
        vlSelf->sh4_fpu_dot__DOT__s8 = 0U;
        vlSelf->sh4_fpu_dot__DOT__mg8 = (0x3fffffffffffffULL 
                                         & vlSelf->sh4_fpu_dot__DOT__sum7);
    }
    vlSelf->sh4_fpu_dot__DOT__rm8 = vlSelf->sh4_fpu_dot__DOT__rm7;
    vlSelf->sh4_fpu_dot__DOT__emax8 = vlSelf->sh4_fpu_dot__DOT__emax7;
    vlSelf->sh4_fpu_dot__DOT__v9 = ((IData)(vlSelf->sh4_fpu_dot__DOT__v8) 
                                    & (~ (IData)(vlSelf->rst)));
    vlSelf->sh4_fpu_dot__DOT__spfl9 = vlSelf->sh4_fpu_dot__DOT__spfl8;
    vlSelf->sh4_fpu_dot__DOT__z9 = vlSelf->sh4_fpu_dot__DOT__z8;
    vlSelf->sh4_fpu_dot__DOT__spres9 = vlSelf->sh4_fpu_dot__DOT__spres8;
    vlSelf->sh4_fpu_dot__DOT__sp9 = vlSelf->sh4_fpu_dot__DOT__sp8;
    vlSelf->sh4_fpu_dot__DOT__lzc = 0x36U;
    if ((1U & (IData)(vlSelf->sh4_fpu_dot__DOT__mg8))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x35U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 1U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x34U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 2U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x33U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 3U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x32U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 4U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x31U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 5U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x30U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 6U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x2fU;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 7U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x2eU;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 8U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x2dU;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 9U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x2cU;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0xaU)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x2bU;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0xbU)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x2aU;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0xcU)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x29U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0xdU)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x28U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0xeU)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x27U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0xfU)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x26U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x10U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x25U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x11U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x24U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x12U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x23U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x13U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x22U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x14U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x21U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x15U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x20U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x16U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x1fU;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x17U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x1eU;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x18U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x1dU;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x19U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x1cU;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x1aU)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x1bU;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x1bU)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x1aU;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x1cU)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x19U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x1dU)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x18U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x1eU)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x17U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x1fU)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x16U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x20U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x15U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x21U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x14U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x22U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x13U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x23U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x12U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x24U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x11U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x25U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0x10U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x26U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0xfU;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x27U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0xeU;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x28U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0xdU;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x29U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0xcU;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x2aU)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0xbU;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x2bU)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0xaU;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x2cU)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 9U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x2dU)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 8U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x2eU)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 7U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x2fU)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 6U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x30U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 5U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x31U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 4U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x32U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 3U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x33U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 2U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x34U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 1U;
    }
    if ((1U & (IData)((vlSelf->sh4_fpu_dot__DOT__mg8 
                       >> 0x35U)))) {
        vlSelf->sh4_fpu_dot__DOT__lzc = 0U;
    }
    vlSelf->sh4_fpu_dot__DOT__rm7 = vlSelf->sh4_fpu_dot__DOT__rm6;
    vlSelf->sh4_fpu_dot__DOT__emax7 = vlSelf->sh4_fpu_dot__DOT__emax6;
    vlSelf->sh4_fpu_dot__DOT__v8 = ((IData)(vlSelf->sh4_fpu_dot__DOT__v7) 
                                    & (~ (IData)(vlSelf->rst)));
    vlSelf->sh4_fpu_dot__DOT__spfl8 = vlSelf->sh4_fpu_dot__DOT__spfl7;
    vlSelf->sh4_fpu_dot__DOT__z8 = (0ULL == vlSelf->sh4_fpu_dot__DOT__sum7);
    vlSelf->sh4_fpu_dot__DOT__spres8 = vlSelf->sh4_fpu_dot__DOT__spres7;
    vlSelf->sh4_fpu_dot__DOT__sp8 = vlSelf->sh4_fpu_dot__DOT__sp7;
    vlSelf->sh4_fpu_dot__DOT__rm6 = vlSelf->sh4_fpu_dot__DOT__rm5;
    vlSelf->sh4_fpu_dot__DOT__emax6 = vlSelf->sh4_fpu_dot__DOT__emax5;
    vlSelf->sh4_fpu_dot__DOT__v7 = ((IData)(vlSelf->sh4_fpu_dot__DOT__v6) 
                                    & (~ (IData)(vlSelf->rst)));
    vlSelf->sh4_fpu_dot__DOT__spfl7 = vlSelf->sh4_fpu_dot__DOT__spfl6;
    vlSelf->sh4_fpu_dot__DOT__sum7 = (0x3fffffffffffffULL 
                                      & (vlSelf->sh4_fpu_dot__DOT__s01 
                                         + vlSelf->sh4_fpu_dot__DOT__s23));
    vlSelf->sh4_fpu_dot__DOT__spres7 = vlSelf->sh4_fpu_dot__DOT__spres6;
    vlSelf->sh4_fpu_dot__DOT__sp7 = vlSelf->sh4_fpu_dot__DOT__sp6;
    vlSelf->sh4_fpu_dot__DOT__rm5 = vlSelf->sh4_fpu_dot__DOT__rm4;
    vlSelf->sh4_fpu_dot__DOT__emax5 = vlSelf->sh4_fpu_dot__DOT__emax4;
    vlSelf->sh4_fpu_dot__DOT__v6 = ((IData)(vlSelf->sh4_fpu_dot__DOT__v5) 
                                    & (~ (IData)(vlSelf->rst)));
    vlSelf->sh4_fpu_dot__DOT__spfl6 = vlSelf->sh4_fpu_dot__DOT__spfl5;
    vlSelf->sh4_fpu_dot__DOT__s01 = (0x3fffffffffffffULL 
                                     & (vlSelf->sh4_fpu_dot__DOT__t
                                        [0U] + vlSelf->sh4_fpu_dot__DOT__t
                                        [1U]));
    vlSelf->sh4_fpu_dot__DOT__s23 = (0x3fffffffffffffULL 
                                     & (vlSelf->sh4_fpu_dot__DOT__t
                                        [2U] + vlSelf->sh4_fpu_dot__DOT__t
                                        [3U]));
    vlSelf->sh4_fpu_dot__DOT__spres6 = vlSelf->sh4_fpu_dot__DOT__spres5;
    vlSelf->sh4_fpu_dot__DOT__sp6 = vlSelf->sh4_fpu_dot__DOT__sp5;
    vlSelf->sh4_fpu_dot__DOT__t[0U] = (0x3fffffffffffffULL 
                                       & (vlSelf->sh4_fpu_dot__DOT__ps5
                                          [0U] ? (- 
                                                  vlSelf->sh4_fpu_dot__DOT__al5
                                                  [0U])
                                           : vlSelf->sh4_fpu_dot__DOT__al5
                                          [0U]));
    vlSelf->sh4_fpu_dot__DOT__t[1U] = (0x3fffffffffffffULL 
                                       & (vlSelf->sh4_fpu_dot__DOT__ps5
                                          [1U] ? (- 
                                                  vlSelf->sh4_fpu_dot__DOT__al5
                                                  [1U])
                                           : vlSelf->sh4_fpu_dot__DOT__al5
                                          [1U]));
    vlSelf->sh4_fpu_dot__DOT__t[2U] = (0x3fffffffffffffULL 
                                       & (vlSelf->sh4_fpu_dot__DOT__ps5
                                          [2U] ? (- 
                                                  vlSelf->sh4_fpu_dot__DOT__al5
                                                  [2U])
                                           : vlSelf->sh4_fpu_dot__DOT__al5
                                          [2U]));
    vlSelf->sh4_fpu_dot__DOT__t[3U] = (0x3fffffffffffffULL 
                                       & (vlSelf->sh4_fpu_dot__DOT__ps5
                                          [3U] ? (- 
                                                  vlSelf->sh4_fpu_dot__DOT__al5
                                                  [3U])
                                           : vlSelf->sh4_fpu_dot__DOT__al5
                                          [3U]));
    vlSelf->sh4_fpu_dot__DOT__rm4 = vlSelf->sh4_fpu_dot__DOT__rm3;
    vlSelf->sh4_fpu_dot__DOT__emax4 = vlSelf->sh4_fpu_dot__DOT__emx;
    vlSelf->sh4_fpu_dot__DOT__v5 = ((IData)(vlSelf->sh4_fpu_dot__DOT__v4) 
                                    & (~ (IData)(vlSelf->rst)));
    vlSelf->sh4_fpu_dot__DOT__spfl5 = vlSelf->sh4_fpu_dot__DOT__spfl4;
    vlSelf->sh4_fpu_dot__DOT__spres5 = vlSelf->sh4_fpu_dot__DOT__spres4;
    vlSelf->sh4_fpu_dot__DOT__sp5 = vlSelf->sh4_fpu_dot__DOT__sp4;
    sh4_fpu_dot__DOT__c0 = (((~ vlSelf->sh4_fpu_dot__DOT__pz3
                              [0U]) & (vlSelf->sh4_fpu_dot__DOT__pz3
                                       [1U] | VL_GTES_III(10, 
                                                          vlSelf->sh4_fpu_dot__DOT__en3
                                                          [0U], 
                                                          vlSelf->sh4_fpu_dot__DOT__en3
                                                          [1U])))
                             ? (vlSelf->sh4_fpu_dot__DOT__pz3
                                [0U] ? 0x200U : vlSelf->sh4_fpu_dot__DOT__en3
                                [0U]) : (vlSelf->sh4_fpu_dot__DOT__pz3
                                         [1U] ? 0x200U
                                          : vlSelf->sh4_fpu_dot__DOT__en3
                                         [1U]));
    sh4_fpu_dot__DOT__c1 = (((~ vlSelf->sh4_fpu_dot__DOT__pz3
                              [2U]) & (vlSelf->sh4_fpu_dot__DOT__pz3
                                       [3U] | VL_GTES_III(10, 
                                                          vlSelf->sh4_fpu_dot__DOT__en3
                                                          [2U], 
                                                          vlSelf->sh4_fpu_dot__DOT__en3
                                                          [3U])))
                             ? (vlSelf->sh4_fpu_dot__DOT__pz3
                                [2U] ? 0x200U : vlSelf->sh4_fpu_dot__DOT__en3
                                [2U]) : (vlSelf->sh4_fpu_dot__DOT__pz3
                                         [3U] ? 0x200U
                                          : vlSelf->sh4_fpu_dot__DOT__en3
                                         [3U]));
    vlSelf->sh4_fpu_dot__DOT__emx = (VL_GTES_III(10, (IData)(sh4_fpu_dot__DOT__c0), (IData)(sh4_fpu_dot__DOT__c1))
                                      ? (IData)(sh4_fpu_dot__DOT__c0)
                                      : (IData)(sh4_fpu_dot__DOT__c1));
    vlSelf->sh4_fpu_dot__DOT__rm3 = vlSelf->sh4_fpu_dot__DOT__rm2;
    vlSelf->sh4_fpu_dot__DOT__sh[0U] = (0x3ffU & ((IData)(vlSelf->sh4_fpu_dot__DOT__emax4) 
                                                  - 
                                                  vlSelf->sh4_fpu_dot__DOT__en4
                                                  [0U]));
    vlSelf->sh4_fpu_dot__DOT__al_c[0U] = (vlSelf->sh4_fpu_dot__DOT__pz4
                                          [0U] ? 0ULL
                                           : (VL_LTS_III(10, 0x32U, 
                                                         vlSelf->sh4_fpu_dot__DOT__sh
                                                         [0U])
                                               ? 0ULL
                                               : (0xfffffffffffffULL 
                                                  & ((vlSelf->sh4_fpu_dot__DOT__pn4
                                                      [0U] 
                                                      << 2U) 
                                                     >> 
                                                     (0x3fU 
                                                      & vlSelf->sh4_fpu_dot__DOT__sh
                                                      [0U])))));
    vlSelf->sh4_fpu_dot__DOT__sh[1U] = (0x3ffU & ((IData)(vlSelf->sh4_fpu_dot__DOT__emax4) 
                                                  - 
                                                  vlSelf->sh4_fpu_dot__DOT__en4
                                                  [1U]));
    vlSelf->sh4_fpu_dot__DOT__al_c[1U] = (vlSelf->sh4_fpu_dot__DOT__pz4
                                          [1U] ? 0ULL
                                           : (VL_LTS_III(10, 0x32U, 
                                                         vlSelf->sh4_fpu_dot__DOT__sh
                                                         [1U])
                                               ? 0ULL
                                               : (0xfffffffffffffULL 
                                                  & ((vlSelf->sh4_fpu_dot__DOT__pn4
                                                      [1U] 
                                                      << 2U) 
                                                     >> 
                                                     (0x3fU 
                                                      & vlSelf->sh4_fpu_dot__DOT__sh
                                                      [1U])))));
    vlSelf->sh4_fpu_dot__DOT__sh[2U] = (0x3ffU & ((IData)(vlSelf->sh4_fpu_dot__DOT__emax4) 
                                                  - 
                                                  vlSelf->sh4_fpu_dot__DOT__en4
                                                  [2U]));
    vlSelf->sh4_fpu_dot__DOT__al_c[2U] = (vlSelf->sh4_fpu_dot__DOT__pz4
                                          [2U] ? 0ULL
                                           : (VL_LTS_III(10, 0x32U, 
                                                         vlSelf->sh4_fpu_dot__DOT__sh
                                                         [2U])
                                               ? 0ULL
                                               : (0xfffffffffffffULL 
                                                  & ((vlSelf->sh4_fpu_dot__DOT__pn4
                                                      [2U] 
                                                      << 2U) 
                                                     >> 
                                                     (0x3fU 
                                                      & vlSelf->sh4_fpu_dot__DOT__sh
                                                      [2U])))));
    vlSelf->sh4_fpu_dot__DOT__sh[3U] = (0x3ffU & ((IData)(vlSelf->sh4_fpu_dot__DOT__emax4) 
                                                  - 
                                                  vlSelf->sh4_fpu_dot__DOT__en4
                                                  [3U]));
    vlSelf->sh4_fpu_dot__DOT__al_c[3U] = (vlSelf->sh4_fpu_dot__DOT__pz4
                                          [3U] ? 0ULL
                                           : (VL_LTS_III(10, 0x32U, 
                                                         vlSelf->sh4_fpu_dot__DOT__sh
                                                         [3U])
                                               ? 0ULL
                                               : (0xfffffffffffffULL 
                                                  & ((vlSelf->sh4_fpu_dot__DOT__pn4
                                                      [3U] 
                                                      << 2U) 
                                                     >> 
                                                     (0x3fU 
                                                      & vlSelf->sh4_fpu_dot__DOT__sh
                                                      [3U])))));
    vlSelf->sh4_fpu_dot__DOT__v4 = ((IData)(vlSelf->sh4_fpu_dot__DOT__v3) 
                                    & (~ (IData)(vlSelf->rst)));
    vlSelf->sh4_fpu_dot__DOT__spfl4 = vlSelf->sh4_fpu_dot__DOT__spfl3;
    vlSelf->sh4_fpu_dot__DOT__spres4 = vlSelf->sh4_fpu_dot__DOT__spres3;
    vlSelf->sh4_fpu_dot__DOT__sp4 = vlSelf->sh4_fpu_dot__DOT__sp3;
    vlSelf->sh4_fpu_dot__DOT__rm2 = vlSelf->sh4_fpu_dot__DOT__rm1;
    vlSelf->sh4_fpu_dot__DOT__v3 = ((IData)(vlSelf->sh4_fpu_dot__DOT__v2) 
                                    & (~ (IData)(vlSelf->rst)));
    vlSelf->sh4_fpu_dot__DOT__spfl3 = vlSelf->sh4_fpu_dot__DOT__spfl2;
    vlSelf->sh4_fpu_dot__DOT__spres3 = vlSelf->sh4_fpu_dot__DOT__spres2;
    vlSelf->sh4_fpu_dot__DOT__sp3 = vlSelf->sh4_fpu_dot__DOT__sp2;
    vlSelf->sh4_fpu_dot__DOT__rm1 = vlSelf->in_rm;
    vlSelf->sh4_fpu_dot__DOT__v2 = ((IData)(vlSelf->sh4_fpu_dot__DOT__v1) 
                                    & (~ (IData)(vlSelf->rst)));
    vlSelf->sh4_fpu_dot__DOT__spfl2 = vlSelf->sh4_fpu_dot__DOT__sp_fl;
    vlSelf->sh4_fpu_dot__DOT__spres2 = vlSelf->sh4_fpu_dot__DOT__sp_res;
    vlSelf->sh4_fpu_dot__DOT__sp2 = vlSelf->sh4_fpu_dot__DOT__sp_v;
    sh4_fpu_dot__DOT__any_snan = 0U;
    sh4_fpu_dot__DOT__any_qnan = 0U;
    sh4_fpu_dot__DOT__any_den = 0U;
    sh4_fpu_dot__DOT__any_pinf = 0U;
    sh4_fpu_dot__DOT__any_ninf = 0U;
    sh4_fpu_dot__DOT__inf0 = 0U;
    sh4_fpu_dot__DOT__allz = 1U;
    sh4_fpu_dot__DOT__zs = 1U;
    vlSelf->sh4_fpu_dot__DOT__pinf[0U] = ((2U == vlSelf->sh4_fpu_dot__DOT__kx1
                                           [0U]) | 
                                          (2U == vlSelf->sh4_fpu_dot__DOT__ky1
                                           [0U]));
    if (((4U == vlSelf->sh4_fpu_dot__DOT__kx1[0U]) 
         | (4U == vlSelf->sh4_fpu_dot__DOT__ky1[0U]))) {
        sh4_fpu_dot__DOT__any_snan = 1U;
    }
    if (((3U == vlSelf->sh4_fpu_dot__DOT__kx1[0U]) 
         | (3U == vlSelf->sh4_fpu_dot__DOT__ky1[0U]))) {
        sh4_fpu_dot__DOT__any_qnan = 1U;
    }
    if (((5U == vlSelf->sh4_fpu_dot__DOT__kx1[0U]) 
         | (5U == vlSelf->sh4_fpu_dot__DOT__ky1[0U]))) {
        sh4_fpu_dot__DOT__any_den = 1U;
    }
    if ((((2U == vlSelf->sh4_fpu_dot__DOT__kx1[0U]) 
          & (0U == vlSelf->sh4_fpu_dot__DOT__ky1[0U])) 
         | ((0U == vlSelf->sh4_fpu_dot__DOT__kx1[0U]) 
            & (2U == vlSelf->sh4_fpu_dot__DOT__ky1[0U])))) {
        sh4_fpu_dot__DOT__inf0 = 1U;
    }
    if ((vlSelf->sh4_fpu_dot__DOT__pinf[0U] & (~ vlSelf->sh4_fpu_dot__DOT__ps1
                                               [0U]))) {
        sh4_fpu_dot__DOT__any_pinf = 1U;
    }
    if ((vlSelf->sh4_fpu_dot__DOT__pinf[0U] & vlSelf->sh4_fpu_dot__DOT__ps1
         [0U])) {
        sh4_fpu_dot__DOT__any_ninf = 1U;
    }
    if ((1U & (~ vlSelf->sh4_fpu_dot__DOT__pz1[0U]))) {
        sh4_fpu_dot__DOT__allz = 0U;
    }
    if ((vlSelf->sh4_fpu_dot__DOT__pz1[0U] & (~ vlSelf->sh4_fpu_dot__DOT__ps1
                                              [0U]))) {
        sh4_fpu_dot__DOT__zs = 0U;
    }
    vlSelf->sh4_fpu_dot__DOT__pinf[1U] = ((2U == vlSelf->sh4_fpu_dot__DOT__kx1
                                           [1U]) | 
                                          (2U == vlSelf->sh4_fpu_dot__DOT__ky1
                                           [1U]));
    if (((4U == vlSelf->sh4_fpu_dot__DOT__kx1[1U]) 
         | (4U == vlSelf->sh4_fpu_dot__DOT__ky1[1U]))) {
        sh4_fpu_dot__DOT__any_snan = 1U;
    }
    if (((3U == vlSelf->sh4_fpu_dot__DOT__kx1[1U]) 
         | (3U == vlSelf->sh4_fpu_dot__DOT__ky1[1U]))) {
        sh4_fpu_dot__DOT__any_qnan = 1U;
    }
    if (((5U == vlSelf->sh4_fpu_dot__DOT__kx1[1U]) 
         | (5U == vlSelf->sh4_fpu_dot__DOT__ky1[1U]))) {
        sh4_fpu_dot__DOT__any_den = 1U;
    }
    if ((((2U == vlSelf->sh4_fpu_dot__DOT__kx1[1U]) 
          & (0U == vlSelf->sh4_fpu_dot__DOT__ky1[1U])) 
         | ((0U == vlSelf->sh4_fpu_dot__DOT__kx1[1U]) 
            & (2U == vlSelf->sh4_fpu_dot__DOT__ky1[1U])))) {
        sh4_fpu_dot__DOT__inf0 = 1U;
    }
    if ((vlSelf->sh4_fpu_dot__DOT__pinf[1U] & (~ vlSelf->sh4_fpu_dot__DOT__ps1
                                               [1U]))) {
        sh4_fpu_dot__DOT__any_pinf = 1U;
    }
    if ((vlSelf->sh4_fpu_dot__DOT__pinf[1U] & vlSelf->sh4_fpu_dot__DOT__ps1
         [1U])) {
        sh4_fpu_dot__DOT__any_ninf = 1U;
    }
    if ((1U & (~ vlSelf->sh4_fpu_dot__DOT__pz1[1U]))) {
        sh4_fpu_dot__DOT__allz = 0U;
    }
    if ((vlSelf->sh4_fpu_dot__DOT__pz1[1U] & (~ vlSelf->sh4_fpu_dot__DOT__ps1
                                              [1U]))) {
        sh4_fpu_dot__DOT__zs = 0U;
    }
    vlSelf->sh4_fpu_dot__DOT__pinf[2U] = ((2U == vlSelf->sh4_fpu_dot__DOT__kx1
                                           [2U]) | 
                                          (2U == vlSelf->sh4_fpu_dot__DOT__ky1
                                           [2U]));
    if (((4U == vlSelf->sh4_fpu_dot__DOT__kx1[2U]) 
         | (4U == vlSelf->sh4_fpu_dot__DOT__ky1[2U]))) {
        sh4_fpu_dot__DOT__any_snan = 1U;
    }
    if (((3U == vlSelf->sh4_fpu_dot__DOT__kx1[2U]) 
         | (3U == vlSelf->sh4_fpu_dot__DOT__ky1[2U]))) {
        sh4_fpu_dot__DOT__any_qnan = 1U;
    }
    if (((5U == vlSelf->sh4_fpu_dot__DOT__kx1[2U]) 
         | (5U == vlSelf->sh4_fpu_dot__DOT__ky1[2U]))) {
        sh4_fpu_dot__DOT__any_den = 1U;
    }
    if ((((2U == vlSelf->sh4_fpu_dot__DOT__kx1[2U]) 
          & (0U == vlSelf->sh4_fpu_dot__DOT__ky1[2U])) 
         | ((0U == vlSelf->sh4_fpu_dot__DOT__kx1[2U]) 
            & (2U == vlSelf->sh4_fpu_dot__DOT__ky1[2U])))) {
        sh4_fpu_dot__DOT__inf0 = 1U;
    }
    if ((vlSelf->sh4_fpu_dot__DOT__pinf[2U] & (~ vlSelf->sh4_fpu_dot__DOT__ps1
                                               [2U]))) {
        sh4_fpu_dot__DOT__any_pinf = 1U;
    }
    if ((vlSelf->sh4_fpu_dot__DOT__pinf[2U] & vlSelf->sh4_fpu_dot__DOT__ps1
         [2U])) {
        sh4_fpu_dot__DOT__any_ninf = 1U;
    }
    if ((1U & (~ vlSelf->sh4_fpu_dot__DOT__pz1[2U]))) {
        sh4_fpu_dot__DOT__allz = 0U;
    }
    if ((vlSelf->sh4_fpu_dot__DOT__pz1[2U] & (~ vlSelf->sh4_fpu_dot__DOT__ps1
                                              [2U]))) {
        sh4_fpu_dot__DOT__zs = 0U;
    }
    vlSelf->sh4_fpu_dot__DOT__pinf[3U] = ((2U == vlSelf->sh4_fpu_dot__DOT__kx1
                                           [3U]) | 
                                          (2U == vlSelf->sh4_fpu_dot__DOT__ky1
                                           [3U]));
    if (((4U == vlSelf->sh4_fpu_dot__DOT__kx1[3U]) 
         | (4U == vlSelf->sh4_fpu_dot__DOT__ky1[3U]))) {
        sh4_fpu_dot__DOT__any_snan = 1U;
    }
    if (((3U == vlSelf->sh4_fpu_dot__DOT__kx1[3U]) 
         | (3U == vlSelf->sh4_fpu_dot__DOT__ky1[3U]))) {
        sh4_fpu_dot__DOT__any_qnan = 1U;
    }
    if (((5U == vlSelf->sh4_fpu_dot__DOT__kx1[3U]) 
         | (5U == vlSelf->sh4_fpu_dot__DOT__ky1[3U]))) {
        sh4_fpu_dot__DOT__any_den = 1U;
    }
    if ((((2U == vlSelf->sh4_fpu_dot__DOT__kx1[3U]) 
          & (0U == vlSelf->sh4_fpu_dot__DOT__ky1[3U])) 
         | ((0U == vlSelf->sh4_fpu_dot__DOT__kx1[3U]) 
            & (2U == vlSelf->sh4_fpu_dot__DOT__ky1[3U])))) {
        sh4_fpu_dot__DOT__inf0 = 1U;
    }
    if ((vlSelf->sh4_fpu_dot__DOT__pinf[3U] & (~ vlSelf->sh4_fpu_dot__DOT__ps1
                                               [3U]))) {
        sh4_fpu_dot__DOT__any_pinf = 1U;
    }
    if ((vlSelf->sh4_fpu_dot__DOT__pinf[3U] & vlSelf->sh4_fpu_dot__DOT__ps1
         [3U])) {
        sh4_fpu_dot__DOT__any_ninf = 1U;
    }
    if ((1U & (~ vlSelf->sh4_fpu_dot__DOT__pz1[3U]))) {
        sh4_fpu_dot__DOT__allz = 0U;
    }
    if ((vlSelf->sh4_fpu_dot__DOT__pz1[3U] & (~ vlSelf->sh4_fpu_dot__DOT__ps1
                                              [3U]))) {
        sh4_fpu_dot__DOT__zs = 0U;
    }
    vlSelf->sh4_fpu_dot__DOT__sp_v = 1U;
    vlSelf->sh4_fpu_dot__DOT__sp_res = 0U;
    vlSelf->sh4_fpu_dot__DOT__sp_fl = 0U;
    if (sh4_fpu_dot__DOT__any_snan) {
        vlSelf->sh4_fpu_dot__DOT__sp_res = 0x7fbfffffU;
        vlSelf->sh4_fpu_dot__DOT__sp_fl = (0x10U | (IData)(vlSelf->sh4_fpu_dot__DOT__sp_fl));
    } else if (sh4_fpu_dot__DOT__any_qnan) {
        vlSelf->sh4_fpu_dot__DOT__sp_res = 0x7fbfffffU;
    } else if (sh4_fpu_dot__DOT__any_den) {
        vlSelf->sh4_fpu_dot__DOT__sp_fl = (0x20U | (IData)(vlSelf->sh4_fpu_dot__DOT__sp_fl));
    } else if (((IData)(sh4_fpu_dot__DOT__inf0) | ((IData)(sh4_fpu_dot__DOT__any_pinf) 
                                                   & (IData)(sh4_fpu_dot__DOT__any_ninf)))) {
        vlSelf->sh4_fpu_dot__DOT__sp_res = 0x7fbfffffU;
        vlSelf->sh4_fpu_dot__DOT__sp_fl = (0x10U | (IData)(vlSelf->sh4_fpu_dot__DOT__sp_fl));
    } else if (sh4_fpu_dot__DOT__any_pinf) {
        vlSelf->sh4_fpu_dot__DOT__sp_res = 0x7f800000U;
    } else if (sh4_fpu_dot__DOT__any_ninf) {
        vlSelf->sh4_fpu_dot__DOT__sp_res = 0xff800000U;
    } else if (sh4_fpu_dot__DOT__allz) {
        vlSelf->sh4_fpu_dot__DOT__sp_res = ((IData)(sh4_fpu_dot__DOT__zs) 
                                            << 0x1fU);
    } else {
        vlSelf->sh4_fpu_dot__DOT__sp_v = 0U;
    }
    vlSelf->sh4_fpu_dot__DOT__v1 = ((IData)(vlSelf->in_v) 
                                    & (~ (IData)(vlSelf->rst)));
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
            VL_FATAL_MT("../../rtl/sh4_fpu_dot.sv", 6, "", "Input combinational region did not converge.");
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
            VL_FATAL_MT("../../rtl/sh4_fpu_dot.sv", 6, "", "NBA region did not converge.");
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
                VL_FATAL_MT("../../rtl/sh4_fpu_dot.sv", 6, "", "Active region did not converge.");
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
    if (VL_UNLIKELY((vlSelf->in_rm & 0xfeU))) {
        Verilated::overWidthError("in_rm");}
    if (VL_UNLIKELY((vlSelf->in_dn & 0xfeU))) {
        Verilated::overWidthError("in_dn");}
}
#endif  // VL_DEBUG
