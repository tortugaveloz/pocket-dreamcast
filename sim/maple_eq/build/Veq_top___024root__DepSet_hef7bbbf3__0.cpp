// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Veq_top.h for the primary calling header

#include "Veq_top__pch.h"
#include "Veq_top___024root.h"

VL_INLINE_OPT void Veq_top___024root___ico_sequent__TOP__0(Veq_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Veq_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Veq_top___024root___ico_sequent__TOP__0\n"); );
    // Init
    IData/*31:0*/ __Vfunc_eq_top__DOT__ua__DOT__merge__0__Vfuncout;
    __Vfunc_eq_top__DOT__ua__DOT__merge__0__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_eq_top__DOT__ua__DOT__merge__0__o;
    __Vfunc_eq_top__DOT__ua__DOT__merge__0__o = 0;
    IData/*31:0*/ __Vfunc_eq_top__DOT__ua__DOT__merge__0__n;
    __Vfunc_eq_top__DOT__ua__DOT__merge__0__n = 0;
    CData/*3:0*/ __Vfunc_eq_top__DOT__ua__DOT__merge__0__be;
    __Vfunc_eq_top__DOT__ua__DOT__merge__0__be = 0;
    IData/*31:0*/ __Vfunc_eq_top__DOT__ub__DOT__merge__15__Vfuncout;
    __Vfunc_eq_top__DOT__ub__DOT__merge__15__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_eq_top__DOT__ub__DOT__merge__15__o;
    __Vfunc_eq_top__DOT__ub__DOT__merge__15__o = 0;
    IData/*31:0*/ __Vfunc_eq_top__DOT__ub__DOT__merge__15__n;
    __Vfunc_eq_top__DOT__ub__DOT__merge__15__n = 0;
    CData/*3:0*/ __Vfunc_eq_top__DOT__ub__DOT__merge__15__be;
    __Vfunc_eq_top__DOT__ub__DOT__merge__15__be = 0;
    // Body
    vlSelf->eq_top__DOT__ua__DOT__wr = ((IData)(vlSelf->p_sel) 
                                        & (IData)(vlSelf->p_we));
    if ((0x20U & (IData)(vlSelf->p_addr))) {
        if ((0x10U & (IData)(vlSelf->p_addr))) {
            vlSelf->a_rdata = 0U;
            vlSelf->b_rdata = 0U;
        } else if ((8U & (IData)(vlSelf->p_addr))) {
            vlSelf->a_rdata = 0U;
            vlSelf->b_rdata = 0U;
        } else if ((4U & (IData)(vlSelf->p_addr))) {
            vlSelf->a_rdata = 0U;
            vlSelf->b_rdata = 0U;
        } else if ((2U & (IData)(vlSelf->p_addr))) {
            if ((1U & (IData)(vlSelf->p_addr))) {
                vlSelf->a_rdata = vlSelf->eq_top__DOT__ua__DOT__prot;
                vlSelf->b_rdata = vlSelf->eq_top__DOT__ub__DOT__prot;
            } else {
                vlSelf->a_rdata = 0U;
                vlSelf->b_rdata = 0U;
            }
        } else if ((1U & (IData)(vlSelf->p_addr))) {
            vlSelf->a_rdata = 0U;
            vlSelf->b_rdata = 0U;
        } else {
            vlSelf->a_rdata = vlSelf->eq_top__DOT__ua__DOT__speed;
            vlSelf->b_rdata = vlSelf->eq_top__DOT__ub__DOT__speed;
        }
    } else if ((0x10U & (IData)(vlSelf->p_addr))) {
        vlSelf->a_rdata = 0U;
        vlSelf->b_rdata = 0U;
    } else if ((8U & (IData)(vlSelf->p_addr))) {
        vlSelf->a_rdata = 0U;
        vlSelf->b_rdata = 0U;
    } else if ((4U & (IData)(vlSelf->p_addr))) {
        if ((2U & (IData)(vlSelf->p_addr))) {
            if ((1U & (IData)(vlSelf->p_addr))) {
                vlSelf->a_rdata = 0U;
                vlSelf->b_rdata = 0U;
            } else {
                vlSelf->a_rdata = vlSelf->eq_top__DOT__ua__DOT__busy;
                vlSelf->b_rdata = vlSelf->eq_top__DOT__ub__DOT__busy;
            }
        } else if ((1U & (IData)(vlSelf->p_addr))) {
            vlSelf->a_rdata = vlSelf->eq_top__DOT__ua__DOT__ena;
            vlSelf->b_rdata = vlSelf->eq_top__DOT__ub__DOT__ena;
        } else {
            vlSelf->a_rdata = vlSelf->eq_top__DOT__ua__DOT__tsel;
            vlSelf->b_rdata = vlSelf->eq_top__DOT__ub__DOT__tsel;
        }
    } else if ((2U & (IData)(vlSelf->p_addr))) {
        vlSelf->a_rdata = 0U;
        vlSelf->b_rdata = 0U;
    } else if ((1U & (IData)(vlSelf->p_addr))) {
        vlSelf->a_rdata = (vlSelf->eq_top__DOT__ua__DOT__dma_addr 
                           << 2U);
        vlSelf->b_rdata = (vlSelf->eq_top__DOT__ub__DOT__dma_addr 
                           << 2U);
    } else {
        vlSelf->a_rdata = 0U;
        vlSelf->b_rdata = 0U;
    }
    __Vfunc_eq_top__DOT__ua__DOT__merge__0__be = vlSelf->p_be;
    __Vfunc_eq_top__DOT__ua__DOT__merge__0__n = vlSelf->p_wdata;
    __Vfunc_eq_top__DOT__ua__DOT__merge__0__o = (vlSelf->eq_top__DOT__ua__DOT__dma_addr 
                                                 << 2U);
    __Vfunc_eq_top__DOT__ua__DOT__merge__0__Vfuncout 
        = ((((8U & (IData)(__Vfunc_eq_top__DOT__ua__DOT__merge__0__be))
              ? (__Vfunc_eq_top__DOT__ua__DOT__merge__0__n 
                 >> 0x18U) : (__Vfunc_eq_top__DOT__ua__DOT__merge__0__o 
                              >> 0x18U)) << 0x18U) 
           | ((0xff0000U & (((4U & (IData)(__Vfunc_eq_top__DOT__ua__DOT__merge__0__be))
                              ? (__Vfunc_eq_top__DOT__ua__DOT__merge__0__n 
                                 >> 0x10U) : (__Vfunc_eq_top__DOT__ua__DOT__merge__0__o 
                                              >> 0x10U)) 
                            << 0x10U)) | ((0xff00U 
                                           & (((2U 
                                                & (IData)(__Vfunc_eq_top__DOT__ua__DOT__merge__0__be))
                                                ? (__Vfunc_eq_top__DOT__ua__DOT__merge__0__n 
                                                   >> 8U)
                                                : (__Vfunc_eq_top__DOT__ua__DOT__merge__0__o 
                                                   >> 8U)) 
                                              << 8U)) 
                                          | (0xffU 
                                             & ((1U 
                                                 & (IData)(__Vfunc_eq_top__DOT__ua__DOT__merge__0__be))
                                                 ? __Vfunc_eq_top__DOT__ua__DOT__merge__0__n
                                                 : __Vfunc_eq_top__DOT__ua__DOT__merge__0__o)))));
    vlSelf->eq_top__DOT__ua__DOT__dma_new = __Vfunc_eq_top__DOT__ua__DOT__merge__0__Vfuncout;
    __Vfunc_eq_top__DOT__ub__DOT__merge__15__be = vlSelf->p_be;
    __Vfunc_eq_top__DOT__ub__DOT__merge__15__n = vlSelf->p_wdata;
    __Vfunc_eq_top__DOT__ub__DOT__merge__15__o = (vlSelf->eq_top__DOT__ub__DOT__dma_addr 
                                                  << 2U);
    __Vfunc_eq_top__DOT__ub__DOT__merge__15__Vfuncout 
        = ((((8U & (IData)(__Vfunc_eq_top__DOT__ub__DOT__merge__15__be))
              ? (__Vfunc_eq_top__DOT__ub__DOT__merge__15__n 
                 >> 0x18U) : (__Vfunc_eq_top__DOT__ub__DOT__merge__15__o 
                              >> 0x18U)) << 0x18U) 
           | ((0xff0000U & (((4U & (IData)(__Vfunc_eq_top__DOT__ub__DOT__merge__15__be))
                              ? (__Vfunc_eq_top__DOT__ub__DOT__merge__15__n 
                                 >> 0x10U) : (__Vfunc_eq_top__DOT__ub__DOT__merge__15__o 
                                              >> 0x10U)) 
                            << 0x10U)) | ((0xff00U 
                                           & (((2U 
                                                & (IData)(__Vfunc_eq_top__DOT__ub__DOT__merge__15__be))
                                                ? (__Vfunc_eq_top__DOT__ub__DOT__merge__15__n 
                                                   >> 8U)
                                                : (__Vfunc_eq_top__DOT__ub__DOT__merge__15__o 
                                                   >> 8U)) 
                                              << 8U)) 
                                          | (0xffU 
                                             & ((1U 
                                                 & (IData)(__Vfunc_eq_top__DOT__ub__DOT__merge__15__be))
                                                 ? __Vfunc_eq_top__DOT__ub__DOT__merge__15__n
                                                 : __Vfunc_eq_top__DOT__ub__DOT__merge__15__o)))));
    vlSelf->eq_top__DOT__ub__DOT__dma_new = __Vfunc_eq_top__DOT__ub__DOT__merge__15__Vfuncout;
    vlSelf->b_wr_data = (((QData)((IData)(((4U & (IData)(vlSelf->eq_top__DOT__ub__DOT__wsrc))
                                            ? ((2U 
                                                & (IData)(vlSelf->eq_top__DOT__ub__DOT__wsrc))
                                                ? vlSelf->eq_top__DOT__ub__DOT__rword
                                                : (
                                                   (1U 
                                                    & (IData)(vlSelf->eq_top__DOT__ub__DOT__wsrc))
                                                    ? vlSelf->eq_top__DOT__ub__DOT__par1
                                                    : 
                                                   (((IData)(vlSelf->pad_j2y) 
                                                     << 0x18U) 
                                                    | (((IData)(vlSelf->pad_j2x) 
                                                        << 0x10U) 
                                                       | (((IData)(vlSelf->pad_jy) 
                                                           << 8U) 
                                                          | (IData)(vlSelf->pad_jx))))))
                                            : ((2U 
                                                & (IData)(vlSelf->eq_top__DOT__ub__DOT__wsrc))
                                                ? (
                                                   (1U 
                                                    & (IData)(vlSelf->eq_top__DOT__ub__DOT__wsrc))
                                                    ? 
                                                   (((IData)(vlSelf->pad_lt) 
                                                     << 0x18U) 
                                                    | (((IData)(vlSelf->pad_rt) 
                                                        << 0x10U) 
                                                       | (0xffffU 
                                                          & (~ (IData)(vlSelf->pad_btn)))))
                                                    : vlSelf->eq_top__DOT__ub__DOT__rq_rom)
                                                : (
                                                   (1U 
                                                    & (IData)(vlSelf->eq_top__DOT__ub__DOT__wsrc))
                                                    ? 
                                                   ((IData)(vlSelf->eq_top__DOT__ub__DOT__fn) 
                                                    << 0x18U)
                                                    : 
                                                   ((0U 
                                                     == (IData)(vlSelf->eq_top__DOT__ub__DOT__r_kind))
                                                     ? 0xffffffffU
                                                     : 
                                                    (((IData)(vlSelf->eq_top__DOT__ub__DOT__r_len) 
                                                      << 0x18U) 
                                                     | ((0xff0000U 
                                                         & ((0xffff0000U 
                                                             & (vlSelf->eq_top__DOT__ub__DOT__hdr 
                                                                << 8U)) 
                                                            | ((IData)(vlSelf->eq_top__DOT__ub__DOT__present) 
                                                               << 0x10U))) 
                                                        | ((0xff00U 
                                                            & (vlSelf->eq_top__DOT__ub__DOT__hdr 
                                                               >> 8U)) 
                                                           | (IData)(vlSelf->eq_top__DOT__ub__DOT__r_code)))))))))) 
                          << 0x20U) | (QData)((IData)(
                                                      ((4U 
                                                        & (IData)(vlSelf->eq_top__DOT__ub__DOT__wsrc))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(vlSelf->eq_top__DOT__ub__DOT__wsrc))
                                                         ? vlSelf->eq_top__DOT__ub__DOT__rword
                                                         : 
                                                        ((1U 
                                                          & (IData)(vlSelf->eq_top__DOT__ub__DOT__wsrc))
                                                          ? vlSelf->eq_top__DOT__ub__DOT__par1
                                                          : 
                                                         (((IData)(vlSelf->pad_j2y) 
                                                           << 0x18U) 
                                                          | (((IData)(vlSelf->pad_j2x) 
                                                              << 0x10U) 
                                                             | (((IData)(vlSelf->pad_jy) 
                                                                 << 8U) 
                                                                | (IData)(vlSelf->pad_jx))))))
                                                        : 
                                                       ((2U 
                                                         & (IData)(vlSelf->eq_top__DOT__ub__DOT__wsrc))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(vlSelf->eq_top__DOT__ub__DOT__wsrc))
                                                          ? 
                                                         (((IData)(vlSelf->pad_lt) 
                                                           << 0x18U) 
                                                          | (((IData)(vlSelf->pad_rt) 
                                                              << 0x10U) 
                                                             | (0xffffU 
                                                                & (~ (IData)(vlSelf->pad_btn)))))
                                                          : vlSelf->eq_top__DOT__ub__DOT__rq_rom)
                                                         : 
                                                        ((1U 
                                                          & (IData)(vlSelf->eq_top__DOT__ub__DOT__wsrc))
                                                          ? 
                                                         ((IData)(vlSelf->eq_top__DOT__ub__DOT__fn) 
                                                          << 0x18U)
                                                          : 
                                                         ((0U 
                                                           == (IData)(vlSelf->eq_top__DOT__ub__DOT__r_kind))
                                                           ? 0xffffffffU
                                                           : 
                                                          (((IData)(vlSelf->eq_top__DOT__ub__DOT__r_len) 
                                                            << 0x18U) 
                                                           | ((0xff0000U 
                                                               & ((0xffff0000U 
                                                                   & (vlSelf->eq_top__DOT__ub__DOT__hdr 
                                                                      << 8U)) 
                                                                  | ((IData)(vlSelf->eq_top__DOT__ub__DOT__present) 
                                                                     << 0x10U))) 
                                                              | ((0xff00U 
                                                                  & (vlSelf->eq_top__DOT__ub__DOT__hdr 
                                                                     >> 8U)) 
                                                                 | (IData)(vlSelf->eq_top__DOT__ub__DOT__r_code)))))))))));
}

void Veq_top___024root___eval_ico(Veq_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Veq_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Veq_top___024root___eval_ico\n"); );
    // Body
    if ((1ULL & vlSelf->__VicoTriggered.word(0U))) {
        Veq_top___024root___ico_sequent__TOP__0(vlSelf);
    }
}

void Veq_top___024root___eval_triggers__ico(Veq_top___024root* vlSelf);

bool Veq_top___024root___eval_phase__ico(Veq_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Veq_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Veq_top___024root___eval_phase__ico\n"); );
    // Init
    CData/*0:0*/ __VicoExecute;
    // Body
    Veq_top___024root___eval_triggers__ico(vlSelf);
    __VicoExecute = vlSelf->__VicoTriggered.any();
    if (__VicoExecute) {
        Veq_top___024root___eval_ico(vlSelf);
    }
    return (__VicoExecute);
}

void Veq_top___024root___eval_act(Veq_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Veq_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Veq_top___024root___eval_act\n"); );
}

extern const VlWide<8>/*255:0*/ Veq_top__ConstPool__CONST_h30489f32_0;
extern const VlWide<15>/*479:0*/ Veq_top__ConstPool__CONST_h78a09862_0;

VL_INLINE_OPT void Veq_top___024root___nba_sequent__TOP__0(Veq_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Veq_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Veq_top___024root___nba_sequent__TOP__0\n"); );
    // Init
    IData/*31:0*/ eq_top__DOT__ua__DOT__w_lo;
    eq_top__DOT__ua__DOT__w_lo = 0;
    IData/*31:0*/ eq_top__DOT__ua__DOT__w_hi;
    eq_top__DOT__ua__DOT__w_hi = 0;
    CData/*0:0*/ eq_top__DOT__ub__DOT____VdfgExtracted_h1cf6f7f7__0;
    eq_top__DOT__ub__DOT____VdfgExtracted_h1cf6f7f7__0 = 0;
    CData/*0:0*/ eq_top__DOT__ub__DOT____VdfgExtracted_hb352ab87__0;
    eq_top__DOT__ub__DOT____VdfgExtracted_hb352ab87__0 = 0;
    CData/*0:0*/ eq_top__DOT__ub__DOT____VdfgExtracted_hbbabc5c8__0;
    eq_top__DOT__ub__DOT____VdfgExtracted_hbbabc5c8__0 = 0;
    CData/*0:0*/ eq_top__DOT__ub__DOT____VdfgExtracted_he3bd112a__0;
    eq_top__DOT__ub__DOT____VdfgExtracted_he3bd112a__0 = 0;
    CData/*0:0*/ eq_top__DOT__ub__DOT____VdfgExtracted_h04baae01__0;
    eq_top__DOT__ub__DOT____VdfgExtracted_h04baae01__0 = 0;
    CData/*0:0*/ eq_top__DOT__ub__DOT____VdfgExtracted_h64ab3af2__0;
    eq_top__DOT__ub__DOT____VdfgExtracted_h64ab3af2__0 = 0;
    CData/*0:0*/ eq_top__DOT__ub__DOT____VdfgExtracted_h8475cfbc__0;
    eq_top__DOT__ub__DOT____VdfgExtracted_h8475cfbc__0 = 0;
    CData/*0:0*/ eq_top__DOT__ub__DOT____VdfgExtracted_h2d9dff55__0;
    eq_top__DOT__ub__DOT____VdfgExtracted_h2d9dff55__0 = 0;
    CData/*0:0*/ eq_top__DOT__ub__DOT____VdfgExtracted_hd5bfcc44__0;
    eq_top__DOT__ub__DOT____VdfgExtracted_hd5bfcc44__0 = 0;
    IData/*31:0*/ __Vfunc_eq_top__DOT__ua__DOT__merge__0__Vfuncout;
    __Vfunc_eq_top__DOT__ua__DOT__merge__0__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_eq_top__DOT__ua__DOT__merge__0__o;
    __Vfunc_eq_top__DOT__ua__DOT__merge__0__o = 0;
    IData/*31:0*/ __Vfunc_eq_top__DOT__ua__DOT__merge__0__n;
    __Vfunc_eq_top__DOT__ua__DOT__merge__0__n = 0;
    CData/*3:0*/ __Vfunc_eq_top__DOT__ua__DOT__merge__0__be;
    __Vfunc_eq_top__DOT__ua__DOT__merge__0__be = 0;
    IData/*31:0*/ __Vfunc_eq_top__DOT__ua__DOT__merge__1__Vfuncout;
    __Vfunc_eq_top__DOT__ua__DOT__merge__1__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_eq_top__DOT__ua__DOT__merge__1__o;
    __Vfunc_eq_top__DOT__ua__DOT__merge__1__o = 0;
    IData/*31:0*/ __Vfunc_eq_top__DOT__ua__DOT__merge__1__n;
    __Vfunc_eq_top__DOT__ua__DOT__merge__1__n = 0;
    CData/*3:0*/ __Vfunc_eq_top__DOT__ua__DOT__merge__1__be;
    __Vfunc_eq_top__DOT__ua__DOT__merge__1__be = 0;
    IData/*31:0*/ __Vfunc_eq_top__DOT__ua__DOT__merge__2__Vfuncout;
    __Vfunc_eq_top__DOT__ua__DOT__merge__2__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_eq_top__DOT__ua__DOT__merge__2__o;
    __Vfunc_eq_top__DOT__ua__DOT__merge__2__o = 0;
    IData/*31:0*/ __Vfunc_eq_top__DOT__ua__DOT__merge__2__n;
    __Vfunc_eq_top__DOT__ua__DOT__merge__2__n = 0;
    CData/*3:0*/ __Vfunc_eq_top__DOT__ua__DOT__merge__2__be;
    __Vfunc_eq_top__DOT__ua__DOT__merge__2__be = 0;
    IData/*31:0*/ __Vfunc_eq_top__DOT__ua__DOT__ans_word__3__i;
    __Vfunc_eq_top__DOT__ua__DOT__ans_word__3__i = 0;
    IData/*31:0*/ __Vfunc_eq_top__DOT__ua__DOT__ans_word__9__i;
    __Vfunc_eq_top__DOT__ua__DOT__ans_word__9__i = 0;
    IData/*31:0*/ __Vfunc_eq_top__DOT__ub__DOT__merge__15__Vfuncout;
    __Vfunc_eq_top__DOT__ub__DOT__merge__15__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_eq_top__DOT__ub__DOT__merge__15__o;
    __Vfunc_eq_top__DOT__ub__DOT__merge__15__o = 0;
    IData/*31:0*/ __Vfunc_eq_top__DOT__ub__DOT__merge__15__n;
    __Vfunc_eq_top__DOT__ub__DOT__merge__15__n = 0;
    CData/*3:0*/ __Vfunc_eq_top__DOT__ub__DOT__merge__15__be;
    __Vfunc_eq_top__DOT__ub__DOT__merge__15__be = 0;
    IData/*31:0*/ __Vfunc_eq_top__DOT__ub__DOT__merge__16__Vfuncout;
    __Vfunc_eq_top__DOT__ub__DOT__merge__16__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_eq_top__DOT__ub__DOT__merge__16__o;
    __Vfunc_eq_top__DOT__ub__DOT__merge__16__o = 0;
    IData/*31:0*/ __Vfunc_eq_top__DOT__ub__DOT__merge__16__n;
    __Vfunc_eq_top__DOT__ub__DOT__merge__16__n = 0;
    CData/*3:0*/ __Vfunc_eq_top__DOT__ub__DOT__merge__16__be;
    __Vfunc_eq_top__DOT__ub__DOT__merge__16__be = 0;
    IData/*31:0*/ __Vfunc_eq_top__DOT__ub__DOT__merge__17__Vfuncout;
    __Vfunc_eq_top__DOT__ub__DOT__merge__17__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_eq_top__DOT__ub__DOT__merge__17__o;
    __Vfunc_eq_top__DOT__ub__DOT__merge__17__o = 0;
    IData/*31:0*/ __Vfunc_eq_top__DOT__ub__DOT__merge__17__n;
    __Vfunc_eq_top__DOT__ub__DOT__merge__17__n = 0;
    CData/*3:0*/ __Vfunc_eq_top__DOT__ub__DOT__merge__17__be;
    __Vfunc_eq_top__DOT__ub__DOT__merge__17__be = 0;
    IData/*21:0*/ __Vfunc_eq_top__DOT__ub__DOT__card_word__32__Vfuncout;
    __Vfunc_eq_top__DOT__ub__DOT__card_word__32__Vfuncout = 0;
    SData/*14:0*/ __Vfunc_eq_top__DOT__ub__DOT__card_word__32__w;
    __Vfunc_eq_top__DOT__ub__DOT__card_word__32__w = 0;
    IData/*21:0*/ __Vfunc_eq_top__DOT__ub__DOT__card_word__33__Vfuncout;
    __Vfunc_eq_top__DOT__ub__DOT__card_word__33__Vfuncout = 0;
    SData/*14:0*/ __Vfunc_eq_top__DOT__ub__DOT__card_word__33__w;
    __Vfunc_eq_top__DOT__ub__DOT__card_word__33__w = 0;
    CData/*6:0*/ __Vfunc_eq_top__DOT__ub__DOT__fmt_ra__34__Vfuncout;
    __Vfunc_eq_top__DOT__ub__DOT__fmt_ra__34__Vfuncout = 0;
    SData/*10:0*/ __Vfunc_eq_top__DOT__ub__DOT__fmt_ra__34__f;
    __Vfunc_eq_top__DOT__ub__DOT__fmt_ra__34__f = 0;
    CData/*0:0*/ __Vdly__eq_top__DOT__ua__DOT__rq;
    __Vdly__eq_top__DOT__ua__DOT__rq = 0;
    CData/*0:0*/ __Vdly__eq_top__DOT__ua__DOT__rw_wait;
    __Vdly__eq_top__DOT__ua__DOT__rw_wait = 0;
    CData/*0:0*/ __Vdly__eq_top__DOT__ua__DOT__rds;
    __Vdly__eq_top__DOT__ua__DOT__rds = 0;
    CData/*3:0*/ __Vdly__eq_top__DOT__ua__DOT__st;
    __Vdly__eq_top__DOT__ua__DOT__st = 0;
    CData/*0:0*/ __Vdly__eq_top__DOT__ua__DOT__busy;
    __Vdly__eq_top__DOT__ua__DOT__busy = 0;
    IData/*26:0*/ __Vdly__eq_top__DOT__ua__DOT__ptr;
    __Vdly__eq_top__DOT__ua__DOT__ptr = 0;
    IData/*26:0*/ __Vdly__eq_top__DOT__ua__DOT__raddr;
    __Vdly__eq_top__DOT__ua__DOT__raddr = 0;
    CData/*4:0*/ __Vdly__eq_top__DOT__ua__DOT__beat;
    __Vdly__eq_top__DOT__ua__DOT__beat = 0;
    CData/*0:0*/ __Vdly__eq_top__DOT__ub__DOT__wq;
    __Vdly__eq_top__DOT__ub__DOT__wq = 0;
    CData/*0:0*/ __Vdly__eq_top__DOT__ub__DOT__rw_wait;
    __Vdly__eq_top__DOT__ub__DOT__rw_wait = 0;
    IData/*31:0*/ __Vdly__eq_top__DOT__ub__DOT__rword;
    __Vdly__eq_top__DOT__ub__DOT__rword = 0;
    CData/*0:0*/ __Vdly__eq_top__DOT__ub__DOT__rv;
    __Vdly__eq_top__DOT__ub__DOT__rv = 0;
    CData/*3:0*/ __Vdly__eq_top__DOT__ub__DOT__st;
    __Vdly__eq_top__DOT__ub__DOT__st = 0;
    CData/*0:0*/ __Vdly__eq_top__DOT__ub__DOT__busy;
    __Vdly__eq_top__DOT__ub__DOT__busy = 0;
    CData/*5:0*/ __Vdly__eq_top__DOT__ub__DOT__bw_k;
    __Vdly__eq_top__DOT__ub__DOT__bw_k = 0;
    CData/*7:0*/ __Vdly__eq_top__DOT__ub__DOT__wi;
    __Vdly__eq_top__DOT__ub__DOT__wi = 0;
    SData/*10:0*/ __Vdly__eq_top__DOT__ub__DOT__fb;
    __Vdly__eq_top__DOT__ub__DOT__fb = 0;
    CData/*0:0*/ __Vdly__eq_top__DOT__ub__DOT__fmt_ok;
    __Vdly__eq_top__DOT__ub__DOT__fmt_ok = 0;
    // Body
    __Vdly__eq_top__DOT__ua__DOT__rw_wait = vlSelf->eq_top__DOT__ua__DOT__rw_wait;
    __Vdly__eq_top__DOT__ua__DOT__rq = vlSelf->eq_top__DOT__ua__DOT__rq;
    __Vdly__eq_top__DOT__ua__DOT__ptr = vlSelf->eq_top__DOT__ua__DOT__ptr;
    __Vdly__eq_top__DOT__ua__DOT__rds = vlSelf->eq_top__DOT__ua__DOT__rds;
    __Vdly__eq_top__DOT__ua__DOT__raddr = vlSelf->eq_top__DOT__ua__DOT__raddr;
    __Vdly__eq_top__DOT__ua__DOT__st = vlSelf->eq_top__DOT__ua__DOT__st;
    __Vdly__eq_top__DOT__ua__DOT__busy = vlSelf->eq_top__DOT__ua__DOT__busy;
    __Vdly__eq_top__DOT__ua__DOT__beat = vlSelf->eq_top__DOT__ua__DOT__beat;
    __Vdly__eq_top__DOT__ub__DOT__fmt_ok = vlSelf->eq_top__DOT__ub__DOT__fmt_ok;
    __Vdly__eq_top__DOT__ub__DOT__rv = vlSelf->eq_top__DOT__ub__DOT__rv;
    __Vdly__eq_top__DOT__ub__DOT__rw_wait = vlSelf->eq_top__DOT__ub__DOT__rw_wait;
    __Vdly__eq_top__DOT__ub__DOT__wq = vlSelf->eq_top__DOT__ub__DOT__wq;
    __Vdly__eq_top__DOT__ub__DOT__bw_k = vlSelf->eq_top__DOT__ub__DOT__bw_k;
    __Vdly__eq_top__DOT__ub__DOT__fb = vlSelf->eq_top__DOT__ub__DOT__fb;
    __Vdly__eq_top__DOT__ub__DOT__busy = vlSelf->eq_top__DOT__ub__DOT__busy;
    __Vdly__eq_top__DOT__ub__DOT__rword = vlSelf->eq_top__DOT__ub__DOT__rword;
    __Vdly__eq_top__DOT__ub__DOT__wi = vlSelf->eq_top__DOT__ub__DOT__wi;
    __Vdly__eq_top__DOT__ub__DOT__st = vlSelf->eq_top__DOT__ub__DOT__st;
    vlSelf->a_irq = 0U;
    __Vdly__eq_top__DOT__ua__DOT__rds = 0U;
    if ((8U & (IData)(vlSelf->eq_top__DOT__ua__DOT__st))) {
        __Vdly__eq_top__DOT__ua__DOT__st = 0U;
    } else if ((4U & (IData)(vlSelf->eq_top__DOT__ua__DOT__st))) {
        if ((2U & (IData)(vlSelf->eq_top__DOT__ua__DOT__st))) {
            if ((1U & (IData)(vlSelf->eq_top__DOT__ua__DOT__st))) {
                if (vlSelf->eq_top__DOT__ua__DOT__last) {
                    __Vdly__eq_top__DOT__ua__DOT__st = 0U;
                    __Vdly__eq_top__DOT__ua__DOT__busy = 0U;
                    vlSelf->a_irq = 1U;
                } else {
                    __Vdly__eq_top__DOT__ua__DOT__ptr 
                        = (0x7ffffffU & ((IData)(3U) 
                                         + (vlSelf->eq_top__DOT__ua__DOT__ptr 
                                            + (IData)(vlSelf->eq_top__DOT__ua__DOT__plen))));
                    __Vdly__eq_top__DOT__ua__DOT__raddr 
                        = (0x7ffffffU & ((IData)(3U) 
                                         + (vlSelf->eq_top__DOT__ua__DOT__ptr 
                                            + (IData)(vlSelf->eq_top__DOT__ua__DOT__plen))));
                    __Vdly__eq_top__DOT__ua__DOT__rds = 1U;
                    __Vdly__eq_top__DOT__ua__DOT__st = 1U;
                }
            } else if (vlSelf->a_wr_ready) {
                __Vdly__eq_top__DOT__ua__DOT__beat 
                    = (0x1fU & ((IData)(1U) + (IData)(vlSelf->eq_top__DOT__ua__DOT__beat)));
                if (((0x3fU & ((IData)(1U) + (1U | 
                                              ((IData)(vlSelf->eq_top__DOT__ua__DOT__beat) 
                                               << 1U)))) 
                     >= (IData)(vlSelf->eq_top__DOT__ua__DOT__nwords))) {
                    __Vdly__eq_top__DOT__ua__DOT__st = 7U;
                }
            }
        } else if ((1U & (IData)(vlSelf->eq_top__DOT__ua__DOT__st))) {
            vlSelf->eq_top__DOT__ua__DOT__r_dst = (0xffU 
                                                   & (vlSelf->eq_top__DOT__ua__DOT__hdr 
                                                      >> 0x10U));
            vlSelf->eq_top__DOT__ua__DOT__r_src = (0xffU 
                                                   & (vlSelf->eq_top__DOT__ua__DOT__hdr 
                                                      >> 8U));
            vlSelf->eq_top__DOT__ua__DOT__r_len = 0U;
            __Vdly__eq_top__DOT__ua__DOT__beat = 0U;
            vlSelf->eq_top__DOT__ua__DOT__cond1 = (
                                                   ((IData)(vlSelf->pad_lt) 
                                                    << 0x18U) 
                                                   | (((IData)(vlSelf->pad_rt) 
                                                       << 0x10U) 
                                                      | (0xffffU 
                                                         & (~ (IData)(vlSelf->pad_btn)))));
            vlSelf->eq_top__DOT__ua__DOT__cond2 = (
                                                   ((IData)(vlSelf->pad_j2y) 
                                                    << 0x18U) 
                                                   | (((IData)(vlSelf->pad_j2x) 
                                                       << 0x10U) 
                                                      | (((IData)(vlSelf->pad_jy) 
                                                          << 8U) 
                                                         | (IData)(vlSelf->pad_jx))));
            __Vdly__eq_top__DOT__ua__DOT__st = 6U;
            vlSelf->eq_top__DOT__ua__DOT__r_code = 7U;
            vlSelf->eq_top__DOT__ua__DOT__r_kind = 1U;
            if (vlSelf->eq_top__DOT__ua__DOT__present) {
                if ((1U == (0xffU & vlSelf->eq_top__DOT__ua__DOT__hdr))) {
                    vlSelf->eq_top__DOT__ua__DOT__r_code = 5U;
                    vlSelf->eq_top__DOT__ua__DOT__r_len = 0x1cU;
                    vlSelf->eq_top__DOT__ua__DOT__r_kind = 2U;
                } else if ((1U & (~ ((3U == (0xffU 
                                             & vlSelf->eq_top__DOT__ua__DOT__hdr)) 
                                     || (4U == (0xffU 
                                                & vlSelf->eq_top__DOT__ua__DOT__hdr)))))) {
                    if ((9U == (0xffU & vlSelf->eq_top__DOT__ua__DOT__hdr))) {
                        if ((0x1000000U == vlSelf->eq_top__DOT__ua__DOT__par0)) {
                            vlSelf->eq_top__DOT__ua__DOT__r_code = 8U;
                            vlSelf->eq_top__DOT__ua__DOT__r_len = 3U;
                            vlSelf->eq_top__DOT__ua__DOT__r_kind = 3U;
                        } else {
                            vlSelf->eq_top__DOT__ua__DOT__r_code = 0xfeU;
                        }
                    } else {
                        vlSelf->eq_top__DOT__ua__DOT__r_code = 0xfdU;
                    }
                }
            } else {
                vlSelf->eq_top__DOT__ua__DOT__r_kind = 0U;
            }
        } else if (vlSelf->eq_top__DOT__ua__DOT__rdone) {
            vlSelf->eq_top__DOT__ua__DOT__par0 = vlSelf->eq_top__DOT__ua__DOT__rword;
            __Vdly__eq_top__DOT__ua__DOT__st = 5U;
        }
    } else if ((2U & (IData)(vlSelf->eq_top__DOT__ua__DOT__st))) {
        if ((1U & (IData)(vlSelf->eq_top__DOT__ua__DOT__st))) {
            if (vlSelf->eq_top__DOT__ua__DOT__rdone) {
                vlSelf->eq_top__DOT__ua__DOT__hdr = vlSelf->eq_top__DOT__ua__DOT__rword;
                if ((0U != (IData)(vlSelf->eq_top__DOT__ua__DOT__plen))) {
                    __Vdly__eq_top__DOT__ua__DOT__st = 4U;
                    __Vdly__eq_top__DOT__ua__DOT__raddr 
                        = (0x7ffffffU & ((IData)(3U) 
                                         + vlSelf->eq_top__DOT__ua__DOT__ptr));
                    __Vdly__eq_top__DOT__ua__DOT__rds = 1U;
                } else {
                    vlSelf->eq_top__DOT__ua__DOT__par0 = 0U;
                    __Vdly__eq_top__DOT__ua__DOT__st = 5U;
                }
            }
        } else if (vlSelf->eq_top__DOT__ua__DOT__rdone) {
            vlSelf->eq_top__DOT__ua__DOT__recv = (0x7ffffffU 
                                                  & (vlSelf->eq_top__DOT__ua__DOT__rword 
                                                     >> 2U));
            __Vdly__eq_top__DOT__ua__DOT__st = 3U;
            __Vdly__eq_top__DOT__ua__DOT__raddr = (0x7ffffffU 
                                                   & ((IData)(2U) 
                                                      + vlSelf->eq_top__DOT__ua__DOT__ptr));
            __Vdly__eq_top__DOT__ua__DOT__rds = 1U;
        }
    } else if ((1U & (IData)(vlSelf->eq_top__DOT__ua__DOT__st))) {
        if (vlSelf->eq_top__DOT__ua__DOT__rdone) {
            vlSelf->eq_top__DOT__ua__DOT__plen = (0xffU 
                                                  & vlSelf->eq_top__DOT__ua__DOT__rword);
            vlSelf->eq_top__DOT__ua__DOT__port = (3U 
                                                  & (vlSelf->eq_top__DOT__ua__DOT__rword 
                                                     >> 0x10U));
            vlSelf->eq_top__DOT__ua__DOT__last = (vlSelf->eq_top__DOT__ua__DOT__rword 
                                                  >> 0x1fU);
            if ((0x200U & vlSelf->eq_top__DOT__ua__DOT__rword)) {
                __Vdly__eq_top__DOT__ua__DOT__st = 7U;
                vlSelf->eq_top__DOT__ua__DOT__last = 1U;
            } else {
                __Vdly__eq_top__DOT__ua__DOT__st = 2U;
                __Vdly__eq_top__DOT__ua__DOT__raddr 
                    = (0x7ffffffU & ((IData)(1U) + vlSelf->eq_top__DOT__ua__DOT__ptr));
                __Vdly__eq_top__DOT__ua__DOT__rds = 1U;
            }
        }
    } else if (vlSelf->eq_top__DOT__ua__DOT__start) {
        __Vdly__eq_top__DOT__ua__DOT__st = 1U;
        __Vdly__eq_top__DOT__ua__DOT__ptr = vlSelf->eq_top__DOT__ua__DOT__dma_addr;
        __Vdly__eq_top__DOT__ua__DOT__busy = 1U;
        __Vdly__eq_top__DOT__ua__DOT__raddr = vlSelf->eq_top__DOT__ua__DOT__dma_addr;
        __Vdly__eq_top__DOT__ua__DOT__rds = 1U;
    }
    vlSelf->eq_top__DOT__ub__DOT__rq_rom = vlSelf->eq_top__DOT__ub__DOT__rom
        [vlSelf->eq_top__DOT__ub__DOT__ra];
    vlSelf->eq_top__DOT__ua__DOT__ptr = __Vdly__eq_top__DOT__ua__DOT__ptr;
    if (vlSelf->eq_top__DOT__ua__DOT__abort) {
        __Vdly__eq_top__DOT__ua__DOT__st = 0U;
        __Vdly__eq_top__DOT__ua__DOT__busy = 0U;
    }
    if (vlSelf->eq_top__DOT__ua__DOT__wr) {
        if ((0x20U & (IData)(vlSelf->p_addr))) {
            if ((1U & (~ ((IData)(vlSelf->p_addr) >> 4U)))) {
                if ((1U & (~ ((IData)(vlSelf->p_addr) 
                              >> 3U)))) {
                    if ((1U & (~ ((IData)(vlSelf->p_addr) 
                                  >> 2U)))) {
                        if ((2U & (IData)(vlSelf->p_addr))) {
                            if ((1U & (IData)(vlSelf->p_addr))) {
                                __Vfunc_eq_top__DOT__ub__DOT__merge__16__be 
                                    = vlSelf->p_be;
                                __Vfunc_eq_top__DOT__ub__DOT__merge__16__n 
                                    = vlSelf->p_wdata;
                                __Vfunc_eq_top__DOT__ub__DOT__merge__16__o 
                                    = vlSelf->eq_top__DOT__ub__DOT__prot;
                                __Vfunc_eq_top__DOT__ub__DOT__merge__16__Vfuncout 
                                    = ((((8U & (IData)(__Vfunc_eq_top__DOT__ub__DOT__merge__16__be))
                                          ? (__Vfunc_eq_top__DOT__ub__DOT__merge__16__n 
                                             >> 0x18U)
                                          : (__Vfunc_eq_top__DOT__ub__DOT__merge__16__o 
                                             >> 0x18U)) 
                                        << 0x18U) | 
                                       ((0xff0000U 
                                         & (((4U & (IData)(__Vfunc_eq_top__DOT__ub__DOT__merge__16__be))
                                              ? (__Vfunc_eq_top__DOT__ub__DOT__merge__16__n 
                                                 >> 0x10U)
                                              : (__Vfunc_eq_top__DOT__ub__DOT__merge__16__o 
                                                 >> 0x10U)) 
                                            << 0x10U)) 
                                        | ((0xff00U 
                                            & (((2U 
                                                 & (IData)(__Vfunc_eq_top__DOT__ub__DOT__merge__16__be))
                                                 ? 
                                                (__Vfunc_eq_top__DOT__ub__DOT__merge__16__n 
                                                 >> 8U)
                                                 : 
                                                (__Vfunc_eq_top__DOT__ub__DOT__merge__16__o 
                                                 >> 8U)) 
                                               << 8U)) 
                                           | (0xffU 
                                              & ((1U 
                                                  & (IData)(__Vfunc_eq_top__DOT__ub__DOT__merge__16__be))
                                                  ? __Vfunc_eq_top__DOT__ub__DOT__merge__16__n
                                                  : __Vfunc_eq_top__DOT__ub__DOT__merge__16__o)))));
                                vlSelf->eq_top__DOT__ub__DOT__prot 
                                    = __Vfunc_eq_top__DOT__ub__DOT__merge__16__Vfuncout;
                                __Vfunc_eq_top__DOT__ua__DOT__merge__1__be 
                                    = vlSelf->p_be;
                                __Vfunc_eq_top__DOT__ua__DOT__merge__1__n 
                                    = vlSelf->p_wdata;
                                __Vfunc_eq_top__DOT__ua__DOT__merge__1__o 
                                    = vlSelf->eq_top__DOT__ua__DOT__prot;
                                __Vfunc_eq_top__DOT__ua__DOT__merge__1__Vfuncout 
                                    = ((((8U & (IData)(__Vfunc_eq_top__DOT__ua__DOT__merge__1__be))
                                          ? (__Vfunc_eq_top__DOT__ua__DOT__merge__1__n 
                                             >> 0x18U)
                                          : (__Vfunc_eq_top__DOT__ua__DOT__merge__1__o 
                                             >> 0x18U)) 
                                        << 0x18U) | 
                                       ((0xff0000U 
                                         & (((4U & (IData)(__Vfunc_eq_top__DOT__ua__DOT__merge__1__be))
                                              ? (__Vfunc_eq_top__DOT__ua__DOT__merge__1__n 
                                                 >> 0x10U)
                                              : (__Vfunc_eq_top__DOT__ua__DOT__merge__1__o 
                                                 >> 0x10U)) 
                                            << 0x10U)) 
                                        | ((0xff00U 
                                            & (((2U 
                                                 & (IData)(__Vfunc_eq_top__DOT__ua__DOT__merge__1__be))
                                                 ? 
                                                (__Vfunc_eq_top__DOT__ua__DOT__merge__1__n 
                                                 >> 8U)
                                                 : 
                                                (__Vfunc_eq_top__DOT__ua__DOT__merge__1__o 
                                                 >> 8U)) 
                                               << 8U)) 
                                           | (0xffU 
                                              & ((1U 
                                                  & (IData)(__Vfunc_eq_top__DOT__ua__DOT__merge__1__be))
                                                  ? __Vfunc_eq_top__DOT__ua__DOT__merge__1__n
                                                  : __Vfunc_eq_top__DOT__ua__DOT__merge__1__o)))));
                                vlSelf->eq_top__DOT__ua__DOT__prot 
                                    = __Vfunc_eq_top__DOT__ua__DOT__merge__1__Vfuncout;
                            }
                        }
                        if ((1U & (~ ((IData)(vlSelf->p_addr) 
                                      >> 1U)))) {
                            if ((1U & (~ (IData)(vlSelf->p_addr)))) {
                                __Vfunc_eq_top__DOT__ub__DOT__merge__17__be 
                                    = vlSelf->p_be;
                                __Vfunc_eq_top__DOT__ub__DOT__merge__17__n 
                                    = vlSelf->p_wdata;
                                __Vfunc_eq_top__DOT__ub__DOT__merge__17__o 
                                    = vlSelf->eq_top__DOT__ub__DOT__speed;
                                __Vfunc_eq_top__DOT__ub__DOT__merge__17__Vfuncout 
                                    = ((((8U & (IData)(__Vfunc_eq_top__DOT__ub__DOT__merge__17__be))
                                          ? (__Vfunc_eq_top__DOT__ub__DOT__merge__17__n 
                                             >> 0x18U)
                                          : (__Vfunc_eq_top__DOT__ub__DOT__merge__17__o 
                                             >> 0x18U)) 
                                        << 0x18U) | 
                                       ((0xff0000U 
                                         & (((4U & (IData)(__Vfunc_eq_top__DOT__ub__DOT__merge__17__be))
                                              ? (__Vfunc_eq_top__DOT__ub__DOT__merge__17__n 
                                                 >> 0x10U)
                                              : (__Vfunc_eq_top__DOT__ub__DOT__merge__17__o 
                                                 >> 0x10U)) 
                                            << 0x10U)) 
                                        | ((0xff00U 
                                            & (((2U 
                                                 & (IData)(__Vfunc_eq_top__DOT__ub__DOT__merge__17__be))
                                                 ? 
                                                (__Vfunc_eq_top__DOT__ub__DOT__merge__17__n 
                                                 >> 8U)
                                                 : 
                                                (__Vfunc_eq_top__DOT__ub__DOT__merge__17__o 
                                                 >> 8U)) 
                                               << 8U)) 
                                           | (0xffU 
                                              & ((1U 
                                                  & (IData)(__Vfunc_eq_top__DOT__ub__DOT__merge__17__be))
                                                  ? __Vfunc_eq_top__DOT__ub__DOT__merge__17__n
                                                  : __Vfunc_eq_top__DOT__ub__DOT__merge__17__o)))));
                                vlSelf->eq_top__DOT__ub__DOT__speed 
                                    = __Vfunc_eq_top__DOT__ub__DOT__merge__17__Vfuncout;
                                __Vfunc_eq_top__DOT__ua__DOT__merge__2__be 
                                    = vlSelf->p_be;
                                __Vfunc_eq_top__DOT__ua__DOT__merge__2__n 
                                    = vlSelf->p_wdata;
                                __Vfunc_eq_top__DOT__ua__DOT__merge__2__o 
                                    = vlSelf->eq_top__DOT__ua__DOT__speed;
                                __Vfunc_eq_top__DOT__ua__DOT__merge__2__Vfuncout 
                                    = ((((8U & (IData)(__Vfunc_eq_top__DOT__ua__DOT__merge__2__be))
                                          ? (__Vfunc_eq_top__DOT__ua__DOT__merge__2__n 
                                             >> 0x18U)
                                          : (__Vfunc_eq_top__DOT__ua__DOT__merge__2__o 
                                             >> 0x18U)) 
                                        << 0x18U) | 
                                       ((0xff0000U 
                                         & (((4U & (IData)(__Vfunc_eq_top__DOT__ua__DOT__merge__2__be))
                                              ? (__Vfunc_eq_top__DOT__ua__DOT__merge__2__n 
                                                 >> 0x10U)
                                              : (__Vfunc_eq_top__DOT__ua__DOT__merge__2__o 
                                                 >> 0x10U)) 
                                            << 0x10U)) 
                                        | ((0xff00U 
                                            & (((2U 
                                                 & (IData)(__Vfunc_eq_top__DOT__ua__DOT__merge__2__be))
                                                 ? 
                                                (__Vfunc_eq_top__DOT__ua__DOT__merge__2__n 
                                                 >> 8U)
                                                 : 
                                                (__Vfunc_eq_top__DOT__ua__DOT__merge__2__o 
                                                 >> 8U)) 
                                               << 8U)) 
                                           | (0xffU 
                                              & ((1U 
                                                  & (IData)(__Vfunc_eq_top__DOT__ua__DOT__merge__2__be))
                                                  ? __Vfunc_eq_top__DOT__ua__DOT__merge__2__n
                                                  : __Vfunc_eq_top__DOT__ua__DOT__merge__2__o)))));
                                vlSelf->eq_top__DOT__ua__DOT__speed 
                                    = __Vfunc_eq_top__DOT__ua__DOT__merge__2__Vfuncout;
                            }
                        }
                    }
                }
            }
        }
        if ((1U & (~ ((IData)(vlSelf->p_addr) >> 5U)))) {
            if ((1U & (~ ((IData)(vlSelf->p_addr) >> 4U)))) {
                if ((1U & (~ ((IData)(vlSelf->p_addr) 
                              >> 3U)))) {
                    if ((4U & (IData)(vlSelf->p_addr))) {
                        if ((1U & (~ ((IData)(vlSelf->p_addr) 
                                      >> 1U)))) {
                            if ((1U & (~ (IData)(vlSelf->p_addr)))) {
                                if ((1U & (IData)(vlSelf->p_be))) {
                                    vlSelf->eq_top__DOT__ub__DOT__tsel 
                                        = (1U & vlSelf->p_wdata);
                                    vlSelf->eq_top__DOT__ua__DOT__tsel 
                                        = (1U & vlSelf->p_wdata);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (vlSelf->rst) {
        vlSelf->eq_top__DOT__ub__DOT__prot = 0U;
        vlSelf->eq_top__DOT__ub__DOT__speed = 0U;
        vlSelf->eq_top__DOT__ua__DOT__prot = 0U;
        vlSelf->eq_top__DOT__ua__DOT__speed = 0U;
        vlSelf->eq_top__DOT__ub__DOT__tsel = 0U;
        vlSelf->eq_top__DOT__ua__DOT__tsel = 0U;
        __Vdly__eq_top__DOT__ua__DOT__st = 0U;
        __Vdly__eq_top__DOT__ua__DOT__busy = 0U;
    }
    vlSelf->eq_top__DOT__ua__DOT__st = __Vdly__eq_top__DOT__ua__DOT__st;
    vlSelf->eq_top__DOT__ua__DOT__beat = __Vdly__eq_top__DOT__ua__DOT__beat;
    vlSelf->a_wr_req = (6U == (IData)(vlSelf->eq_top__DOT__ua__DOT__st));
    vlSelf->eq_top__DOT__ua__DOT__present = (IData)(
                                                    ((0U 
                                                      == (IData)(vlSelf->eq_top__DOT__ua__DOT__port)) 
                                                     & (0x2000U 
                                                        == 
                                                        (0xff00U 
                                                         & vlSelf->eq_top__DOT__ua__DOT__hdr))));
    vlSelf->a_wr_addr = (0x1fffffU & ((vlSelf->eq_top__DOT__ua__DOT__recv 
                                       >> 1U) + (IData)(vlSelf->eq_top__DOT__ua__DOT__beat)));
    vlSelf->eq_top__DOT__ua__DOT__nwords = ((0U == (IData)(vlSelf->eq_top__DOT__ua__DOT__r_kind))
                                             ? 1U : 
                                            (0x3fU 
                                             & ((IData)(1U) 
                                                + (0x1fU 
                                                   & (IData)(vlSelf->eq_top__DOT__ua__DOT__r_len)))));
    __Vfunc_eq_top__DOT__ua__DOT__ans_word__3__i = 
        ((IData)(vlSelf->eq_top__DOT__ua__DOT__beat) 
         << 1U);
    {
        if ((0U == (IData)(vlSelf->eq_top__DOT__ua__DOT__r_kind))) {
            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__ans_word__3__Vfuncout = 0xffffffffU;
            goto __Vlabel1;
        }
        if ((0U == __Vfunc_eq_top__DOT__ua__DOT__ans_word__3__i)) {
            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__ans_word__3__Vfuncout 
                = (((IData)(vlSelf->eq_top__DOT__ua__DOT__r_len) 
                    << 0x18U) | (((IData)(vlSelf->eq_top__DOT__ua__DOT__r_src) 
                                  << 0x10U) | (((IData)(vlSelf->eq_top__DOT__ua__DOT__r_dst) 
                                                << 8U) 
                                               | (IData)(vlSelf->eq_top__DOT__ua__DOT__r_code))));
            goto __Vlabel1;
        }
        if ((2U == (IData)(vlSelf->eq_top__DOT__ua__DOT__r_kind))) {
            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_word__4__w 
                = (__Vfunc_eq_top__DOT__ua__DOT__ans_word__3__i 
                   - (IData)(1U));
            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_word__4__Vfuncout 
                = ((([&]() {
                            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__k 
                                = ((IData)(3U) + VL_MULS_III(32, (IData)(4U), vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_word__4__w));
                            {
                                if (VL_GTS_III(32, 4U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__k)) {
                                    vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__Vfuncout 
                                        = ((3U == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__k)
                                            ? 1U : 0U);
                                    goto __Vlabel2;
                                } else if (VL_GTS_III(32, 8U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__k)) {
                                    vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__Vfuncout 
                                        = ((4U == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__k)
                                            ? 0U : 
                                           ((5U == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__k)
                                             ? 0xfU
                                             : ((6U 
                                                 == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__k)
                                                 ? 6U
                                                 : 0xfeU)));
                                    goto __Vlabel2;
                                } else if (VL_GTS_III(32, 0x10U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__k)) {
                                    vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__Vfuncout = 0U;
                                    goto __Vlabel2;
                                } else if ((0x10U == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__k)) {
                                    vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__Vfuncout = 0xffU;
                                    goto __Vlabel2;
                                } else if ((0x11U == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__k)) {
                                    vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__Vfuncout = 0U;
                                    goto __Vlabel2;
                                } else if (VL_GTS_III(32, 0x30U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__k)) {
                                    vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__Vfuncout 
                                        = ((0xefU >= 
                                            (0xffU 
                                             & VL_MULS_III(32, (IData)(8U), 
                                                           ((IData)(0x1dU) 
                                                            - 
                                                            (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__k 
                                                             - (IData)(0x12U))))))
                                            ? (0xffU 
                                               & (((0U 
                                                    == 
                                                    (0x1fU 
                                                     & VL_MULS_III(32, (IData)(8U), 
                                                                   ((IData)(0x1dU) 
                                                                    - 
                                                                    (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__k 
                                                                     - (IData)(0x12U))))))
                                                    ? 0U
                                                    : 
                                                   (Veq_top__ConstPool__CONST_h30489f32_0[
                                                    (((IData)(7U) 
                                                      + 
                                                      (0xffU 
                                                       & VL_MULS_III(32, (IData)(8U), 
                                                                     ((IData)(0x1dU) 
                                                                      - 
                                                                      (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__k 
                                                                       - (IData)(0x12U)))))) 
                                                     >> 5U)] 
                                                    << 
                                                    ((IData)(0x20U) 
                                                     - 
                                                     (0x1fU 
                                                      & VL_MULS_III(32, (IData)(8U), 
                                                                    ((IData)(0x1dU) 
                                                                     - 
                                                                     (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__k 
                                                                      - (IData)(0x12U)))))))) 
                                                  | (Veq_top__ConstPool__CONST_h30489f32_0[
                                                     (7U 
                                                      & (VL_MULS_III(32, (IData)(8U), 
                                                                     ((IData)(0x1dU) 
                                                                      - 
                                                                      (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__k 
                                                                       - (IData)(0x12U)))) 
                                                         >> 5U))] 
                                                     >> 
                                                     (0x1fU 
                                                      & VL_MULS_III(32, (IData)(8U), 
                                                                    ((IData)(0x1dU) 
                                                                     - 
                                                                     (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__k 
                                                                      - (IData)(0x12U))))))))
                                            : 0U);
                                    goto __Vlabel2;
                                } else if (VL_GTS_III(32, 0x6cU, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__k)) {
                                    vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__Vfuncout 
                                        = ((0x1dfU 
                                            >= (0x1ffU 
                                                & VL_MULS_III(32, (IData)(8U), 
                                                              ((IData)(0x3bU) 
                                                               - 
                                                               (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__k 
                                                                - (IData)(0x30U))))))
                                            ? (0xffU 
                                               & (((0U 
                                                    == 
                                                    (0x1fU 
                                                     & VL_MULS_III(32, (IData)(8U), 
                                                                   ((IData)(0x3bU) 
                                                                    - 
                                                                    (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__k 
                                                                     - (IData)(0x30U))))))
                                                    ? 0U
                                                    : 
                                                   (Veq_top__ConstPool__CONST_h78a09862_0[
                                                    (((IData)(7U) 
                                                      + 
                                                      (0x1ffU 
                                                       & VL_MULS_III(32, (IData)(8U), 
                                                                     ((IData)(0x3bU) 
                                                                      - 
                                                                      (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__k 
                                                                       - (IData)(0x30U)))))) 
                                                     >> 5U)] 
                                                    << 
                                                    ((IData)(0x20U) 
                                                     - 
                                                     (0x1fU 
                                                      & VL_MULS_III(32, (IData)(8U), 
                                                                    ((IData)(0x3bU) 
                                                                     - 
                                                                     (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__k 
                                                                      - (IData)(0x30U)))))))) 
                                                  | (Veq_top__ConstPool__CONST_h78a09862_0[
                                                     (0xfU 
                                                      & (VL_MULS_III(32, (IData)(8U), 
                                                                     ((IData)(0x3bU) 
                                                                      - 
                                                                      (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__k 
                                                                       - (IData)(0x30U)))) 
                                                         >> 5U))] 
                                                     >> 
                                                     (0x1fU 
                                                      & VL_MULS_III(32, (IData)(8U), 
                                                                    ((IData)(0x3bU) 
                                                                     - 
                                                                     (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__k 
                                                                      - (IData)(0x30U))))))))
                                            : 0U);
                                    goto __Vlabel2;
                                } else {
                                    vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__Vfuncout 
                                        = ((0x6cU == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__k)
                                            ? 0xaeU
                                            : ((0x6dU 
                                                == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__k)
                                                ? 1U
                                                : (
                                                   (0x6eU 
                                                    == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__k)
                                                    ? 0xf4U
                                                    : 1U)));
                                    goto __Vlabel2;
                                }
                                __Vlabel2: ;
                            }
                        }(), (IData)(vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__5__Vfuncout)) 
                    << 0x18U) | ((([&]() {
                                vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__k 
                                    = ((IData)(2U) 
                                       + VL_MULS_III(32, (IData)(4U), vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_word__4__w));
                                {
                                    if (VL_GTS_III(32, 4U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__k)) {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__Vfuncout 
                                            = ((3U 
                                                == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__k)
                                                ? 1U
                                                : 0U);
                                        goto __Vlabel3;
                                    } else if (VL_GTS_III(32, 8U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__k)) {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__Vfuncout 
                                            = ((4U 
                                                == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__k)
                                                ? 0U
                                                : (
                                                   (5U 
                                                    == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__k)
                                                    ? 0xfU
                                                    : 
                                                   ((6U 
                                                     == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__k)
                                                     ? 6U
                                                     : 0xfeU)));
                                        goto __Vlabel3;
                                    } else if (VL_GTS_III(32, 0x10U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__k)) {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__Vfuncout = 0U;
                                        goto __Vlabel3;
                                    } else if ((0x10U 
                                                == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__k)) {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__Vfuncout = 0xffU;
                                        goto __Vlabel3;
                                    } else if ((0x11U 
                                                == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__k)) {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__Vfuncout = 0U;
                                        goto __Vlabel3;
                                    } else if (VL_GTS_III(32, 0x30U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__k)) {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__Vfuncout 
                                            = ((0xefU 
                                                >= 
                                                (0xffU 
                                                 & VL_MULS_III(32, (IData)(8U), 
                                                               ((IData)(0x1dU) 
                                                                - 
                                                                (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__k 
                                                                 - (IData)(0x12U))))))
                                                ? (0xffU 
                                                   & (((0U 
                                                        == 
                                                        (0x1fU 
                                                         & VL_MULS_III(32, (IData)(8U), 
                                                                       ((IData)(0x1dU) 
                                                                        - 
                                                                        (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__k 
                                                                         - (IData)(0x12U))))))
                                                        ? 0U
                                                        : 
                                                       (Veq_top__ConstPool__CONST_h30489f32_0[
                                                        (((IData)(7U) 
                                                          + 
                                                          (0xffU 
                                                           & VL_MULS_III(32, (IData)(8U), 
                                                                         ((IData)(0x1dU) 
                                                                          - 
                                                                          (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__k 
                                                                           - (IData)(0x12U)))))) 
                                                         >> 5U)] 
                                                        << 
                                                        ((IData)(0x20U) 
                                                         - 
                                                         (0x1fU 
                                                          & VL_MULS_III(32, (IData)(8U), 
                                                                        ((IData)(0x1dU) 
                                                                         - 
                                                                         (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__k 
                                                                          - (IData)(0x12U)))))))) 
                                                      | (Veq_top__ConstPool__CONST_h30489f32_0[
                                                         (7U 
                                                          & (VL_MULS_III(32, (IData)(8U), 
                                                                         ((IData)(0x1dU) 
                                                                          - 
                                                                          (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__k 
                                                                           - (IData)(0x12U)))) 
                                                             >> 5U))] 
                                                         >> 
                                                         (0x1fU 
                                                          & VL_MULS_III(32, (IData)(8U), 
                                                                        ((IData)(0x1dU) 
                                                                         - 
                                                                         (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__k 
                                                                          - (IData)(0x12U))))))))
                                                : 0U);
                                        goto __Vlabel3;
                                    } else if (VL_GTS_III(32, 0x6cU, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__k)) {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__Vfuncout 
                                            = ((0x1dfU 
                                                >= 
                                                (0x1ffU 
                                                 & VL_MULS_III(32, (IData)(8U), 
                                                               ((IData)(0x3bU) 
                                                                - 
                                                                (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__k 
                                                                 - (IData)(0x30U))))))
                                                ? (0xffU 
                                                   & (((0U 
                                                        == 
                                                        (0x1fU 
                                                         & VL_MULS_III(32, (IData)(8U), 
                                                                       ((IData)(0x3bU) 
                                                                        - 
                                                                        (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__k 
                                                                         - (IData)(0x30U))))))
                                                        ? 0U
                                                        : 
                                                       (Veq_top__ConstPool__CONST_h78a09862_0[
                                                        (((IData)(7U) 
                                                          + 
                                                          (0x1ffU 
                                                           & VL_MULS_III(32, (IData)(8U), 
                                                                         ((IData)(0x3bU) 
                                                                          - 
                                                                          (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__k 
                                                                           - (IData)(0x30U)))))) 
                                                         >> 5U)] 
                                                        << 
                                                        ((IData)(0x20U) 
                                                         - 
                                                         (0x1fU 
                                                          & VL_MULS_III(32, (IData)(8U), 
                                                                        ((IData)(0x3bU) 
                                                                         - 
                                                                         (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__k 
                                                                          - (IData)(0x30U)))))))) 
                                                      | (Veq_top__ConstPool__CONST_h78a09862_0[
                                                         (0xfU 
                                                          & (VL_MULS_III(32, (IData)(8U), 
                                                                         ((IData)(0x3bU) 
                                                                          - 
                                                                          (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__k 
                                                                           - (IData)(0x30U)))) 
                                                             >> 5U))] 
                                                         >> 
                                                         (0x1fU 
                                                          & VL_MULS_III(32, (IData)(8U), 
                                                                        ((IData)(0x3bU) 
                                                                         - 
                                                                         (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__k 
                                                                          - (IData)(0x30U))))))))
                                                : 0U);
                                        goto __Vlabel3;
                                    } else {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__Vfuncout 
                                            = ((0x6cU 
                                                == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__k)
                                                ? 0xaeU
                                                : (
                                                   (0x6dU 
                                                    == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__k)
                                                    ? 1U
                                                    : 
                                                   ((0x6eU 
                                                     == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__k)
                                                     ? 0xf4U
                                                     : 1U)));
                                        goto __Vlabel3;
                                    }
                                    __Vlabel3: ;
                                }
                            }(), (IData)(vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__6__Vfuncout)) 
                                  << 0x10U) | ((([&]() {
                                    vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__k 
                                        = ((IData)(1U) 
                                           + VL_MULS_III(32, (IData)(4U), vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_word__4__w));
                                    {
                                        if (VL_GTS_III(32, 4U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__k)) {
                                            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__Vfuncout 
                                                = (
                                                   (3U 
                                                    == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__k)
                                                    ? 1U
                                                    : 0U);
                                            goto __Vlabel4;
                                        } else if (
                                                   VL_GTS_III(32, 8U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__k)) {
                                            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__Vfuncout 
                                                = (
                                                   (4U 
                                                    == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__k)
                                                    ? 0U
                                                    : 
                                                   ((5U 
                                                     == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__k)
                                                     ? 0xfU
                                                     : 
                                                    ((6U 
                                                      == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__k)
                                                      ? 6U
                                                      : 0xfeU)));
                                            goto __Vlabel4;
                                        } else if (
                                                   VL_GTS_III(32, 0x10U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__k)) {
                                            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__Vfuncout = 0U;
                                            goto __Vlabel4;
                                        } else if (
                                                   (0x10U 
                                                    == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__k)) {
                                            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__Vfuncout = 0xffU;
                                            goto __Vlabel4;
                                        } else if (
                                                   (0x11U 
                                                    == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__k)) {
                                            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__Vfuncout = 0U;
                                            goto __Vlabel4;
                                        } else if (
                                                   VL_GTS_III(32, 0x30U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__k)) {
                                            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__Vfuncout 
                                                = (
                                                   (0xefU 
                                                    >= 
                                                    (0xffU 
                                                     & VL_MULS_III(32, (IData)(8U), 
                                                                   ((IData)(0x1dU) 
                                                                    - 
                                                                    (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__k 
                                                                     - (IData)(0x12U))))))
                                                    ? 
                                                   (0xffU 
                                                    & (((0U 
                                                         == 
                                                         (0x1fU 
                                                          & VL_MULS_III(32, (IData)(8U), 
                                                                        ((IData)(0x1dU) 
                                                                         - 
                                                                         (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__k 
                                                                          - (IData)(0x12U))))))
                                                         ? 0U
                                                         : 
                                                        (Veq_top__ConstPool__CONST_h30489f32_0[
                                                         (((IData)(7U) 
                                                           + 
                                                           (0xffU 
                                                            & VL_MULS_III(32, (IData)(8U), 
                                                                          ((IData)(0x1dU) 
                                                                           - 
                                                                           (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__k 
                                                                            - (IData)(0x12U)))))) 
                                                          >> 5U)] 
                                                         << 
                                                         ((IData)(0x20U) 
                                                          - 
                                                          (0x1fU 
                                                           & VL_MULS_III(32, (IData)(8U), 
                                                                         ((IData)(0x1dU) 
                                                                          - 
                                                                          (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__k 
                                                                           - (IData)(0x12U)))))))) 
                                                       | (Veq_top__ConstPool__CONST_h30489f32_0[
                                                          (7U 
                                                           & (VL_MULS_III(32, (IData)(8U), 
                                                                          ((IData)(0x1dU) 
                                                                           - 
                                                                           (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__k 
                                                                            - (IData)(0x12U)))) 
                                                              >> 5U))] 
                                                          >> 
                                                          (0x1fU 
                                                           & VL_MULS_III(32, (IData)(8U), 
                                                                         ((IData)(0x1dU) 
                                                                          - 
                                                                          (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__k 
                                                                           - (IData)(0x12U))))))))
                                                    : 0U);
                                            goto __Vlabel4;
                                        } else if (
                                                   VL_GTS_III(32, 0x6cU, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__k)) {
                                            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__Vfuncout 
                                                = (
                                                   (0x1dfU 
                                                    >= 
                                                    (0x1ffU 
                                                     & VL_MULS_III(32, (IData)(8U), 
                                                                   ((IData)(0x3bU) 
                                                                    - 
                                                                    (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__k 
                                                                     - (IData)(0x30U))))))
                                                    ? 
                                                   (0xffU 
                                                    & (((0U 
                                                         == 
                                                         (0x1fU 
                                                          & VL_MULS_III(32, (IData)(8U), 
                                                                        ((IData)(0x3bU) 
                                                                         - 
                                                                         (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__k 
                                                                          - (IData)(0x30U))))))
                                                         ? 0U
                                                         : 
                                                        (Veq_top__ConstPool__CONST_h78a09862_0[
                                                         (((IData)(7U) 
                                                           + 
                                                           (0x1ffU 
                                                            & VL_MULS_III(32, (IData)(8U), 
                                                                          ((IData)(0x3bU) 
                                                                           - 
                                                                           (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__k 
                                                                            - (IData)(0x30U)))))) 
                                                          >> 5U)] 
                                                         << 
                                                         ((IData)(0x20U) 
                                                          - 
                                                          (0x1fU 
                                                           & VL_MULS_III(32, (IData)(8U), 
                                                                         ((IData)(0x3bU) 
                                                                          - 
                                                                          (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__k 
                                                                           - (IData)(0x30U)))))))) 
                                                       | (Veq_top__ConstPool__CONST_h78a09862_0[
                                                          (0xfU 
                                                           & (VL_MULS_III(32, (IData)(8U), 
                                                                          ((IData)(0x3bU) 
                                                                           - 
                                                                           (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__k 
                                                                            - (IData)(0x30U)))) 
                                                              >> 5U))] 
                                                          >> 
                                                          (0x1fU 
                                                           & VL_MULS_III(32, (IData)(8U), 
                                                                         ((IData)(0x3bU) 
                                                                          - 
                                                                          (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__k 
                                                                           - (IData)(0x30U))))))))
                                                    : 0U);
                                            goto __Vlabel4;
                                        } else {
                                            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__Vfuncout 
                                                = (
                                                   (0x6cU 
                                                    == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__k)
                                                    ? 0xaeU
                                                    : 
                                                   ((0x6dU 
                                                     == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__k)
                                                     ? 1U
                                                     : 
                                                    ((0x6eU 
                                                      == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__k)
                                                      ? 0xf4U
                                                      : 1U)));
                                            goto __Vlabel4;
                                        }
                                        __Vlabel4: ;
                                    }
                                }(), (IData)(vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__7__Vfuncout)) 
                                                << 8U) 
                                               | ([&]() {
                                vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__k 
                                    = VL_MULS_III(32, (IData)(4U), vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_word__4__w);
                                {
                                    if (VL_GTS_III(32, 4U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__k)) {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__Vfuncout 
                                            = ((3U 
                                                == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__k)
                                                ? 1U
                                                : 0U);
                                        goto __Vlabel5;
                                    } else if (VL_GTS_III(32, 8U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__k)) {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__Vfuncout 
                                            = ((4U 
                                                == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__k)
                                                ? 0U
                                                : (
                                                   (5U 
                                                    == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__k)
                                                    ? 0xfU
                                                    : 
                                                   ((6U 
                                                     == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__k)
                                                     ? 6U
                                                     : 0xfeU)));
                                        goto __Vlabel5;
                                    } else if (VL_GTS_III(32, 0x10U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__k)) {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__Vfuncout = 0U;
                                        goto __Vlabel5;
                                    } else if ((0x10U 
                                                == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__k)) {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__Vfuncout = 0xffU;
                                        goto __Vlabel5;
                                    } else if ((0x11U 
                                                == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__k)) {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__Vfuncout = 0U;
                                        goto __Vlabel5;
                                    } else if (VL_GTS_III(32, 0x30U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__k)) {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__Vfuncout 
                                            = ((0xefU 
                                                >= 
                                                (0xffU 
                                                 & VL_MULS_III(32, (IData)(8U), 
                                                               ((IData)(0x1dU) 
                                                                - 
                                                                (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__k 
                                                                 - (IData)(0x12U))))))
                                                ? (0xffU 
                                                   & (((0U 
                                                        == 
                                                        (0x1fU 
                                                         & VL_MULS_III(32, (IData)(8U), 
                                                                       ((IData)(0x1dU) 
                                                                        - 
                                                                        (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__k 
                                                                         - (IData)(0x12U))))))
                                                        ? 0U
                                                        : 
                                                       (Veq_top__ConstPool__CONST_h30489f32_0[
                                                        (((IData)(7U) 
                                                          + 
                                                          (0xffU 
                                                           & VL_MULS_III(32, (IData)(8U), 
                                                                         ((IData)(0x1dU) 
                                                                          - 
                                                                          (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__k 
                                                                           - (IData)(0x12U)))))) 
                                                         >> 5U)] 
                                                        << 
                                                        ((IData)(0x20U) 
                                                         - 
                                                         (0x1fU 
                                                          & VL_MULS_III(32, (IData)(8U), 
                                                                        ((IData)(0x1dU) 
                                                                         - 
                                                                         (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__k 
                                                                          - (IData)(0x12U)))))))) 
                                                      | (Veq_top__ConstPool__CONST_h30489f32_0[
                                                         (7U 
                                                          & (VL_MULS_III(32, (IData)(8U), 
                                                                         ((IData)(0x1dU) 
                                                                          - 
                                                                          (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__k 
                                                                           - (IData)(0x12U)))) 
                                                             >> 5U))] 
                                                         >> 
                                                         (0x1fU 
                                                          & VL_MULS_III(32, (IData)(8U), 
                                                                        ((IData)(0x1dU) 
                                                                         - 
                                                                         (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__k 
                                                                          - (IData)(0x12U))))))))
                                                : 0U);
                                        goto __Vlabel5;
                                    } else if (VL_GTS_III(32, 0x6cU, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__k)) {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__Vfuncout 
                                            = ((0x1dfU 
                                                >= 
                                                (0x1ffU 
                                                 & VL_MULS_III(32, (IData)(8U), 
                                                               ((IData)(0x3bU) 
                                                                - 
                                                                (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__k 
                                                                 - (IData)(0x30U))))))
                                                ? (0xffU 
                                                   & (((0U 
                                                        == 
                                                        (0x1fU 
                                                         & VL_MULS_III(32, (IData)(8U), 
                                                                       ((IData)(0x3bU) 
                                                                        - 
                                                                        (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__k 
                                                                         - (IData)(0x30U))))))
                                                        ? 0U
                                                        : 
                                                       (Veq_top__ConstPool__CONST_h78a09862_0[
                                                        (((IData)(7U) 
                                                          + 
                                                          (0x1ffU 
                                                           & VL_MULS_III(32, (IData)(8U), 
                                                                         ((IData)(0x3bU) 
                                                                          - 
                                                                          (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__k 
                                                                           - (IData)(0x30U)))))) 
                                                         >> 5U)] 
                                                        << 
                                                        ((IData)(0x20U) 
                                                         - 
                                                         (0x1fU 
                                                          & VL_MULS_III(32, (IData)(8U), 
                                                                        ((IData)(0x3bU) 
                                                                         - 
                                                                         (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__k 
                                                                          - (IData)(0x30U)))))))) 
                                                      | (Veq_top__ConstPool__CONST_h78a09862_0[
                                                         (0xfU 
                                                          & (VL_MULS_III(32, (IData)(8U), 
                                                                         ((IData)(0x3bU) 
                                                                          - 
                                                                          (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__k 
                                                                           - (IData)(0x30U)))) 
                                                             >> 5U))] 
                                                         >> 
                                                         (0x1fU 
                                                          & VL_MULS_III(32, (IData)(8U), 
                                                                        ((IData)(0x3bU) 
                                                                         - 
                                                                         (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__k 
                                                                          - (IData)(0x30U))))))))
                                                : 0U);
                                        goto __Vlabel5;
                                    } else {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__Vfuncout 
                                            = ((0x6cU 
                                                == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__k)
                                                ? 0xaeU
                                                : (
                                                   (0x6dU 
                                                    == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__k)
                                                    ? 1U
                                                    : 
                                                   ((0x6eU 
                                                     == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__k)
                                                     ? 0xf4U
                                                     : 1U)));
                                        goto __Vlabel5;
                                    }
                                    __Vlabel5: ;
                                }
                            }(), (IData)(vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__8__Vfuncout)))));
            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__ans_word__3__Vfuncout 
                = vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_word__4__Vfuncout;
            goto __Vlabel1;
        }
        if ((1U == __Vfunc_eq_top__DOT__ua__DOT__ans_word__3__i)) {
            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__ans_word__3__Vfuncout = 0x1000000U;
            goto __Vlabel1;
        }
        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__ans_word__3__Vfuncout 
            = ((2U == __Vfunc_eq_top__DOT__ua__DOT__ans_word__3__i)
                ? vlSelf->eq_top__DOT__ua__DOT__cond1
                : vlSelf->eq_top__DOT__ua__DOT__cond2);
        __Vlabel1: ;
    }
    eq_top__DOT__ua__DOT__w_lo = vlSelf->__Vfunc_eq_top__DOT__ua__DOT__ans_word__3__Vfuncout;
    __Vfunc_eq_top__DOT__ua__DOT__ans_word__9__i = 
        (1U | ((IData)(vlSelf->eq_top__DOT__ua__DOT__beat) 
               << 1U));
    {
        if ((0U == (IData)(vlSelf->eq_top__DOT__ua__DOT__r_kind))) {
            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__ans_word__9__Vfuncout = 0xffffffffU;
            goto __Vlabel6;
        }
        if ((0U == __Vfunc_eq_top__DOT__ua__DOT__ans_word__9__i)) {
            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__ans_word__9__Vfuncout 
                = (((IData)(vlSelf->eq_top__DOT__ua__DOT__r_len) 
                    << 0x18U) | (((IData)(vlSelf->eq_top__DOT__ua__DOT__r_src) 
                                  << 0x10U) | (((IData)(vlSelf->eq_top__DOT__ua__DOT__r_dst) 
                                                << 8U) 
                                               | (IData)(vlSelf->eq_top__DOT__ua__DOT__r_code))));
            goto __Vlabel6;
        }
        if ((2U == (IData)(vlSelf->eq_top__DOT__ua__DOT__r_kind))) {
            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_word__10__w 
                = (__Vfunc_eq_top__DOT__ua__DOT__ans_word__9__i 
                   - (IData)(1U));
            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_word__10__Vfuncout 
                = ((([&]() {
                            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__k 
                                = ((IData)(3U) + VL_MULS_III(32, (IData)(4U), vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_word__10__w));
                            {
                                if (VL_GTS_III(32, 4U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__k)) {
                                    vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__Vfuncout 
                                        = ((3U == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__k)
                                            ? 1U : 0U);
                                    goto __Vlabel7;
                                } else if (VL_GTS_III(32, 8U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__k)) {
                                    vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__Vfuncout 
                                        = ((4U == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__k)
                                            ? 0U : 
                                           ((5U == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__k)
                                             ? 0xfU
                                             : ((6U 
                                                 == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__k)
                                                 ? 6U
                                                 : 0xfeU)));
                                    goto __Vlabel7;
                                } else if (VL_GTS_III(32, 0x10U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__k)) {
                                    vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__Vfuncout = 0U;
                                    goto __Vlabel7;
                                } else if ((0x10U == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__k)) {
                                    vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__Vfuncout = 0xffU;
                                    goto __Vlabel7;
                                } else if ((0x11U == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__k)) {
                                    vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__Vfuncout = 0U;
                                    goto __Vlabel7;
                                } else if (VL_GTS_III(32, 0x30U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__k)) {
                                    vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__Vfuncout 
                                        = ((0xefU >= 
                                            (0xffU 
                                             & VL_MULS_III(32, (IData)(8U), 
                                                           ((IData)(0x1dU) 
                                                            - 
                                                            (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__k 
                                                             - (IData)(0x12U))))))
                                            ? (0xffU 
                                               & (((0U 
                                                    == 
                                                    (0x1fU 
                                                     & VL_MULS_III(32, (IData)(8U), 
                                                                   ((IData)(0x1dU) 
                                                                    - 
                                                                    (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__k 
                                                                     - (IData)(0x12U))))))
                                                    ? 0U
                                                    : 
                                                   (Veq_top__ConstPool__CONST_h30489f32_0[
                                                    (((IData)(7U) 
                                                      + 
                                                      (0xffU 
                                                       & VL_MULS_III(32, (IData)(8U), 
                                                                     ((IData)(0x1dU) 
                                                                      - 
                                                                      (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__k 
                                                                       - (IData)(0x12U)))))) 
                                                     >> 5U)] 
                                                    << 
                                                    ((IData)(0x20U) 
                                                     - 
                                                     (0x1fU 
                                                      & VL_MULS_III(32, (IData)(8U), 
                                                                    ((IData)(0x1dU) 
                                                                     - 
                                                                     (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__k 
                                                                      - (IData)(0x12U)))))))) 
                                                  | (Veq_top__ConstPool__CONST_h30489f32_0[
                                                     (7U 
                                                      & (VL_MULS_III(32, (IData)(8U), 
                                                                     ((IData)(0x1dU) 
                                                                      - 
                                                                      (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__k 
                                                                       - (IData)(0x12U)))) 
                                                         >> 5U))] 
                                                     >> 
                                                     (0x1fU 
                                                      & VL_MULS_III(32, (IData)(8U), 
                                                                    ((IData)(0x1dU) 
                                                                     - 
                                                                     (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__k 
                                                                      - (IData)(0x12U))))))))
                                            : 0U);
                                    goto __Vlabel7;
                                } else if (VL_GTS_III(32, 0x6cU, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__k)) {
                                    vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__Vfuncout 
                                        = ((0x1dfU 
                                            >= (0x1ffU 
                                                & VL_MULS_III(32, (IData)(8U), 
                                                              ((IData)(0x3bU) 
                                                               - 
                                                               (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__k 
                                                                - (IData)(0x30U))))))
                                            ? (0xffU 
                                               & (((0U 
                                                    == 
                                                    (0x1fU 
                                                     & VL_MULS_III(32, (IData)(8U), 
                                                                   ((IData)(0x3bU) 
                                                                    - 
                                                                    (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__k 
                                                                     - (IData)(0x30U))))))
                                                    ? 0U
                                                    : 
                                                   (Veq_top__ConstPool__CONST_h78a09862_0[
                                                    (((IData)(7U) 
                                                      + 
                                                      (0x1ffU 
                                                       & VL_MULS_III(32, (IData)(8U), 
                                                                     ((IData)(0x3bU) 
                                                                      - 
                                                                      (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__k 
                                                                       - (IData)(0x30U)))))) 
                                                     >> 5U)] 
                                                    << 
                                                    ((IData)(0x20U) 
                                                     - 
                                                     (0x1fU 
                                                      & VL_MULS_III(32, (IData)(8U), 
                                                                    ((IData)(0x3bU) 
                                                                     - 
                                                                     (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__k 
                                                                      - (IData)(0x30U)))))))) 
                                                  | (Veq_top__ConstPool__CONST_h78a09862_0[
                                                     (0xfU 
                                                      & (VL_MULS_III(32, (IData)(8U), 
                                                                     ((IData)(0x3bU) 
                                                                      - 
                                                                      (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__k 
                                                                       - (IData)(0x30U)))) 
                                                         >> 5U))] 
                                                     >> 
                                                     (0x1fU 
                                                      & VL_MULS_III(32, (IData)(8U), 
                                                                    ((IData)(0x3bU) 
                                                                     - 
                                                                     (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__k 
                                                                      - (IData)(0x30U))))))))
                                            : 0U);
                                    goto __Vlabel7;
                                } else {
                                    vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__Vfuncout 
                                        = ((0x6cU == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__k)
                                            ? 0xaeU
                                            : ((0x6dU 
                                                == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__k)
                                                ? 1U
                                                : (
                                                   (0x6eU 
                                                    == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__k)
                                                    ? 0xf4U
                                                    : 1U)));
                                    goto __Vlabel7;
                                }
                                __Vlabel7: ;
                            }
                        }(), (IData)(vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__11__Vfuncout)) 
                    << 0x18U) | ((([&]() {
                                vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__k 
                                    = ((IData)(2U) 
                                       + VL_MULS_III(32, (IData)(4U), vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_word__10__w));
                                {
                                    if (VL_GTS_III(32, 4U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__k)) {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__Vfuncout 
                                            = ((3U 
                                                == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__k)
                                                ? 1U
                                                : 0U);
                                        goto __Vlabel8;
                                    } else if (VL_GTS_III(32, 8U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__k)) {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__Vfuncout 
                                            = ((4U 
                                                == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__k)
                                                ? 0U
                                                : (
                                                   (5U 
                                                    == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__k)
                                                    ? 0xfU
                                                    : 
                                                   ((6U 
                                                     == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__k)
                                                     ? 6U
                                                     : 0xfeU)));
                                        goto __Vlabel8;
                                    } else if (VL_GTS_III(32, 0x10U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__k)) {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__Vfuncout = 0U;
                                        goto __Vlabel8;
                                    } else if ((0x10U 
                                                == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__k)) {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__Vfuncout = 0xffU;
                                        goto __Vlabel8;
                                    } else if ((0x11U 
                                                == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__k)) {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__Vfuncout = 0U;
                                        goto __Vlabel8;
                                    } else if (VL_GTS_III(32, 0x30U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__k)) {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__Vfuncout 
                                            = ((0xefU 
                                                >= 
                                                (0xffU 
                                                 & VL_MULS_III(32, (IData)(8U), 
                                                               ((IData)(0x1dU) 
                                                                - 
                                                                (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__k 
                                                                 - (IData)(0x12U))))))
                                                ? (0xffU 
                                                   & (((0U 
                                                        == 
                                                        (0x1fU 
                                                         & VL_MULS_III(32, (IData)(8U), 
                                                                       ((IData)(0x1dU) 
                                                                        - 
                                                                        (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__k 
                                                                         - (IData)(0x12U))))))
                                                        ? 0U
                                                        : 
                                                       (Veq_top__ConstPool__CONST_h30489f32_0[
                                                        (((IData)(7U) 
                                                          + 
                                                          (0xffU 
                                                           & VL_MULS_III(32, (IData)(8U), 
                                                                         ((IData)(0x1dU) 
                                                                          - 
                                                                          (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__k 
                                                                           - (IData)(0x12U)))))) 
                                                         >> 5U)] 
                                                        << 
                                                        ((IData)(0x20U) 
                                                         - 
                                                         (0x1fU 
                                                          & VL_MULS_III(32, (IData)(8U), 
                                                                        ((IData)(0x1dU) 
                                                                         - 
                                                                         (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__k 
                                                                          - (IData)(0x12U)))))))) 
                                                      | (Veq_top__ConstPool__CONST_h30489f32_0[
                                                         (7U 
                                                          & (VL_MULS_III(32, (IData)(8U), 
                                                                         ((IData)(0x1dU) 
                                                                          - 
                                                                          (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__k 
                                                                           - (IData)(0x12U)))) 
                                                             >> 5U))] 
                                                         >> 
                                                         (0x1fU 
                                                          & VL_MULS_III(32, (IData)(8U), 
                                                                        ((IData)(0x1dU) 
                                                                         - 
                                                                         (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__k 
                                                                          - (IData)(0x12U))))))))
                                                : 0U);
                                        goto __Vlabel8;
                                    } else if (VL_GTS_III(32, 0x6cU, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__k)) {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__Vfuncout 
                                            = ((0x1dfU 
                                                >= 
                                                (0x1ffU 
                                                 & VL_MULS_III(32, (IData)(8U), 
                                                               ((IData)(0x3bU) 
                                                                - 
                                                                (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__k 
                                                                 - (IData)(0x30U))))))
                                                ? (0xffU 
                                                   & (((0U 
                                                        == 
                                                        (0x1fU 
                                                         & VL_MULS_III(32, (IData)(8U), 
                                                                       ((IData)(0x3bU) 
                                                                        - 
                                                                        (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__k 
                                                                         - (IData)(0x30U))))))
                                                        ? 0U
                                                        : 
                                                       (Veq_top__ConstPool__CONST_h78a09862_0[
                                                        (((IData)(7U) 
                                                          + 
                                                          (0x1ffU 
                                                           & VL_MULS_III(32, (IData)(8U), 
                                                                         ((IData)(0x3bU) 
                                                                          - 
                                                                          (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__k 
                                                                           - (IData)(0x30U)))))) 
                                                         >> 5U)] 
                                                        << 
                                                        ((IData)(0x20U) 
                                                         - 
                                                         (0x1fU 
                                                          & VL_MULS_III(32, (IData)(8U), 
                                                                        ((IData)(0x3bU) 
                                                                         - 
                                                                         (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__k 
                                                                          - (IData)(0x30U)))))))) 
                                                      | (Veq_top__ConstPool__CONST_h78a09862_0[
                                                         (0xfU 
                                                          & (VL_MULS_III(32, (IData)(8U), 
                                                                         ((IData)(0x3bU) 
                                                                          - 
                                                                          (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__k 
                                                                           - (IData)(0x30U)))) 
                                                             >> 5U))] 
                                                         >> 
                                                         (0x1fU 
                                                          & VL_MULS_III(32, (IData)(8U), 
                                                                        ((IData)(0x3bU) 
                                                                         - 
                                                                         (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__k 
                                                                          - (IData)(0x30U))))))))
                                                : 0U);
                                        goto __Vlabel8;
                                    } else {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__Vfuncout 
                                            = ((0x6cU 
                                                == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__k)
                                                ? 0xaeU
                                                : (
                                                   (0x6dU 
                                                    == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__k)
                                                    ? 1U
                                                    : 
                                                   ((0x6eU 
                                                     == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__k)
                                                     ? 0xf4U
                                                     : 1U)));
                                        goto __Vlabel8;
                                    }
                                    __Vlabel8: ;
                                }
                            }(), (IData)(vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__12__Vfuncout)) 
                                  << 0x10U) | ((([&]() {
                                    vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__k 
                                        = ((IData)(1U) 
                                           + VL_MULS_III(32, (IData)(4U), vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_word__10__w));
                                    {
                                        if (VL_GTS_III(32, 4U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__k)) {
                                            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__Vfuncout 
                                                = (
                                                   (3U 
                                                    == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__k)
                                                    ? 1U
                                                    : 0U);
                                            goto __Vlabel9;
                                        } else if (
                                                   VL_GTS_III(32, 8U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__k)) {
                                            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__Vfuncout 
                                                = (
                                                   (4U 
                                                    == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__k)
                                                    ? 0U
                                                    : 
                                                   ((5U 
                                                     == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__k)
                                                     ? 0xfU
                                                     : 
                                                    ((6U 
                                                      == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__k)
                                                      ? 6U
                                                      : 0xfeU)));
                                            goto __Vlabel9;
                                        } else if (
                                                   VL_GTS_III(32, 0x10U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__k)) {
                                            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__Vfuncout = 0U;
                                            goto __Vlabel9;
                                        } else if (
                                                   (0x10U 
                                                    == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__k)) {
                                            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__Vfuncout = 0xffU;
                                            goto __Vlabel9;
                                        } else if (
                                                   (0x11U 
                                                    == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__k)) {
                                            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__Vfuncout = 0U;
                                            goto __Vlabel9;
                                        } else if (
                                                   VL_GTS_III(32, 0x30U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__k)) {
                                            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__Vfuncout 
                                                = (
                                                   (0xefU 
                                                    >= 
                                                    (0xffU 
                                                     & VL_MULS_III(32, (IData)(8U), 
                                                                   ((IData)(0x1dU) 
                                                                    - 
                                                                    (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__k 
                                                                     - (IData)(0x12U))))))
                                                    ? 
                                                   (0xffU 
                                                    & (((0U 
                                                         == 
                                                         (0x1fU 
                                                          & VL_MULS_III(32, (IData)(8U), 
                                                                        ((IData)(0x1dU) 
                                                                         - 
                                                                         (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__k 
                                                                          - (IData)(0x12U))))))
                                                         ? 0U
                                                         : 
                                                        (Veq_top__ConstPool__CONST_h30489f32_0[
                                                         (((IData)(7U) 
                                                           + 
                                                           (0xffU 
                                                            & VL_MULS_III(32, (IData)(8U), 
                                                                          ((IData)(0x1dU) 
                                                                           - 
                                                                           (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__k 
                                                                            - (IData)(0x12U)))))) 
                                                          >> 5U)] 
                                                         << 
                                                         ((IData)(0x20U) 
                                                          - 
                                                          (0x1fU 
                                                           & VL_MULS_III(32, (IData)(8U), 
                                                                         ((IData)(0x1dU) 
                                                                          - 
                                                                          (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__k 
                                                                           - (IData)(0x12U)))))))) 
                                                       | (Veq_top__ConstPool__CONST_h30489f32_0[
                                                          (7U 
                                                           & (VL_MULS_III(32, (IData)(8U), 
                                                                          ((IData)(0x1dU) 
                                                                           - 
                                                                           (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__k 
                                                                            - (IData)(0x12U)))) 
                                                              >> 5U))] 
                                                          >> 
                                                          (0x1fU 
                                                           & VL_MULS_III(32, (IData)(8U), 
                                                                         ((IData)(0x1dU) 
                                                                          - 
                                                                          (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__k 
                                                                           - (IData)(0x12U))))))))
                                                    : 0U);
                                            goto __Vlabel9;
                                        } else if (
                                                   VL_GTS_III(32, 0x6cU, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__k)) {
                                            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__Vfuncout 
                                                = (
                                                   (0x1dfU 
                                                    >= 
                                                    (0x1ffU 
                                                     & VL_MULS_III(32, (IData)(8U), 
                                                                   ((IData)(0x3bU) 
                                                                    - 
                                                                    (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__k 
                                                                     - (IData)(0x30U))))))
                                                    ? 
                                                   (0xffU 
                                                    & (((0U 
                                                         == 
                                                         (0x1fU 
                                                          & VL_MULS_III(32, (IData)(8U), 
                                                                        ((IData)(0x3bU) 
                                                                         - 
                                                                         (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__k 
                                                                          - (IData)(0x30U))))))
                                                         ? 0U
                                                         : 
                                                        (Veq_top__ConstPool__CONST_h78a09862_0[
                                                         (((IData)(7U) 
                                                           + 
                                                           (0x1ffU 
                                                            & VL_MULS_III(32, (IData)(8U), 
                                                                          ((IData)(0x3bU) 
                                                                           - 
                                                                           (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__k 
                                                                            - (IData)(0x30U)))))) 
                                                          >> 5U)] 
                                                         << 
                                                         ((IData)(0x20U) 
                                                          - 
                                                          (0x1fU 
                                                           & VL_MULS_III(32, (IData)(8U), 
                                                                         ((IData)(0x3bU) 
                                                                          - 
                                                                          (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__k 
                                                                           - (IData)(0x30U)))))))) 
                                                       | (Veq_top__ConstPool__CONST_h78a09862_0[
                                                          (0xfU 
                                                           & (VL_MULS_III(32, (IData)(8U), 
                                                                          ((IData)(0x3bU) 
                                                                           - 
                                                                           (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__k 
                                                                            - (IData)(0x30U)))) 
                                                              >> 5U))] 
                                                          >> 
                                                          (0x1fU 
                                                           & VL_MULS_III(32, (IData)(8U), 
                                                                         ((IData)(0x3bU) 
                                                                          - 
                                                                          (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__k 
                                                                           - (IData)(0x30U))))))))
                                                    : 0U);
                                            goto __Vlabel9;
                                        } else {
                                            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__Vfuncout 
                                                = (
                                                   (0x6cU 
                                                    == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__k)
                                                    ? 0xaeU
                                                    : 
                                                   ((0x6dU 
                                                     == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__k)
                                                     ? 1U
                                                     : 
                                                    ((0x6eU 
                                                      == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__k)
                                                      ? 0xf4U
                                                      : 1U)));
                                            goto __Vlabel9;
                                        }
                                        __Vlabel9: ;
                                    }
                                }(), (IData)(vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__13__Vfuncout)) 
                                                << 8U) 
                                               | ([&]() {
                                vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__k 
                                    = VL_MULS_III(32, (IData)(4U), vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_word__10__w);
                                {
                                    if (VL_GTS_III(32, 4U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__k)) {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__Vfuncout 
                                            = ((3U 
                                                == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__k)
                                                ? 1U
                                                : 0U);
                                        goto __Vlabel10;
                                    } else if (VL_GTS_III(32, 8U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__k)) {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__Vfuncout 
                                            = ((4U 
                                                == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__k)
                                                ? 0U
                                                : (
                                                   (5U 
                                                    == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__k)
                                                    ? 0xfU
                                                    : 
                                                   ((6U 
                                                     == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__k)
                                                     ? 6U
                                                     : 0xfeU)));
                                        goto __Vlabel10;
                                    } else if (VL_GTS_III(32, 0x10U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__k)) {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__Vfuncout = 0U;
                                        goto __Vlabel10;
                                    } else if ((0x10U 
                                                == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__k)) {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__Vfuncout = 0xffU;
                                        goto __Vlabel10;
                                    } else if ((0x11U 
                                                == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__k)) {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__Vfuncout = 0U;
                                        goto __Vlabel10;
                                    } else if (VL_GTS_III(32, 0x30U, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__k)) {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__Vfuncout 
                                            = ((0xefU 
                                                >= 
                                                (0xffU 
                                                 & VL_MULS_III(32, (IData)(8U), 
                                                               ((IData)(0x1dU) 
                                                                - 
                                                                (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__k 
                                                                 - (IData)(0x12U))))))
                                                ? (0xffU 
                                                   & (((0U 
                                                        == 
                                                        (0x1fU 
                                                         & VL_MULS_III(32, (IData)(8U), 
                                                                       ((IData)(0x1dU) 
                                                                        - 
                                                                        (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__k 
                                                                         - (IData)(0x12U))))))
                                                        ? 0U
                                                        : 
                                                       (Veq_top__ConstPool__CONST_h30489f32_0[
                                                        (((IData)(7U) 
                                                          + 
                                                          (0xffU 
                                                           & VL_MULS_III(32, (IData)(8U), 
                                                                         ((IData)(0x1dU) 
                                                                          - 
                                                                          (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__k 
                                                                           - (IData)(0x12U)))))) 
                                                         >> 5U)] 
                                                        << 
                                                        ((IData)(0x20U) 
                                                         - 
                                                         (0x1fU 
                                                          & VL_MULS_III(32, (IData)(8U), 
                                                                        ((IData)(0x1dU) 
                                                                         - 
                                                                         (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__k 
                                                                          - (IData)(0x12U)))))))) 
                                                      | (Veq_top__ConstPool__CONST_h30489f32_0[
                                                         (7U 
                                                          & (VL_MULS_III(32, (IData)(8U), 
                                                                         ((IData)(0x1dU) 
                                                                          - 
                                                                          (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__k 
                                                                           - (IData)(0x12U)))) 
                                                             >> 5U))] 
                                                         >> 
                                                         (0x1fU 
                                                          & VL_MULS_III(32, (IData)(8U), 
                                                                        ((IData)(0x1dU) 
                                                                         - 
                                                                         (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__k 
                                                                          - (IData)(0x12U))))))))
                                                : 0U);
                                        goto __Vlabel10;
                                    } else if (VL_GTS_III(32, 0x6cU, vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__k)) {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__Vfuncout 
                                            = ((0x1dfU 
                                                >= 
                                                (0x1ffU 
                                                 & VL_MULS_III(32, (IData)(8U), 
                                                               ((IData)(0x3bU) 
                                                                - 
                                                                (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__k 
                                                                 - (IData)(0x30U))))))
                                                ? (0xffU 
                                                   & (((0U 
                                                        == 
                                                        (0x1fU 
                                                         & VL_MULS_III(32, (IData)(8U), 
                                                                       ((IData)(0x3bU) 
                                                                        - 
                                                                        (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__k 
                                                                         - (IData)(0x30U))))))
                                                        ? 0U
                                                        : 
                                                       (Veq_top__ConstPool__CONST_h78a09862_0[
                                                        (((IData)(7U) 
                                                          + 
                                                          (0x1ffU 
                                                           & VL_MULS_III(32, (IData)(8U), 
                                                                         ((IData)(0x3bU) 
                                                                          - 
                                                                          (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__k 
                                                                           - (IData)(0x30U)))))) 
                                                         >> 5U)] 
                                                        << 
                                                        ((IData)(0x20U) 
                                                         - 
                                                         (0x1fU 
                                                          & VL_MULS_III(32, (IData)(8U), 
                                                                        ((IData)(0x3bU) 
                                                                         - 
                                                                         (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__k 
                                                                          - (IData)(0x30U)))))))) 
                                                      | (Veq_top__ConstPool__CONST_h78a09862_0[
                                                         (0xfU 
                                                          & (VL_MULS_III(32, (IData)(8U), 
                                                                         ((IData)(0x3bU) 
                                                                          - 
                                                                          (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__k 
                                                                           - (IData)(0x30U)))) 
                                                             >> 5U))] 
                                                         >> 
                                                         (0x1fU 
                                                          & VL_MULS_III(32, (IData)(8U), 
                                                                        ((IData)(0x3bU) 
                                                                         - 
                                                                         (vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__k 
                                                                          - (IData)(0x30U))))))))
                                                : 0U);
                                        goto __Vlabel10;
                                    } else {
                                        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__Vfuncout 
                                            = ((0x6cU 
                                                == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__k)
                                                ? 0xaeU
                                                : (
                                                   (0x6dU 
                                                    == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__k)
                                                    ? 1U
                                                    : 
                                                   ((0x6eU 
                                                     == vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__k)
                                                     ? 0xf4U
                                                     : 1U)));
                                        goto __Vlabel10;
                                    }
                                    __Vlabel10: ;
                                }
                            }(), (IData)(vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_byte__14__Vfuncout)))));
            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__ans_word__9__Vfuncout 
                = vlSelf->__Vfunc_eq_top__DOT__ua__DOT__di_word__10__Vfuncout;
            goto __Vlabel6;
        }
        if ((1U == __Vfunc_eq_top__DOT__ua__DOT__ans_word__9__i)) {
            vlSelf->__Vfunc_eq_top__DOT__ua__DOT__ans_word__9__Vfuncout = 0x1000000U;
            goto __Vlabel6;
        }
        vlSelf->__Vfunc_eq_top__DOT__ua__DOT__ans_word__9__Vfuncout 
            = ((2U == __Vfunc_eq_top__DOT__ua__DOT__ans_word__9__i)
                ? vlSelf->eq_top__DOT__ua__DOT__cond1
                : vlSelf->eq_top__DOT__ua__DOT__cond2);
        __Vlabel6: ;
    }
    eq_top__DOT__ua__DOT__w_hi = vlSelf->__Vfunc_eq_top__DOT__ua__DOT__ans_word__9__Vfuncout;
    vlSelf->eq_top__DOT__ua__DOT__rdone = 0U;
    if (vlSelf->eq_top__DOT__ua__DOT__rds) {
        __Vdly__eq_top__DOT__ua__DOT__rq = 1U;
    }
    if (vlSelf->eq_top__DOT__ua__DOT__abort) {
        __Vdly__eq_top__DOT__ua__DOT__rq = 0U;
    }
    if (((IData)(vlSelf->eq_top__DOT__ua__DOT__rq) 
         & (IData)(vlSelf->a_rd_ready))) {
        __Vdly__eq_top__DOT__ua__DOT__rq = 0U;
        __Vdly__eq_top__DOT__ua__DOT__rw_wait = 1U;
    }
    if (((IData)(vlSelf->eq_top__DOT__ua__DOT__rw_wait) 
         & (IData)(vlSelf->a_rd_valid))) {
        __Vdly__eq_top__DOT__ua__DOT__rw_wait = 0U;
        vlSelf->eq_top__DOT__ua__DOT__rword = ((1U 
                                                & vlSelf->eq_top__DOT__ua__DOT__raddr)
                                                ? (IData)(
                                                          (vlSelf->a_rd_data 
                                                           >> 0x20U))
                                                : (IData)(vlSelf->a_rd_data));
        vlSelf->eq_top__DOT__ua__DOT__rdone = 1U;
    }
    vlSelf->eq_top__DOT__ua__DOT__start = 0U;
    vlSelf->b_irq = 0U;
    if (((IData)(vlSelf->eq_top__DOT__ub__DOT__wq) 
         & (IData)(vlSelf->b_wr_ready))) {
        __Vdly__eq_top__DOT__ub__DOT__wq = 0U;
    }
    if (((IData)(vlSelf->eq_top__DOT__ub__DOT__rq) 
         & (IData)(vlSelf->b_rd_ready))) {
        vlSelf->eq_top__DOT__ub__DOT__rq = 0U;
        __Vdly__eq_top__DOT__ub__DOT__rw_wait = 1U;
    }
    if (((IData)(vlSelf->eq_top__DOT__ub__DOT__rw_wait) 
         & (IData)(vlSelf->b_rd_valid))) {
        __Vdly__eq_top__DOT__ub__DOT__rw_wait = 0U;
        __Vdly__eq_top__DOT__ub__DOT__rword = ((1U 
                                                & vlSelf->eq_top__DOT__ub__DOT__raddr)
                                                ? (IData)(
                                                          (vlSelf->b_rd_data 
                                                           >> 0x20U))
                                                : (IData)(vlSelf->b_rd_data));
        __Vdly__eq_top__DOT__ub__DOT__rv = 1U;
    }
    if ((8U & (IData)(vlSelf->eq_top__DOT__ub__DOT__st))) {
        if ((4U & (IData)(vlSelf->eq_top__DOT__ub__DOT__st))) {
            if ((2U & (IData)(vlSelf->eq_top__DOT__ub__DOT__st))) {
                if ((1U & (IData)(vlSelf->eq_top__DOT__ub__DOT__st))) {
                    __Vdly__eq_top__DOT__ub__DOT__st = 0U;
                } else if ((1U & ((~ (IData)(vlSelf->eq_top__DOT__ub__DOT__wq)) 
                                  | (IData)(vlSelf->b_wr_ready)))) {
                    __Vdly__eq_top__DOT__ub__DOT__st 
                        = vlSelf->eq_top__DOT__ub__DOT__wret;
                    if ((7U == (IData)(vlSelf->eq_top__DOT__ub__DOT__wret))) {
                        __Vfunc_eq_top__DOT__ub__DOT__fmt_ra__34__f 
                            = vlSelf->eq_top__DOT__ub__DOT__fb;
                        {
                            if ((0xeU == (0xfU & ((IData)(__Vfunc_eq_top__DOT__ub__DOT__fmt_ra__34__f) 
                                                  >> 7U)))) {
                                __Vfunc_eq_top__DOT__ub__DOT__fmt_ra__34__Vfuncout 
                                    = ((0x16U > (0x7fU 
                                                 & (IData)(__Vfunc_eq_top__DOT__ub__DOT__fmt_ra__34__f)))
                                        ? (0x7fU & 
                                           ((IData)(0x40U) 
                                            + (IData)(__Vfunc_eq_top__DOT__ub__DOT__fmt_ra__34__f)))
                                        : 0x56U);
                                goto __Vlabel11;
                            }
                            if ((0xdU == (0xfU & ((IData)(__Vfunc_eq_top__DOT__ub__DOT__fmt_ra__34__f) 
                                                  >> 7U)))) {
                                __Vfunc_eq_top__DOT__ub__DOT__fmt_ra__34__Vfuncout 
                                    = ((0x78U <= (0x7fU 
                                                  & (IData)(__Vfunc_eq_top__DOT__ub__DOT__fmt_ra__34__f)))
                                        ? (0x7fU & (IData)(__Vfunc_eq_top__DOT__ub__DOT__fmt_ra__34__f))
                                        : 0x3fU);
                                goto __Vlabel11;
                            }
                            __Vfunc_eq_top__DOT__ub__DOT__fmt_ra__34__Vfuncout = 0x56U;
                            __Vlabel11: ;
                        }
                        vlSelf->eq_top__DOT__ub__DOT__ra 
                            = __Vfunc_eq_top__DOT__ub__DOT__fmt_ra__34__Vfuncout;
                    }
                }
            } else if ((1U & (IData)(vlSelf->eq_top__DOT__ub__DOT__st))) {
                if (vlSelf->eq_top__DOT__ub__DOT__last) {
                    __Vdly__eq_top__DOT__ub__DOT__st = 0U;
                    __Vdly__eq_top__DOT__ub__DOT__busy = 0U;
                    vlSelf->b_irq = 1U;
                } else {
                    vlSelf->eq_top__DOT__ub__DOT__ptr 
                        = vlSelf->eq_top__DOT__ub__DOT__p_next;
                    vlSelf->eq_top__DOT__ub__DOT__raddr 
                        = vlSelf->eq_top__DOT__ub__DOT__p_next;
                    vlSelf->eq_top__DOT__ub__DOT__rq = 1U;
                    __Vdly__eq_top__DOT__ub__DOT__st = 1U;
                }
            } else if (vlSelf->eq_top__DOT__ub__DOT__rv) {
                __Vdly__eq_top__DOT__ub__DOT__rv = 0U;
                __Vdly__eq_top__DOT__ub__DOT__wq = 1U;
                vlSelf->eq_top__DOT__ub__DOT__w_a = vlSelf->eq_top__DOT__ub__DOT__c_wr;
                vlSelf->eq_top__DOT__ub__DOT__wsrc = 6U;
                vlSelf->eq_top__DOT__ub__DOT__bw_a 
                    = (0x7fffU & ((IData)(1U) + (IData)(vlSelf->eq_top__DOT__ub__DOT__bw_a)));
                __Vdly__eq_top__DOT__ub__DOT__bw_k 
                    = (0x3fU & ((IData)(1U) + (IData)(vlSelf->eq_top__DOT__ub__DOT__bw_k)));
                __Vdly__eq_top__DOT__ub__DOT__st = 0xeU;
                vlSelf->eq_top__DOT__ub__DOT__wret 
                    = (((0x1fU == (IData)(vlSelf->eq_top__DOT__ub__DOT__bw_k)) 
                        | ((0xffU & ((IData)(3U) + (IData)(vlSelf->eq_top__DOT__ub__DOT__bw_k))) 
                           >= (IData)(vlSelf->eq_top__DOT__ub__DOT__plen)))
                        ? 9U : 0xbU);
            }
        } else if ((2U & (IData)(vlSelf->eq_top__DOT__ub__DOT__st))) {
            if ((1U & (IData)(vlSelf->eq_top__DOT__ub__DOT__st))) {
                vlSelf->eq_top__DOT__ub__DOT__raddr 
                    = vlSelf->eq_top__DOT__ub__DOT__p_next;
                vlSelf->eq_top__DOT__ub__DOT__rq = 1U;
                __Vdly__eq_top__DOT__ub__DOT__st = 0xcU;
            } else if ((1U & ((IData)(vlSelf->eq_top__DOT__ub__DOT__rv) 
                              | (~ (IData)(vlSelf->eq_top__DOT__ub__DOT__w_card))))) {
                __Vdly__eq_top__DOT__ub__DOT__rv = 0U;
                __Vdly__eq_top__DOT__ub__DOT__wq = 1U;
                vlSelf->eq_top__DOT__ub__DOT__w_a = 
                    (0x3fffffU & (vlSelf->eq_top__DOT__ub__DOT__recv 
                                  + (IData)(vlSelf->eq_top__DOT__ub__DOT__wi)));
                vlSelf->eq_top__DOT__ub__DOT__wsrc 
                    = vlSelf->eq_top__DOT__ub__DOT__w_src;
                __Vdly__eq_top__DOT__ub__DOT__wi = 
                    (0xffU & ((IData)(1U) + (IData)(vlSelf->eq_top__DOT__ub__DOT__wi)));
                __Vdly__eq_top__DOT__ub__DOT__st = 0xeU;
                vlSelf->eq_top__DOT__ub__DOT__wret 
                    = ((((IData)(vlSelf->eq_top__DOT__ub__DOT__wi) 
                         == (IData)(vlSelf->eq_top__DOT__ub__DOT__r_len)) 
                        | (0U == (IData)(vlSelf->eq_top__DOT__ub__DOT__r_kind)))
                        ? 0xdU : 9U);
            }
        } else if ((1U & (IData)(vlSelf->eq_top__DOT__ub__DOT__st))) {
            vlSelf->eq_top__DOT__ub__DOT__ra = (0x7fU 
                                                & ((IData)(vlSelf->eq_top__DOT__ub__DOT__rbase) 
                                                   + (IData)(vlSelf->eq_top__DOT__ub__DOT__wi)));
            if (vlSelf->eq_top__DOT__ub__DOT__w_card) {
                vlSelf->eq_top__DOT__ub__DOT__raddr 
                    = vlSelf->eq_top__DOT__ub__DOT__c_rd;
                vlSelf->eq_top__DOT__ub__DOT__rq = 1U;
            }
            __Vdly__eq_top__DOT__ub__DOT__st = 0xaU;
        } else {
            vlSelf->eq_top__DOT__ub__DOT__r_len = vlSelf->eq_top__DOT__ub__DOT__a_len;
            vlSelf->eq_top__DOT__ub__DOT__r_code = vlSelf->eq_top__DOT__ub__DOT__a_code;
            vlSelf->eq_top__DOT__ub__DOT__r_kind = vlSelf->eq_top__DOT__ub__DOT__a_kind;
            vlSelf->eq_top__DOT__ub__DOT__rbase = vlSelf->eq_top__DOT__ub__DOT__a_rb;
            __Vdly__eq_top__DOT__ub__DOT__wi = 0U;
            vlSelf->eq_top__DOT__ub__DOT__cbase = (
                                                   (7U 
                                                    == (IData)(vlSelf->eq_top__DOT__ub__DOT__a_kind))
                                                    ? 
                                                   (0x7fffU 
                                                    & (((IData)(vlSelf->eq_top__DOT__ub__DOT__blk) 
                                                        << 7U) 
                                                       - (IData)(3U)))
                                                    : 0x7f8eU);
            __Vdly__eq_top__DOT__ub__DOT__bw_k = 0U;
            vlSelf->eq_top__DOT__ub__DOT__bw_a = (((IData)(vlSelf->eq_top__DOT__ub__DOT__blk) 
                                                   << 7U) 
                                                  | ((IData)(vlSelf->eq_top__DOT__ub__DOT__phase) 
                                                     << 5U));
            __Vdly__eq_top__DOT__ub__DOT__st = ((IData)(vlSelf->eq_top__DOT__ub__DOT__a_bw)
                                                 ? 0xbU
                                                 : 9U);
        }
    } else if ((4U & (IData)(vlSelf->eq_top__DOT__ub__DOT__st))) {
        if ((2U & (IData)(vlSelf->eq_top__DOT__ub__DOT__st))) {
            if ((1U & (IData)(vlSelf->eq_top__DOT__ub__DOT__st))) {
                __Vdly__eq_top__DOT__ub__DOT__wq = 1U;
                vlSelf->eq_top__DOT__ub__DOT__w_a = vlSelf->eq_top__DOT__ub__DOT__c_wr;
                vlSelf->eq_top__DOT__ub__DOT__wsrc = 2U;
                __Vdly__eq_top__DOT__ub__DOT__fb = 
                    (0x7ffU & ((IData)(1U) + (IData)(vlSelf->eq_top__DOT__ub__DOT__fb)));
                __Vdly__eq_top__DOT__ub__DOT__st = 0xeU;
                if ((0x77fU == (IData)(vlSelf->eq_top__DOT__ub__DOT__fb))) {
                    vlSelf->eq_top__DOT__ub__DOT__wret = 8U;
                    __Vdly__eq_top__DOT__ub__DOT__fmt_ok = 1U;
                } else {
                    vlSelf->eq_top__DOT__ub__DOT__wret = 7U;
                }
            } else if (vlSelf->eq_top__DOT__ub__DOT__rv) {
                __Vdly__eq_top__DOT__ub__DOT__rv = 0U;
                __Vdly__eq_top__DOT__ub__DOT__fb = 0U;
                vlSelf->eq_top__DOT__ub__DOT__ra = 0x56U;
                if ((0x55555555U == vlSelf->eq_top__DOT__ub__DOT__rword)) {
                    __Vdly__eq_top__DOT__ub__DOT__fmt_ok = 1U;
                    __Vdly__eq_top__DOT__ub__DOT__st = 8U;
                } else {
                    __Vdly__eq_top__DOT__ub__DOT__st = 7U;
                }
            }
        } else if ((1U & (IData)(vlSelf->eq_top__DOT__ub__DOT__st))) {
            if (vlSelf->eq_top__DOT__ub__DOT__rv) {
                __Vdly__eq_top__DOT__ub__DOT__rv = 0U;
                vlSelf->eq_top__DOT__ub__DOT__par1 
                    = vlSelf->eq_top__DOT__ub__DOT__rword;
                if (vlSelf->eq_top__DOT__ub__DOT__fmt_ok) {
                    __Vdly__eq_top__DOT__ub__DOT__st = 8U;
                } else {
                    __Vdly__eq_top__DOT__ub__DOT__st = 6U;
                    vlSelf->eq_top__DOT__ub__DOT__raddr 
                        = vlSelf->eq_top__DOT__ub__DOT__c_rd;
                    vlSelf->eq_top__DOT__ub__DOT__rq = 1U;
                }
            }
        } else if (vlSelf->eq_top__DOT__ub__DOT__rv) {
            __Vdly__eq_top__DOT__ub__DOT__rv = 0U;
            vlSelf->eq_top__DOT__ub__DOT__fn = (((0x8000000U 
                                                  == vlSelf->eq_top__DOT__ub__DOT__rword) 
                                                 << 3U) 
                                                | (((0x4000000U 
                                                     == vlSelf->eq_top__DOT__ub__DOT__rword) 
                                                    << 2U) 
                                                   | (((0x2000000U 
                                                        == vlSelf->eq_top__DOT__ub__DOT__rword) 
                                                       << 1U) 
                                                      | (0x1000000U 
                                                         == vlSelf->eq_top__DOT__ub__DOT__rword))));
            if (((1U < (IData)(vlSelf->eq_top__DOT__ub__DOT__plen)) 
                 & (IData)(vlSelf->eq_top__DOT__ub__DOT__card))) {
                __Vdly__eq_top__DOT__ub__DOT__st = 5U;
                vlSelf->eq_top__DOT__ub__DOT__raddr 
                    = vlSelf->eq_top__DOT__ub__DOT__p_next;
                vlSelf->eq_top__DOT__ub__DOT__rq = 1U;
            } else if (((IData)(vlSelf->eq_top__DOT__ub__DOT__card) 
                        & (~ (IData)(vlSelf->eq_top__DOT__ub__DOT__fmt_ok)))) {
                __Vdly__eq_top__DOT__ub__DOT__st = 6U;
                vlSelf->eq_top__DOT__ub__DOT__raddr 
                    = vlSelf->eq_top__DOT__ub__DOT__c_rd;
                vlSelf->eq_top__DOT__ub__DOT__rq = 1U;
            } else {
                __Vdly__eq_top__DOT__ub__DOT__st = 8U;
            }
        }
    } else if ((2U & (IData)(vlSelf->eq_top__DOT__ub__DOT__st))) {
        if ((1U & (IData)(vlSelf->eq_top__DOT__ub__DOT__st))) {
            if (vlSelf->eq_top__DOT__ub__DOT__rv) {
                __Vdly__eq_top__DOT__ub__DOT__rv = 0U;
                vlSelf->eq_top__DOT__ub__DOT__hdr = 
                    (0xffffffU & vlSelf->eq_top__DOT__ub__DOT__rword);
                vlSelf->eq_top__DOT__ub__DOT__fn = 0U;
                vlSelf->eq_top__DOT__ub__DOT__par1 = 0U;
                if ((0U != (IData)(vlSelf->eq_top__DOT__ub__DOT__plen))) {
                    __Vdly__eq_top__DOT__ub__DOT__st = 4U;
                    vlSelf->eq_top__DOT__ub__DOT__raddr 
                        = vlSelf->eq_top__DOT__ub__DOT__p_next;
                    vlSelf->eq_top__DOT__ub__DOT__rq = 1U;
                } else {
                    __Vdly__eq_top__DOT__ub__DOT__st = 8U;
                }
            }
        } else if (vlSelf->eq_top__DOT__ub__DOT__rv) {
            __Vdly__eq_top__DOT__ub__DOT__rv = 0U;
            vlSelf->eq_top__DOT__ub__DOT__recv = (0x3fffffU 
                                                  & (vlSelf->eq_top__DOT__ub__DOT__rword 
                                                     >> 2U));
            __Vdly__eq_top__DOT__ub__DOT__st = 3U;
            vlSelf->eq_top__DOT__ub__DOT__raddr = vlSelf->eq_top__DOT__ub__DOT__p_next;
            vlSelf->eq_top__DOT__ub__DOT__rq = 1U;
        }
    } else if ((1U & (IData)(vlSelf->eq_top__DOT__ub__DOT__st))) {
        if (vlSelf->eq_top__DOT__ub__DOT__rv) {
            __Vdly__eq_top__DOT__ub__DOT__rv = 0U;
            vlSelf->eq_top__DOT__ub__DOT__plen = (0xffU 
                                                  & vlSelf->eq_top__DOT__ub__DOT__rword);
            vlSelf->eq_top__DOT__ub__DOT__portz = (0U 
                                                   == 
                                                   (3U 
                                                    & (vlSelf->eq_top__DOT__ub__DOT__rword 
                                                       >> 0x10U)));
            vlSelf->eq_top__DOT__ub__DOT__last = (vlSelf->eq_top__DOT__ub__DOT__rword 
                                                  >> 0x1fU);
            if ((0x200U & vlSelf->eq_top__DOT__ub__DOT__rword)) {
                __Vdly__eq_top__DOT__ub__DOT__st = 0xdU;
                vlSelf->eq_top__DOT__ub__DOT__last = 1U;
            } else {
                __Vdly__eq_top__DOT__ub__DOT__st = 2U;
                vlSelf->eq_top__DOT__ub__DOT__raddr 
                    = vlSelf->eq_top__DOT__ub__DOT__p_next;
                vlSelf->eq_top__DOT__ub__DOT__rq = 1U;
            }
        }
    } else if (vlSelf->eq_top__DOT__ub__DOT__start) {
        __Vdly__eq_top__DOT__ub__DOT__st = 1U;
        vlSelf->eq_top__DOT__ub__DOT__ptr = (0x3fffffU 
                                             & vlSelf->eq_top__DOT__ub__DOT__dma_addr);
        __Vdly__eq_top__DOT__ub__DOT__busy = 1U;
        vlSelf->eq_top__DOT__ub__DOT__raddr = (0x3fffffU 
                                               & vlSelf->eq_top__DOT__ub__DOT__dma_addr);
        vlSelf->eq_top__DOT__ub__DOT__rq = 1U;
    }
    if (vlSelf->eq_top__DOT__ub__DOT__abort) {
        __Vdly__eq_top__DOT__ub__DOT__st = 0U;
        __Vdly__eq_top__DOT__ub__DOT__busy = 0U;
        __Vdly__eq_top__DOT__ub__DOT__wq = 0U;
        vlSelf->eq_top__DOT__ub__DOT__rq = 0U;
        __Vdly__eq_top__DOT__ub__DOT__rv = 0U;
    }
    vlSelf->a_wr_be = (((1U | ((IData)(vlSelf->eq_top__DOT__ua__DOT__beat) 
                               << 1U)) < (IData)(vlSelf->eq_top__DOT__ua__DOT__nwords))
                        ? 0xffU : 0xfU);
    vlSelf->a_wr_data = (((QData)((IData)(eq_top__DOT__ua__DOT__w_hi)) 
                          << 0x20U) | (QData)((IData)(eq_top__DOT__ua__DOT__w_lo)));
    vlSelf->eq_top__DOT__ua__DOT__rds = __Vdly__eq_top__DOT__ua__DOT__rds;
    if (vlSelf->eq_top__DOT__ua__DOT__wr) {
        if ((1U & (~ ((IData)(vlSelf->p_addr) >> 5U)))) {
            if ((1U & (~ ((IData)(vlSelf->p_addr) >> 4U)))) {
                if ((1U & (~ ((IData)(vlSelf->p_addr) 
                              >> 3U)))) {
                    if ((1U & (~ ((IData)(vlSelf->p_addr) 
                                  >> 2U)))) {
                        if ((1U & (~ ((IData)(vlSelf->p_addr) 
                                      >> 1U)))) {
                            if ((1U & (IData)(vlSelf->p_addr))) {
                                vlSelf->eq_top__DOT__ua__DOT__dma_addr 
                                    = (0x7ffffffU & 
                                       (vlSelf->eq_top__DOT__ua__DOT__dma_new 
                                        >> 2U));
                            }
                        }
                    }
                }
            }
        }
    }
    if (vlSelf->rst) {
        vlSelf->eq_top__DOT__ua__DOT__dma_addr = 0U;
        __Vdly__eq_top__DOT__ua__DOT__rq = 0U;
        __Vdly__eq_top__DOT__ua__DOT__rw_wait = 0U;
    }
    vlSelf->eq_top__DOT__ua__DOT__rw_wait = __Vdly__eq_top__DOT__ua__DOT__rw_wait;
    vlSelf->eq_top__DOT__ua__DOT__raddr = __Vdly__eq_top__DOT__ua__DOT__raddr;
    vlSelf->eq_top__DOT__ua__DOT__rq = __Vdly__eq_top__DOT__ua__DOT__rq;
    if (vlSelf->eq_top__DOT__ua__DOT__wr) {
        if ((1U & (~ ((IData)(vlSelf->p_addr) >> 5U)))) {
            if ((1U & (~ ((IData)(vlSelf->p_addr) >> 4U)))) {
                if ((1U & (~ ((IData)(vlSelf->p_addr) 
                              >> 3U)))) {
                    if ((4U & (IData)(vlSelf->p_addr))) {
                        if ((2U & (IData)(vlSelf->p_addr))) {
                            if ((1U & (~ (IData)(vlSelf->p_addr)))) {
                                if ((1U & (IData)(vlSelf->p_be))) {
                                    if (((vlSelf->p_wdata 
                                          & (IData)(vlSelf->eq_top__DOT__ua__DOT__ena)) 
                                         & (~ (IData)(vlSelf->eq_top__DOT__ua__DOT__busy)))) {
                                        vlSelf->eq_top__DOT__ua__DOT__start = 1U;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    vlSelf->eq_top__DOT__ua__DOT__busy = __Vdly__eq_top__DOT__ua__DOT__busy;
    if (vlSelf->rst) {
        vlSelf->eq_top__DOT__ua__DOT__start = 0U;
        __Vdly__eq_top__DOT__ub__DOT__st = 0U;
        __Vdly__eq_top__DOT__ub__DOT__busy = 0U;
        __Vdly__eq_top__DOT__ub__DOT__wq = 0U;
        vlSelf->eq_top__DOT__ub__DOT__rq = 0U;
        __Vdly__eq_top__DOT__ub__DOT__rw_wait = 0U;
        __Vdly__eq_top__DOT__ub__DOT__rv = 0U;
        __Vdly__eq_top__DOT__ub__DOT__fmt_ok = 0U;
    }
    vlSelf->eq_top__DOT__ub__DOT__rw_wait = __Vdly__eq_top__DOT__ub__DOT__rw_wait;
    vlSelf->eq_top__DOT__ub__DOT__rv = __Vdly__eq_top__DOT__ub__DOT__rv;
    vlSelf->eq_top__DOT__ub__DOT__fmt_ok = __Vdly__eq_top__DOT__ub__DOT__fmt_ok;
    vlSelf->eq_top__DOT__ub__DOT__wq = __Vdly__eq_top__DOT__ub__DOT__wq;
    vlSelf->eq_top__DOT__ub__DOT__bw_k = __Vdly__eq_top__DOT__ub__DOT__bw_k;
    vlSelf->eq_top__DOT__ub__DOT__fb = __Vdly__eq_top__DOT__ub__DOT__fb;
    vlSelf->eq_top__DOT__ub__DOT__rword = __Vdly__eq_top__DOT__ub__DOT__rword;
    vlSelf->eq_top__DOT__ub__DOT__wi = __Vdly__eq_top__DOT__ub__DOT__wi;
    vlSelf->eq_top__DOT__ub__DOT__st = __Vdly__eq_top__DOT__ub__DOT__st;
    __Vfunc_eq_top__DOT__ua__DOT__merge__0__be = vlSelf->p_be;
    __Vfunc_eq_top__DOT__ua__DOT__merge__0__n = vlSelf->p_wdata;
    __Vfunc_eq_top__DOT__ua__DOT__merge__0__o = (vlSelf->eq_top__DOT__ua__DOT__dma_addr 
                                                 << 2U);
    __Vfunc_eq_top__DOT__ua__DOT__merge__0__Vfuncout 
        = ((((8U & (IData)(__Vfunc_eq_top__DOT__ua__DOT__merge__0__be))
              ? (__Vfunc_eq_top__DOT__ua__DOT__merge__0__n 
                 >> 0x18U) : (__Vfunc_eq_top__DOT__ua__DOT__merge__0__o 
                              >> 0x18U)) << 0x18U) 
           | ((0xff0000U & (((4U & (IData)(__Vfunc_eq_top__DOT__ua__DOT__merge__0__be))
                              ? (__Vfunc_eq_top__DOT__ua__DOT__merge__0__n 
                                 >> 0x10U) : (__Vfunc_eq_top__DOT__ua__DOT__merge__0__o 
                                              >> 0x10U)) 
                            << 0x10U)) | ((0xff00U 
                                           & (((2U 
                                                & (IData)(__Vfunc_eq_top__DOT__ua__DOT__merge__0__be))
                                                ? (__Vfunc_eq_top__DOT__ua__DOT__merge__0__n 
                                                   >> 8U)
                                                : (__Vfunc_eq_top__DOT__ua__DOT__merge__0__o 
                                                   >> 8U)) 
                                              << 8U)) 
                                          | (0xffU 
                                             & ((1U 
                                                 & (IData)(__Vfunc_eq_top__DOT__ua__DOT__merge__0__be))
                                                 ? __Vfunc_eq_top__DOT__ua__DOT__merge__0__n
                                                 : __Vfunc_eq_top__DOT__ua__DOT__merge__0__o)))));
    vlSelf->eq_top__DOT__ua__DOT__dma_new = __Vfunc_eq_top__DOT__ua__DOT__merge__0__Vfuncout;
    vlSelf->a_rd_addr = (0x1fffffU & (vlSelf->eq_top__DOT__ua__DOT__raddr 
                                      >> 1U));
    vlSelf->a_rd_req = vlSelf->eq_top__DOT__ua__DOT__rq;
    vlSelf->eq_top__DOT__ua__DOT__abort = 0U;
    vlSelf->b_wr_req = vlSelf->eq_top__DOT__ub__DOT__wq;
    vlSelf->b_rd_req = vlSelf->eq_top__DOT__ub__DOT__rq;
    vlSelf->b_rd_addr = (0x1fffffU & (vlSelf->eq_top__DOT__ub__DOT__raddr 
                                      >> 1U));
    vlSelf->b_wr_addr = (0x1fffffU & (vlSelf->eq_top__DOT__ub__DOT__w_a 
                                      >> 1U));
    vlSelf->b_wr_be = ((1U & vlSelf->eq_top__DOT__ub__DOT__w_a)
                        ? 0xf0U : 0xfU);
    vlSelf->eq_top__DOT__ub__DOT__p_next = (0x3fffffU 
                                            & (vlSelf->eq_top__DOT__ub__DOT__ptr 
                                               + (0x1ffU 
                                                  & ((8U 
                                                      & (IData)(vlSelf->eq_top__DOT__ub__DOT__st))
                                                      ? 
                                                     ((4U 
                                                       & (IData)(vlSelf->eq_top__DOT__ub__DOT__st))
                                                       ? 
                                                      ((IData)(3U) 
                                                       + (IData)(vlSelf->eq_top__DOT__ub__DOT__plen))
                                                       : 
                                                      ((2U 
                                                        & (IData)(vlSelf->eq_top__DOT__ub__DOT__st))
                                                        ? 
                                                       ((1U 
                                                         & (IData)(vlSelf->eq_top__DOT__ub__DOT__st))
                                                         ? 
                                                        ((IData)(5U) 
                                                         + (IData)(vlSelf->eq_top__DOT__ub__DOT__bw_k))
                                                         : 
                                                        ((IData)(3U) 
                                                         + (IData)(vlSelf->eq_top__DOT__ub__DOT__plen)))
                                                        : 
                                                       ((IData)(3U) 
                                                        + (IData)(vlSelf->eq_top__DOT__ub__DOT__plen))))
                                                      : 
                                                     ((4U 
                                                       & (IData)(vlSelf->eq_top__DOT__ub__DOT__st))
                                                       ? 
                                                      ((2U 
                                                        & (IData)(vlSelf->eq_top__DOT__ub__DOT__st))
                                                        ? 
                                                       ((IData)(3U) 
                                                        + (IData)(vlSelf->eq_top__DOT__ub__DOT__plen))
                                                        : 
                                                       ((1U 
                                                         & (IData)(vlSelf->eq_top__DOT__ub__DOT__st))
                                                         ? 
                                                        ((IData)(3U) 
                                                         + (IData)(vlSelf->eq_top__DOT__ub__DOT__plen))
                                                         : 4U))
                                                       : 
                                                      ((2U 
                                                        & (IData)(vlSelf->eq_top__DOT__ub__DOT__st))
                                                        ? 
                                                       ((1U 
                                                         & (IData)(vlSelf->eq_top__DOT__ub__DOT__st))
                                                         ? 3U
                                                         : 2U)
                                                        : 
                                                       ((1U 
                                                         & (IData)(vlSelf->eq_top__DOT__ub__DOT__st))
                                                         ? 1U
                                                         : 
                                                        ((IData)(3U) 
                                                         + (IData)(vlSelf->eq_top__DOT__ub__DOT__plen)))))))));
    __Vfunc_eq_top__DOT__ub__DOT__card_word__32__w 
        = ((9U == (IData)(vlSelf->eq_top__DOT__ub__DOT__st))
            ? (0x7fffU & ((IData)(vlSelf->eq_top__DOT__ub__DOT__cbase) 
                          + (IData)(vlSelf->eq_top__DOT__ub__DOT__wi)))
            : 0x7f80U);
    __Vfunc_eq_top__DOT__ub__DOT__card_word__32__Vfuncout 
        = (0x88000U | (IData)(__Vfunc_eq_top__DOT__ub__DOT__card_word__32__w));
    vlSelf->eq_top__DOT__ub__DOT__c_rd = __Vfunc_eq_top__DOT__ub__DOT__card_word__32__Vfuncout;
    __Vfunc_eq_top__DOT__ub__DOT__card_word__33__w 
        = ((7U == (IData)(vlSelf->eq_top__DOT__ub__DOT__st))
            ? ((0x7f80U & (((IData)(0xf1U) + (0xfU 
                                              & ((IData)(vlSelf->eq_top__DOT__ub__DOT__fb) 
                                                 >> 7U))) 
                           << 7U)) | (0x7fU & (IData)(vlSelf->eq_top__DOT__ub__DOT__fb)))
            : (IData)(vlSelf->eq_top__DOT__ub__DOT__bw_a));
    __Vfunc_eq_top__DOT__ub__DOT__card_word__33__Vfuncout 
        = (0x88000U | (IData)(__Vfunc_eq_top__DOT__ub__DOT__card_word__33__w));
    vlSelf->eq_top__DOT__ub__DOT__c_wr = __Vfunc_eq_top__DOT__ub__DOT__card_word__33__Vfuncout;
    vlSelf->eq_top__DOT__ub__DOT__blk = (vlSelf->eq_top__DOT__ub__DOT__par1 
                                         >> 0x18U);
    vlSelf->eq_top__DOT__ub__DOT__phase = (3U & (vlSelf->eq_top__DOT__ub__DOT__par1 
                                                 >> 8U));
    vlSelf->eq_top__DOT__ub__DOT__w_card = (((6U == (IData)(vlSelf->eq_top__DOT__ub__DOT__r_kind)) 
                                             & (2U 
                                                <= (IData)(vlSelf->eq_top__DOT__ub__DOT__wi))) 
                                            | ((7U 
                                                == (IData)(vlSelf->eq_top__DOT__ub__DOT__r_kind)) 
                                               & (3U 
                                                  <= (IData)(vlSelf->eq_top__DOT__ub__DOT__wi))));
    vlSelf->eq_top__DOT__ub__DOT__abort = 0U;
    if (vlSelf->eq_top__DOT__ua__DOT__wr) {
        vlSelf->eq_top__DOT__ub__DOT__start = 0U;
        if ((1U & (~ ((IData)(vlSelf->p_addr) >> 5U)))) {
            if ((1U & (~ ((IData)(vlSelf->p_addr) >> 4U)))) {
                if ((1U & (~ ((IData)(vlSelf->p_addr) 
                              >> 3U)))) {
                    if ((4U & (IData)(vlSelf->p_addr))) {
                        if ((2U & (IData)(vlSelf->p_addr))) {
                            if ((1U & (~ (IData)(vlSelf->p_addr)))) {
                                if ((1U & (IData)(vlSelf->p_be))) {
                                    if ((1U & (~ vlSelf->p_wdata))) {
                                        vlSelf->eq_top__DOT__ua__DOT__abort = 1U;
                                        vlSelf->eq_top__DOT__ub__DOT__abort = 1U;
                                    }
                                    if (((vlSelf->p_wdata 
                                          & (IData)(vlSelf->eq_top__DOT__ub__DOT__ena)) 
                                         & (~ (IData)(vlSelf->eq_top__DOT__ub__DOT__busy)))) {
                                        vlSelf->eq_top__DOT__ub__DOT__start = 1U;
                                    }
                                }
                            }
                        }
                        if ((1U & (~ ((IData)(vlSelf->p_addr) 
                                      >> 1U)))) {
                            if ((1U & (IData)(vlSelf->p_addr))) {
                                if ((1U & (IData)(vlSelf->p_be))) {
                                    vlSelf->eq_top__DOT__ua__DOT__ena 
                                        = (1U & vlSelf->p_wdata);
                                    vlSelf->eq_top__DOT__ub__DOT__ena 
                                        = (1U & vlSelf->p_wdata);
                                }
                            }
                        }
                    }
                    if ((1U & (~ ((IData)(vlSelf->p_addr) 
                                  >> 2U)))) {
                        if ((1U & (~ ((IData)(vlSelf->p_addr) 
                                      >> 1U)))) {
                            if ((1U & (IData)(vlSelf->p_addr))) {
                                vlSelf->eq_top__DOT__ub__DOT__dma_addr 
                                    = (0x7ffffffU & 
                                       (vlSelf->eq_top__DOT__ub__DOT__dma_new 
                                        >> 2U));
                            }
                        }
                    }
                }
            }
        }
    } else {
        vlSelf->eq_top__DOT__ub__DOT__start = 0U;
    }
    if (vlSelf->rst) {
        vlSelf->eq_top__DOT__ua__DOT__abort = 0U;
        vlSelf->eq_top__DOT__ua__DOT__ena = 0U;
        vlSelf->eq_top__DOT__ub__DOT__abort = 0U;
        vlSelf->eq_top__DOT__ub__DOT__dma_addr = 0U;
        vlSelf->eq_top__DOT__ub__DOT__start = 0U;
        vlSelf->eq_top__DOT__ub__DOT__ena = 0U;
    }
    eq_top__DOT__ub__DOT____VdfgExtracted_hd5bfcc44__0 
        = ((0xcU == (0xffU & vlSelf->eq_top__DOT__ub__DOT__hdr)) 
           & ((IData)(vlSelf->eq_top__DOT__ub__DOT__fn) 
              >> 1U));
    eq_top__DOT__ub__DOT____VdfgExtracted_hbbabc5c8__0 
        = ((9U == (0xffU & vlSelf->eq_top__DOT__ub__DOT__hdr)) 
           & (IData)(vlSelf->eq_top__DOT__ub__DOT__fn));
    eq_top__DOT__ub__DOT____VdfgExtracted_hb352ab87__0 
        = (1U & (~ ((3U == (0xffU & vlSelf->eq_top__DOT__ub__DOT__hdr)) 
                    | (4U == (0xffU & vlSelf->eq_top__DOT__ub__DOT__hdr)))));
    eq_top__DOT__ub__DOT____VdfgExtracted_he3bd112a__0 
        = (1U & (~ ((0xdU == (0xffU & vlSelf->eq_top__DOT__ub__DOT__hdr)) 
                    | (0xeU == (0xffU & vlSelf->eq_top__DOT__ub__DOT__hdr)))));
    eq_top__DOT__ub__DOT____VdfgExtracted_h04baae01__0 
        = ((0xaU == (0xffU & vlSelf->eq_top__DOT__ub__DOT__hdr)) 
           & ((IData)(vlSelf->eq_top__DOT__ub__DOT__fn) 
              >> 1U));
    eq_top__DOT__ub__DOT____VdfgExtracted_h64ab3af2__0 
        = ((0xaU == (0xffU & vlSelf->eq_top__DOT__ub__DOT__hdr)) 
           & ((IData)(vlSelf->eq_top__DOT__ub__DOT__fn) 
              >> 2U));
    eq_top__DOT__ub__DOT____VdfgExtracted_h8475cfbc__0 
        = ((0xbU == (0xffU & vlSelf->eq_top__DOT__ub__DOT__hdr)) 
           & ((IData)(vlSelf->eq_top__DOT__ub__DOT__fn) 
              >> 1U));
    eq_top__DOT__ub__DOT____VdfgExtracted_h2d9dff55__0 
        = ((0xbU == (0xffU & vlSelf->eq_top__DOT__ub__DOT__hdr)) 
           & ((IData)(vlSelf->eq_top__DOT__ub__DOT__fn) 
              >> 3U));
    vlSelf->eq_top__DOT__ub__DOT__card = ((IData)(vlSelf->eq_top__DOT__ub__DOT__portz) 
                                          & (0x100U 
                                             == (0xff00U 
                                                 & vlSelf->eq_top__DOT__ub__DOT__hdr)));
    vlSelf->eq_top__DOT__ub__DOT__present = ((IData)(vlSelf->eq_top__DOT__ub__DOT__portz) 
                                             & (0x2000U 
                                                == 
                                                (0xff00U 
                                                 & vlSelf->eq_top__DOT__ub__DOT__hdr)));
    vlSelf->eq_top__DOT__ub__DOT__w_src = ((0U == (IData)(vlSelf->eq_top__DOT__ub__DOT__wi))
                                            ? 0U : 
                                           ((IData)(vlSelf->eq_top__DOT__ub__DOT__w_card)
                                             ? 6U : 
                                            ((2U == (IData)(vlSelf->eq_top__DOT__ub__DOT__r_kind))
                                              ? 2U : 
                                             ((1U == (IData)(vlSelf->eq_top__DOT__ub__DOT__wi))
                                               ? 1U
                                               : ((3U 
                                                   == (IData)(vlSelf->eq_top__DOT__ub__DOT__r_kind))
                                                   ? 
                                                  ((2U 
                                                    == (IData)(vlSelf->eq_top__DOT__ub__DOT__wi))
                                                    ? 3U
                                                    : 4U)
                                                   : 
                                                  ((7U 
                                                    == (IData)(vlSelf->eq_top__DOT__ub__DOT__r_kind))
                                                    ? 5U
                                                    : 2U))))));
    vlSelf->eq_top__DOT__ub__DOT__busy = __Vdly__eq_top__DOT__ub__DOT__busy;
    vlSelf->b_wr_data = (((QData)((IData)(((4U & (IData)(vlSelf->eq_top__DOT__ub__DOT__wsrc))
                                            ? ((2U 
                                                & (IData)(vlSelf->eq_top__DOT__ub__DOT__wsrc))
                                                ? vlSelf->eq_top__DOT__ub__DOT__rword
                                                : (
                                                   (1U 
                                                    & (IData)(vlSelf->eq_top__DOT__ub__DOT__wsrc))
                                                    ? vlSelf->eq_top__DOT__ub__DOT__par1
                                                    : 
                                                   (((IData)(vlSelf->pad_j2y) 
                                                     << 0x18U) 
                                                    | (((IData)(vlSelf->pad_j2x) 
                                                        << 0x10U) 
                                                       | (((IData)(vlSelf->pad_jy) 
                                                           << 8U) 
                                                          | (IData)(vlSelf->pad_jx))))))
                                            : ((2U 
                                                & (IData)(vlSelf->eq_top__DOT__ub__DOT__wsrc))
                                                ? (
                                                   (1U 
                                                    & (IData)(vlSelf->eq_top__DOT__ub__DOT__wsrc))
                                                    ? 
                                                   (((IData)(vlSelf->pad_lt) 
                                                     << 0x18U) 
                                                    | (((IData)(vlSelf->pad_rt) 
                                                        << 0x10U) 
                                                       | (0xffffU 
                                                          & (~ (IData)(vlSelf->pad_btn)))))
                                                    : vlSelf->eq_top__DOT__ub__DOT__rq_rom)
                                                : (
                                                   (1U 
                                                    & (IData)(vlSelf->eq_top__DOT__ub__DOT__wsrc))
                                                    ? 
                                                   ((IData)(vlSelf->eq_top__DOT__ub__DOT__fn) 
                                                    << 0x18U)
                                                    : 
                                                   ((0U 
                                                     == (IData)(vlSelf->eq_top__DOT__ub__DOT__r_kind))
                                                     ? 0xffffffffU
                                                     : 
                                                    (((IData)(vlSelf->eq_top__DOT__ub__DOT__r_len) 
                                                      << 0x18U) 
                                                     | ((0xff0000U 
                                                         & ((0xffff0000U 
                                                             & (vlSelf->eq_top__DOT__ub__DOT__hdr 
                                                                << 8U)) 
                                                            | ((IData)(vlSelf->eq_top__DOT__ub__DOT__present) 
                                                               << 0x10U))) 
                                                        | ((0xff00U 
                                                            & (vlSelf->eq_top__DOT__ub__DOT__hdr 
                                                               >> 8U)) 
                                                           | (IData)(vlSelf->eq_top__DOT__ub__DOT__r_code)))))))))) 
                          << 0x20U) | (QData)((IData)(
                                                      ((4U 
                                                        & (IData)(vlSelf->eq_top__DOT__ub__DOT__wsrc))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(vlSelf->eq_top__DOT__ub__DOT__wsrc))
                                                         ? vlSelf->eq_top__DOT__ub__DOT__rword
                                                         : 
                                                        ((1U 
                                                          & (IData)(vlSelf->eq_top__DOT__ub__DOT__wsrc))
                                                          ? vlSelf->eq_top__DOT__ub__DOT__par1
                                                          : 
                                                         (((IData)(vlSelf->pad_j2y) 
                                                           << 0x18U) 
                                                          | (((IData)(vlSelf->pad_j2x) 
                                                              << 0x10U) 
                                                             | (((IData)(vlSelf->pad_jy) 
                                                                 << 8U) 
                                                                | (IData)(vlSelf->pad_jx))))))
                                                        : 
                                                       ((2U 
                                                         & (IData)(vlSelf->eq_top__DOT__ub__DOT__wsrc))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(vlSelf->eq_top__DOT__ub__DOT__wsrc))
                                                          ? 
                                                         (((IData)(vlSelf->pad_lt) 
                                                           << 0x18U) 
                                                          | (((IData)(vlSelf->pad_rt) 
                                                              << 0x10U) 
                                                             | (0xffffU 
                                                                & (~ (IData)(vlSelf->pad_btn)))))
                                                          : vlSelf->eq_top__DOT__ub__DOT__rq_rom)
                                                         : 
                                                        ((1U 
                                                          & (IData)(vlSelf->eq_top__DOT__ub__DOT__wsrc))
                                                          ? 
                                                         ((IData)(vlSelf->eq_top__DOT__ub__DOT__fn) 
                                                          << 0x18U)
                                                          : 
                                                         ((0U 
                                                           == (IData)(vlSelf->eq_top__DOT__ub__DOT__r_kind))
                                                           ? 0xffffffffU
                                                           : 
                                                          (((IData)(vlSelf->eq_top__DOT__ub__DOT__r_len) 
                                                            << 0x18U) 
                                                           | ((0xff0000U 
                                                               & ((0xffff0000U 
                                                                   & (vlSelf->eq_top__DOT__ub__DOT__hdr 
                                                                      << 8U)) 
                                                                  | ((IData)(vlSelf->eq_top__DOT__ub__DOT__present) 
                                                                     << 0x10U))) 
                                                              | ((0xff00U 
                                                                  & (vlSelf->eq_top__DOT__ub__DOT__hdr 
                                                                     >> 8U)) 
                                                                 | (IData)(vlSelf->eq_top__DOT__ub__DOT__r_code)))))))))));
    eq_top__DOT__ub__DOT____VdfgExtracted_h1cf6f7f7__0 
        = (1U & (~ ((IData)(vlSelf->eq_top__DOT__ub__DOT__present) 
                    | (IData)(vlSelf->eq_top__DOT__ub__DOT__card))));
    if ((0x20U & (IData)(vlSelf->p_addr))) {
        if ((0x10U & (IData)(vlSelf->p_addr))) {
            vlSelf->a_rdata = 0U;
            vlSelf->b_rdata = 0U;
        } else if ((8U & (IData)(vlSelf->p_addr))) {
            vlSelf->a_rdata = 0U;
            vlSelf->b_rdata = 0U;
        } else if ((4U & (IData)(vlSelf->p_addr))) {
            vlSelf->a_rdata = 0U;
            vlSelf->b_rdata = 0U;
        } else if ((2U & (IData)(vlSelf->p_addr))) {
            if ((1U & (IData)(vlSelf->p_addr))) {
                vlSelf->a_rdata = vlSelf->eq_top__DOT__ua__DOT__prot;
                vlSelf->b_rdata = vlSelf->eq_top__DOT__ub__DOT__prot;
            } else {
                vlSelf->a_rdata = 0U;
                vlSelf->b_rdata = 0U;
            }
        } else if ((1U & (IData)(vlSelf->p_addr))) {
            vlSelf->a_rdata = 0U;
            vlSelf->b_rdata = 0U;
        } else {
            vlSelf->a_rdata = vlSelf->eq_top__DOT__ua__DOT__speed;
            vlSelf->b_rdata = vlSelf->eq_top__DOT__ub__DOT__speed;
        }
    } else if ((0x10U & (IData)(vlSelf->p_addr))) {
        vlSelf->a_rdata = 0U;
        vlSelf->b_rdata = 0U;
    } else if ((8U & (IData)(vlSelf->p_addr))) {
        vlSelf->a_rdata = 0U;
        vlSelf->b_rdata = 0U;
    } else if ((4U & (IData)(vlSelf->p_addr))) {
        if ((2U & (IData)(vlSelf->p_addr))) {
            if ((1U & (IData)(vlSelf->p_addr))) {
                vlSelf->a_rdata = 0U;
                vlSelf->b_rdata = 0U;
            } else {
                vlSelf->a_rdata = vlSelf->eq_top__DOT__ua__DOT__busy;
                vlSelf->b_rdata = vlSelf->eq_top__DOT__ub__DOT__busy;
            }
        } else if ((1U & (IData)(vlSelf->p_addr))) {
            vlSelf->a_rdata = vlSelf->eq_top__DOT__ua__DOT__ena;
            vlSelf->b_rdata = vlSelf->eq_top__DOT__ub__DOT__ena;
        } else {
            vlSelf->a_rdata = vlSelf->eq_top__DOT__ua__DOT__tsel;
            vlSelf->b_rdata = vlSelf->eq_top__DOT__ub__DOT__tsel;
        }
    } else if ((2U & (IData)(vlSelf->p_addr))) {
        vlSelf->a_rdata = 0U;
        vlSelf->b_rdata = 0U;
    } else if ((1U & (IData)(vlSelf->p_addr))) {
        vlSelf->a_rdata = (vlSelf->eq_top__DOT__ua__DOT__dma_addr 
                           << 2U);
        vlSelf->b_rdata = (vlSelf->eq_top__DOT__ub__DOT__dma_addr 
                           << 2U);
    } else {
        vlSelf->a_rdata = 0U;
        vlSelf->b_rdata = 0U;
    }
    __Vfunc_eq_top__DOT__ub__DOT__merge__15__be = vlSelf->p_be;
    __Vfunc_eq_top__DOT__ub__DOT__merge__15__n = vlSelf->p_wdata;
    __Vfunc_eq_top__DOT__ub__DOT__merge__15__o = (vlSelf->eq_top__DOT__ub__DOT__dma_addr 
                                                  << 2U);
    __Vfunc_eq_top__DOT__ub__DOT__merge__15__Vfuncout 
        = ((((8U & (IData)(__Vfunc_eq_top__DOT__ub__DOT__merge__15__be))
              ? (__Vfunc_eq_top__DOT__ub__DOT__merge__15__n 
                 >> 0x18U) : (__Vfunc_eq_top__DOT__ub__DOT__merge__15__o 
                              >> 0x18U)) << 0x18U) 
           | ((0xff0000U & (((4U & (IData)(__Vfunc_eq_top__DOT__ub__DOT__merge__15__be))
                              ? (__Vfunc_eq_top__DOT__ub__DOT__merge__15__n 
                                 >> 0x10U) : (__Vfunc_eq_top__DOT__ub__DOT__merge__15__o 
                                              >> 0x10U)) 
                            << 0x10U)) | ((0xff00U 
                                           & (((2U 
                                                & (IData)(__Vfunc_eq_top__DOT__ub__DOT__merge__15__be))
                                                ? (__Vfunc_eq_top__DOT__ub__DOT__merge__15__n 
                                                   >> 8U)
                                                : (__Vfunc_eq_top__DOT__ub__DOT__merge__15__o 
                                                   >> 8U)) 
                                              << 8U)) 
                                          | (0xffU 
                                             & ((1U 
                                                 & (IData)(__Vfunc_eq_top__DOT__ub__DOT__merge__15__be))
                                                 ? __Vfunc_eq_top__DOT__ub__DOT__merge__15__n
                                                 : __Vfunc_eq_top__DOT__ub__DOT__merge__15__o)))));
    vlSelf->eq_top__DOT__ub__DOT__dma_new = __Vfunc_eq_top__DOT__ub__DOT__merge__15__Vfuncout;
    vlSelf->eq_top__DOT__ub__DOT__a_len = 0U;
    vlSelf->eq_top__DOT__ub__DOT__a_kind = 1U;
    if (eq_top__DOT__ub__DOT____VdfgExtracted_h1cf6f7f7__0) {
        vlSelf->eq_top__DOT__ub__DOT__a_kind = 0U;
    } else if ((1U == (0xffU & vlSelf->eq_top__DOT__ub__DOT__hdr))) {
        vlSelf->eq_top__DOT__ub__DOT__a_kind = 2U;
    } else if (eq_top__DOT__ub__DOT____VdfgExtracted_hb352ab87__0) {
        if (vlSelf->eq_top__DOT__ub__DOT__present) {
            if (eq_top__DOT__ub__DOT____VdfgExtracted_hbbabc5c8__0) {
                vlSelf->eq_top__DOT__ub__DOT__a_kind = 3U;
            }
        } else if (eq_top__DOT__ub__DOT____VdfgExtracted_he3bd112a__0) {
            if (eq_top__DOT__ub__DOT____VdfgExtracted_h04baae01__0) {
                vlSelf->eq_top__DOT__ub__DOT__a_kind = 6U;
            } else if (eq_top__DOT__ub__DOT____VdfgExtracted_h64ab3af2__0) {
                vlSelf->eq_top__DOT__ub__DOT__a_kind = 5U;
            } else if (eq_top__DOT__ub__DOT____VdfgExtracted_h8475cfbc__0) {
                vlSelf->eq_top__DOT__ub__DOT__a_kind = 7U;
            } else if (eq_top__DOT__ub__DOT____VdfgExtracted_h2d9dff55__0) {
                vlSelf->eq_top__DOT__ub__DOT__a_kind = 5U;
            }
        }
    }
    vlSelf->eq_top__DOT__ub__DOT__a_rb = 0U;
    vlSelf->eq_top__DOT__ub__DOT__a_bw = 0U;
    vlSelf->eq_top__DOT__ub__DOT__a_code = 7U;
    if ((1U & (~ (IData)(eq_top__DOT__ub__DOT____VdfgExtracted_h1cf6f7f7__0)))) {
        if ((1U == (0xffU & vlSelf->eq_top__DOT__ub__DOT__hdr))) {
            vlSelf->eq_top__DOT__ub__DOT__a_len = 0x1cU;
            vlSelf->eq_top__DOT__ub__DOT__a_rb = ((IData)(vlSelf->eq_top__DOT__ub__DOT__card)
                                                   ? 0x1fU
                                                   : 0x7fU);
            vlSelf->eq_top__DOT__ub__DOT__a_code = 5U;
        } else if (eq_top__DOT__ub__DOT____VdfgExtracted_hb352ab87__0) {
            if (vlSelf->eq_top__DOT__ub__DOT__present) {
                if (eq_top__DOT__ub__DOT____VdfgExtracted_hbbabc5c8__0) {
                    vlSelf->eq_top__DOT__ub__DOT__a_len = 3U;
                    vlSelf->eq_top__DOT__ub__DOT__a_code = 8U;
                } else {
                    vlSelf->eq_top__DOT__ub__DOT__a_code 
                        = ((9U == (0xffU & vlSelf->eq_top__DOT__ub__DOT__hdr))
                            ? 0xfeU : 0xfdU);
                }
            } else if (eq_top__DOT__ub__DOT____VdfgExtracted_he3bd112a__0) {
                if (eq_top__DOT__ub__DOT____VdfgExtracted_h04baae01__0) {
                    vlSelf->eq_top__DOT__ub__DOT__a_len = 7U;
                    vlSelf->eq_top__DOT__ub__DOT__a_code = 8U;
                } else if (eq_top__DOT__ub__DOT____VdfgExtracted_h64ab3af2__0) {
                    vlSelf->eq_top__DOT__ub__DOT__a_len = 2U;
                    vlSelf->eq_top__DOT__ub__DOT__a_code = 8U;
                } else if (eq_top__DOT__ub__DOT____VdfgExtracted_h8475cfbc__0) {
                    vlSelf->eq_top__DOT__ub__DOT__a_len = 0x82U;
                    vlSelf->eq_top__DOT__ub__DOT__a_code = 8U;
                } else if (eq_top__DOT__ub__DOT____VdfgExtracted_h2d9dff55__0) {
                    vlSelf->eq_top__DOT__ub__DOT__a_len = 3U;
                    vlSelf->eq_top__DOT__ub__DOT__a_code = 8U;
                } else if ((1U & (~ (IData)(eq_top__DOT__ub__DOT____VdfgExtracted_hd5bfcc44__0)))) {
                    if ((1U & (~ ((0xcU == (0xffU & vlSelf->eq_top__DOT__ub__DOT__hdr)) 
                                  & (IData)((0U != 
                                             (0xcU 
                                              & (IData)(vlSelf->eq_top__DOT__ub__DOT__fn)))))))) {
                        vlSelf->eq_top__DOT__ub__DOT__a_code 
                            = (((0xaU == (0xffU & vlSelf->eq_top__DOT__ub__DOT__hdr)) 
                                | ((0xbU == (0xffU 
                                             & vlSelf->eq_top__DOT__ub__DOT__hdr)) 
                                   | (0xcU == (0xffU 
                                               & vlSelf->eq_top__DOT__ub__DOT__hdr))))
                                ? 0xfeU : 0xfdU);
                    }
                }
            }
            if ((1U & (~ (IData)(vlSelf->eq_top__DOT__ub__DOT__present)))) {
                if (eq_top__DOT__ub__DOT____VdfgExtracted_he3bd112a__0) {
                    if ((1U & (~ (IData)(eq_top__DOT__ub__DOT____VdfgExtracted_h04baae01__0)))) {
                        if (eq_top__DOT__ub__DOT____VdfgExtracted_h64ab3af2__0) {
                            vlSelf->eq_top__DOT__ub__DOT__a_rb = 0x3aU;
                        } else if ((1U & (~ (IData)(eq_top__DOT__ub__DOT____VdfgExtracted_h8475cfbc__0)))) {
                            if (eq_top__DOT__ub__DOT____VdfgExtracted_h2d9dff55__0) {
                                vlSelf->eq_top__DOT__ub__DOT__a_rb = 0x3bU;
                            }
                        }
                    }
                }
            }
        }
        if ((1U != (0xffU & vlSelf->eq_top__DOT__ub__DOT__hdr))) {
            if (eq_top__DOT__ub__DOT____VdfgExtracted_hb352ab87__0) {
                if ((1U & (~ (IData)(vlSelf->eq_top__DOT__ub__DOT__present)))) {
                    if (eq_top__DOT__ub__DOT____VdfgExtracted_he3bd112a__0) {
                        if ((1U & (~ (IData)(eq_top__DOT__ub__DOT____VdfgExtracted_h04baae01__0)))) {
                            if ((1U & (~ (IData)(eq_top__DOT__ub__DOT____VdfgExtracted_h64ab3af2__0)))) {
                                if ((1U & (~ (IData)(eq_top__DOT__ub__DOT____VdfgExtracted_h8475cfbc__0)))) {
                                    if ((1U & (~ (IData)(eq_top__DOT__ub__DOT____VdfgExtracted_h2d9dff55__0)))) {
                                        if (eq_top__DOT__ub__DOT____VdfgExtracted_hd5bfcc44__0) {
                                            vlSelf->eq_top__DOT__ub__DOT__a_bw 
                                                = (2U 
                                                   < (IData)(vlSelf->eq_top__DOT__ub__DOT__plen));
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void Veq_top___024root___eval_nba(Veq_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Veq_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Veq_top___024root___eval_nba\n"); );
    // Body
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        Veq_top___024root___nba_sequent__TOP__0(vlSelf);
    }
}

void Veq_top___024root___eval_triggers__act(Veq_top___024root* vlSelf);

bool Veq_top___024root___eval_phase__act(Veq_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Veq_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Veq_top___024root___eval_phase__act\n"); );
    // Init
    VlTriggerVec<1> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    Veq_top___024root___eval_triggers__act(vlSelf);
    __VactExecute = vlSelf->__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelf->__VactTriggered, vlSelf->__VnbaTriggered);
        vlSelf->__VnbaTriggered.thisOr(vlSelf->__VactTriggered);
        Veq_top___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

bool Veq_top___024root___eval_phase__nba(Veq_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Veq_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Veq_top___024root___eval_phase__nba\n"); );
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelf->__VnbaTriggered.any();
    if (__VnbaExecute) {
        Veq_top___024root___eval_nba(vlSelf);
        vlSelf->__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Veq_top___024root___dump_triggers__ico(Veq_top___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Veq_top___024root___dump_triggers__nba(Veq_top___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Veq_top___024root___dump_triggers__act(Veq_top___024root* vlSelf);
#endif  // VL_DEBUG

void Veq_top___024root___eval(Veq_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Veq_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Veq_top___024root___eval\n"); );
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
            Veq_top___024root___dump_triggers__ico(vlSelf);
#endif
            VL_FATAL_MT("eq_top.sv", 2, "", "Input combinational region did not converge.");
        }
        __VicoIterCount = ((IData)(1U) + __VicoIterCount);
        __VicoContinue = 0U;
        if (Veq_top___024root___eval_phase__ico(vlSelf)) {
            __VicoContinue = 1U;
        }
        vlSelf->__VicoFirstIteration = 0U;
    }
    __VnbaIterCount = 0U;
    __VnbaContinue = 1U;
    while (__VnbaContinue) {
        if (VL_UNLIKELY((0x64U < __VnbaIterCount))) {
#ifdef VL_DEBUG
            Veq_top___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("eq_top.sv", 2, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelf->__VactIterCount = 0U;
        vlSelf->__VactContinue = 1U;
        while (vlSelf->__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelf->__VactIterCount))) {
#ifdef VL_DEBUG
                Veq_top___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("eq_top.sv", 2, "", "Active region did not converge.");
            }
            vlSelf->__VactIterCount = ((IData)(1U) 
                                       + vlSelf->__VactIterCount);
            vlSelf->__VactContinue = 0U;
            if (Veq_top___024root___eval_phase__act(vlSelf)) {
                vlSelf->__VactContinue = 1U;
            }
        }
        if (Veq_top___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void Veq_top___024root___eval_debug_assertions(Veq_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Veq_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Veq_top___024root___eval_debug_assertions\n"); );
    // Body
    if (VL_UNLIKELY((vlSelf->clk & 0xfeU))) {
        Verilated::overWidthError("clk");}
    if (VL_UNLIKELY((vlSelf->rst & 0xfeU))) {
        Verilated::overWidthError("rst");}
    if (VL_UNLIKELY((vlSelf->p_sel & 0xfeU))) {
        Verilated::overWidthError("p_sel");}
    if (VL_UNLIKELY((vlSelf->p_we & 0xfeU))) {
        Verilated::overWidthError("p_we");}
    if (VL_UNLIKELY((vlSelf->p_addr & 0xc0U))) {
        Verilated::overWidthError("p_addr");}
    if (VL_UNLIKELY((vlSelf->p_be & 0xf0U))) {
        Verilated::overWidthError("p_be");}
    if (VL_UNLIKELY((vlSelf->a_rd_ready & 0xfeU))) {
        Verilated::overWidthError("a_rd_ready");}
    if (VL_UNLIKELY((vlSelf->a_rd_valid & 0xfeU))) {
        Verilated::overWidthError("a_rd_valid");}
    if (VL_UNLIKELY((vlSelf->a_wr_ready & 0xfeU))) {
        Verilated::overWidthError("a_wr_ready");}
    if (VL_UNLIKELY((vlSelf->b_rd_ready & 0xfeU))) {
        Verilated::overWidthError("b_rd_ready");}
    if (VL_UNLIKELY((vlSelf->b_rd_valid & 0xfeU))) {
        Verilated::overWidthError("b_rd_valid");}
    if (VL_UNLIKELY((vlSelf->b_wr_ready & 0xfeU))) {
        Verilated::overWidthError("b_wr_ready");}
}
#endif  // VL_DEBUG
