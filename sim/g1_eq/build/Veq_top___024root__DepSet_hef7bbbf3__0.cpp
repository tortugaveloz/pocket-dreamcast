// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Veq_top.h for the primary calling header

#include "Veq_top__pch.h"
#include "Veq_top___024root.h"

VL_INLINE_OPT void Veq_top___024root___ico_sequent__TOP__0(Veq_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Veq_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Veq_top___024root___ico_sequent__TOP__0\n"); );
    // Body
    vlSelf->a_hit = ((6U == (IData)(vlSelf->p_raddr)) 
                     | ((0x20U == (IData)(vlSelf->p_raddr)) 
                        | ((0x21U == (IData)(vlSelf->p_raddr)) 
                           | ((0x22U == (IData)(vlSelf->p_raddr)) 
                              | ((0x23U == (IData)(vlSelf->p_raddr)) 
                                 | ((0x24U == (IData)(vlSelf->p_raddr)) 
                                    | ((0x25U == (IData)(vlSelf->p_raddr)) 
                                       | ((0x26U == (IData)(vlSelf->p_raddr)) 
                                          | ((0x27U 
                                              == (IData)(vlSelf->p_raddr)) 
                                             | ((0x101U 
                                                 == (IData)(vlSelf->p_raddr)) 
                                                | ((0x102U 
                                                    == (IData)(vlSelf->p_raddr)) 
                                                   | ((0x103U 
                                                       == (IData)(vlSelf->p_raddr)) 
                                                      | ((0x105U 
                                                          == (IData)(vlSelf->p_raddr)) 
                                                         | ((0x106U 
                                                             == (IData)(vlSelf->p_raddr)) 
                                                            | ((0x13bU 
                                                                == (IData)(vlSelf->p_raddr)) 
                                                               | ((0x13dU 
                                                                   == (IData)(vlSelf->p_raddr)) 
                                                                  | (0x13eU 
                                                                     == (IData)(vlSelf->p_raddr))))))))))))))))));
    vlSelf->eq_top__DOT__a__DOT____VdfgExtracted_h594646f7__0 
        = ((6U == (IData)(vlSelf->p_raddr)) | (0x27U 
                                               == (IData)(vlSelf->p_raddr)));
    vlSelf->b_hit = vlSelf->a_hit;
    vlSelf->a_rdata = 0U;
    if (vlSelf->eq_top__DOT__a__DOT____VdfgExtracted_h594646f7__0) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__status;
    } else if ((0x20U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__fq;
    } else if ((0x21U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__error;
    } else if ((0x22U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__ireason;
    } else if ((0x23U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__secnum;
    } else if ((0x24U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = (0xffU & (IData)(vlSelf->eq_top__DOT__a__DOT__cyl));
    } else if ((0x25U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = (0xffU & ((IData)(vlSelf->eq_top__DOT__a__DOT__cyl) 
                                    >> 8U));
    } else if ((0x26U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__drvsel;
    } else if ((0x101U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = (vlSelf->eq_top__DOT__a__DOT__dma_a 
                           << 5U);
    } else if ((0x102U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__dma_len;
    } else if ((0x103U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__dma_dir;
    } else if ((0x105U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__dma_en;
    } else if ((0x106U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__dma_busy;
    } else if ((0x13bU == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = 3U;
    } else if ((0x13dU == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = ((vlSelf->eq_top__DOT__a__DOT__dma_a 
                            << 5U) + vlSelf->eq_top__DOT__a__DOT__gd_shown);
    } else if ((0x13eU == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__gd_shown;
    }
    vlSelf->b_rdata = (((- (IData)((IData)(vlSelf->eq_top__DOT__a__DOT____VdfgExtracted_h594646f7__0))) 
                        & (IData)(vlSelf->eq_top__DOT__b__DOT__status)) 
                       | (((- (IData)((0x20U == (IData)(vlSelf->p_raddr)))) 
                           & (IData)(vlSelf->eq_top__DOT__b__DOT__fq)) 
                          | (((- (IData)((0x21U == (IData)(vlSelf->p_raddr)))) 
                              & (IData)(vlSelf->eq_top__DOT__b__DOT__error)) 
                             | (((- (IData)((0x22U 
                                             == (IData)(vlSelf->p_raddr)))) 
                                 & (IData)(vlSelf->eq_top__DOT__b__DOT__ireason)) 
                                | (((- (IData)((0x23U 
                                                == (IData)(vlSelf->p_raddr)))) 
                                    & (IData)(vlSelf->eq_top__DOT__b__DOT__secnum)) 
                                   | ((0xffU & ((- (IData)(
                                                           (0x24U 
                                                            == (IData)(vlSelf->p_raddr)))) 
                                                & (IData)(vlSelf->eq_top__DOT__b__DOT__cyl))) 
                                      | ((0xffU & (
                                                   (- (IData)(
                                                              (0x25U 
                                                               == (IData)(vlSelf->p_raddr)))) 
                                                   & ((IData)(vlSelf->eq_top__DOT__b__DOT__cyl) 
                                                      >> 8U))) 
                                         | (((- (IData)(
                                                        (0x26U 
                                                         == (IData)(vlSelf->p_raddr)))) 
                                             & (IData)(vlSelf->eq_top__DOT__b__DOT__drvsel)) 
                                            | (((- (IData)(
                                                           (0x101U 
                                                            == (IData)(vlSelf->p_raddr)))) 
                                                & (vlSelf->eq_top__DOT__b__DOT__dma_a 
                                                   << 5U)) 
                                               | (((- (IData)(
                                                              (0x102U 
                                                               == (IData)(vlSelf->p_raddr)))) 
                                                   & vlSelf->eq_top__DOT__b__DOT__dma_len) 
                                                  | (((- (IData)(
                                                                 (0x103U 
                                                                  == (IData)(vlSelf->p_raddr)))) 
                                                      & (IData)(vlSelf->eq_top__DOT__b__DOT__dma_dir)) 
                                                     | (((- (IData)(
                                                                    (0x105U 
                                                                     == (IData)(vlSelf->p_raddr)))) 
                                                         & (IData)(vlSelf->eq_top__DOT__b__DOT__dma_en)) 
                                                        | (((- (IData)(
                                                                       (0x106U 
                                                                        == (IData)(vlSelf->p_raddr)))) 
                                                            & (IData)(vlSelf->eq_top__DOT__b__DOT__dma_busy)) 
                                                           | ((3U 
                                                               & (- (IData)(
                                                                            (0x13bU 
                                                                             == (IData)(vlSelf->p_raddr))))) 
                                                              | (((- (IData)(
                                                                             (0x13dU 
                                                                              == (IData)(vlSelf->p_raddr)))) 
                                                                  & ((vlSelf->eq_top__DOT__b__DOT__dma_a 
                                                                      << 5U) 
                                                                     + vlSelf->eq_top__DOT__b__DOT__gd_shown)) 
                                                                 | ((- (IData)(
                                                                               (0x13eU 
                                                                                == (IData)(vlSelf->p_raddr)))) 
                                                                    & vlSelf->eq_top__DOT__b__DOT__gd_shown))))))))))))))));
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

VL_INLINE_OPT void Veq_top___024root___nba_sequent__TOP__0(Veq_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Veq_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Veq_top___024root___nba_sequent__TOP__0\n"); );
    // Init
    CData/*7:0*/ eq_top__DOT__a__DOT__cb0;
    eq_top__DOT__a__DOT__cb0 = 0;
    CData/*7:0*/ eq_top__DOT__a__DOT__cb1;
    eq_top__DOT__a__DOT__cb1 = 0;
    CData/*7:0*/ eq_top__DOT__a__DOT__unnamedblk1__DOT__opn;
    eq_top__DOT__a__DOT__unnamedblk1__DOT__opn = 0;
    CData/*7:0*/ eq_top__DOT__b__DOT__cb0;
    eq_top__DOT__b__DOT__cb0 = 0;
    CData/*7:0*/ eq_top__DOT__b__DOT__cb1;
    eq_top__DOT__b__DOT__cb1 = 0;
    CData/*7:0*/ eq_top__DOT__b__DOT__unnamedblk1__DOT__opn;
    eq_top__DOT__b__DOT__unnamedblk1__DOT__opn = 0;
    IData/*20:0*/ __Vtask_eq_top__DOT__a__DOT__start_fill__5__a;
    __Vtask_eq_top__DOT__a__DOT__start_fill__5__a = 0;
    CData/*6:0*/ __Vtask_eq_top__DOT__a__DOT__start_fill__5__beats;
    __Vtask_eq_top__DOT__a__DOT__start_fill__5__beats = 0;
    SData/*8:0*/ __Vtask_eq_top__DOT__a__DOT__present__8__words;
    __Vtask_eq_top__DOT__a__DOT__present__8__words = 0;
    SData/*8:0*/ __Vtask_eq_top__DOT__a__DOT__present__9__words;
    __Vtask_eq_top__DOT__a__DOT__present__9__words = 0;
    IData/*20:0*/ __Vtask_eq_top__DOT__a__DOT__start_fill__13__a;
    __Vtask_eq_top__DOT__a__DOT__start_fill__13__a = 0;
    IData/*20:0*/ __Vtask_eq_top__DOT__a__DOT__start_fill__15__a;
    __Vtask_eq_top__DOT__a__DOT__start_fill__15__a = 0;
    IData/*20:0*/ __Vtask_eq_top__DOT__b__DOT__start_fill__26__a;
    __Vtask_eq_top__DOT__b__DOT__start_fill__26__a = 0;
    CData/*6:0*/ __Vtask_eq_top__DOT__b__DOT__start_fill__26__beats;
    __Vtask_eq_top__DOT__b__DOT__start_fill__26__beats = 0;
    SData/*8:0*/ __Vtask_eq_top__DOT__b__DOT__present__29__words;
    __Vtask_eq_top__DOT__b__DOT__present__29__words = 0;
    SData/*8:0*/ __Vtask_eq_top__DOT__b__DOT__present__30__words;
    __Vtask_eq_top__DOT__b__DOT__present__30__words = 0;
    IData/*20:0*/ __Vtask_eq_top__DOT__b__DOT__start_fill__34__a;
    __Vtask_eq_top__DOT__b__DOT__start_fill__34__a = 0;
    IData/*20:0*/ __Vtask_eq_top__DOT__b__DOT__start_fill__36__a;
    __Vtask_eq_top__DOT__b__DOT__start_fill__36__a = 0;
    CData/*7:0*/ __Vdlyvdim0__eq_top__DOT__a__DOT__ff__v0;
    __Vdlyvdim0__eq_top__DOT__a__DOT__ff__v0 = 0;
    SData/*15:0*/ __Vdlyvval__eq_top__DOT__a__DOT__ff__v0;
    __Vdlyvval__eq_top__DOT__a__DOT__ff__v0 = 0;
    CData/*0:0*/ __Vdlyvset__eq_top__DOT__a__DOT__ff__v0;
    __Vdlyvset__eq_top__DOT__a__DOT__ff__v0 = 0;
    CData/*0:0*/ __Vdly__eq_top__DOT__a__DOT__inw_q;
    __Vdly__eq_top__DOT__a__DOT__inw_q = 0;
    CData/*0:0*/ __Vdly__a_rreq;
    __Vdly__a_rreq = 0;
    CData/*0:0*/ __Vdly__eq_top__DOT__a__DOT__br_busy;
    __Vdly__eq_top__DOT__a__DOT__br_busy = 0;
    CData/*0:0*/ __Vdly__eq_top__DOT__a__DOT__br_go;
    __Vdly__eq_top__DOT__a__DOT__br_go = 0;
    CData/*0:0*/ __Vdly__eq_top__DOT__a__DOT__dfin;
    __Vdly__eq_top__DOT__a__DOT__dfin = 0;
    CData/*4:0*/ __Vdly__eq_top__DOT__a__DOT__g;
    __Vdly__eq_top__DOT__a__DOT__g = 0;
    IData/*20:0*/ __Vdly__eq_top__DOT__a__DOT__dma_wa;
    __Vdly__eq_top__DOT__a__DOT__dma_wa = 0;
    CData/*0:0*/ __Vdly__eq_top__DOT__a__DOT__dma_go;
    __Vdly__eq_top__DOT__a__DOT__dma_go = 0;
    IData/*21:0*/ __Vdly__eq_top__DOT__a__DOT__gd_lend;
    __Vdly__eq_top__DOT__a__DOT__gd_lend = 0;
    CData/*0:0*/ __Vdly__eq_top__DOT__a__DOT__dflag;
    __Vdly__eq_top__DOT__a__DOT__dflag = 0;
    CData/*2:0*/ __Vdly__eq_top__DOT__a__DOT__pw;
    __Vdly__eq_top__DOT__a__DOT__pw = 0;
    SData/*8:0*/ __Vdly__eq_top__DOT__a__DOT__rp;
    __Vdly__eq_top__DOT__a__DOT__rp = 0;
    IData/*20:0*/ __Vdly__eq_top__DOT__a__DOT__br_a;
    __Vdly__eq_top__DOT__a__DOT__br_a = 0;
    CData/*0:0*/ __Vdly__eq_top__DOT__a__DOT__nw;
    __Vdly__eq_top__DOT__a__DOT__nw = 0;
    CData/*7:0*/ __Vdly__eq_top__DOT__a__DOT__dtype;
    __Vdly__eq_top__DOT__a__DOT__dtype = 0;
    CData/*7:0*/ __Vdly__eq_top__DOT__a__DOT__ntoc;
    __Vdly__eq_top__DOT__a__DOT__ntoc = 0;
    CData/*7:0*/ __Vdly__eq_top__DOT__a__DOT__nsess;
    __Vdly__eq_top__DOT__a__DOT__nsess = 0;
    SData/*8:0*/ __Vdly__eq_top__DOT__a__DOT__sbeat;
    __Vdly__eq_top__DOT__a__DOT__sbeat = 0;
    SData/*15:0*/ __Vdly__eq_top__DOT__a__DOT__scnt;
    __Vdly__eq_top__DOT__a__DOT__scnt = 0;
    IData/*23:0*/ __Vdly__eq_top__DOT__a__DOT__fad;
    __Vdly__eq_top__DOT__a__DOT__fad = 0;
    CData/*0:0*/ __Vdly__eq_top__DOT__a__DOT__k_sect;
    __Vdly__eq_top__DOT__a__DOT__k_sect = 0;
    IData/*20:0*/ __Vdly__eq_top__DOT__a__DOT__fa;
    __Vdly__eq_top__DOT__a__DOT__fa = 0;
    CData/*6:0*/ __Vdly__eq_top__DOT__a__DOT__fleft;
    __Vdly__eq_top__DOT__a__DOT__fleft = 0;
    SData/*8:0*/ __Vdly__eq_top__DOT__a__DOT__wp;
    __Vdly__eq_top__DOT__a__DOT__wp = 0;
    CData/*2:0*/ __Vdly__eq_top__DOT__a__DOT__fw;
    __Vdly__eq_top__DOT__a__DOT__fw = 0;
    CData/*7:0*/ __Vdlyvdim0__eq_top__DOT__b__DOT__ff__v0;
    __Vdlyvdim0__eq_top__DOT__b__DOT__ff__v0 = 0;
    SData/*15:0*/ __Vdlyvval__eq_top__DOT__b__DOT__ff__v0;
    __Vdlyvval__eq_top__DOT__b__DOT__ff__v0 = 0;
    CData/*0:0*/ __Vdlyvset__eq_top__DOT__b__DOT__ff__v0;
    __Vdlyvset__eq_top__DOT__b__DOT__ff__v0 = 0;
    CData/*0:0*/ __Vdly__eq_top__DOT__b__DOT__inw_q;
    __Vdly__eq_top__DOT__b__DOT__inw_q = 0;
    CData/*0:0*/ __Vdly__b_rreq;
    __Vdly__b_rreq = 0;
    CData/*0:0*/ __Vdly__eq_top__DOT__b__DOT__br_busy;
    __Vdly__eq_top__DOT__b__DOT__br_busy = 0;
    CData/*0:0*/ __Vdly__eq_top__DOT__b__DOT__br_go;
    __Vdly__eq_top__DOT__b__DOT__br_go = 0;
    CData/*0:0*/ __Vdly__eq_top__DOT__b__DOT__dfin;
    __Vdly__eq_top__DOT__b__DOT__dfin = 0;
    CData/*4:0*/ __Vdly__eq_top__DOT__b__DOT__g;
    __Vdly__eq_top__DOT__b__DOT__g = 0;
    IData/*20:0*/ __Vdly__eq_top__DOT__b__DOT__dma_wa;
    __Vdly__eq_top__DOT__b__DOT__dma_wa = 0;
    CData/*0:0*/ __Vdly__eq_top__DOT__b__DOT__dma_go;
    __Vdly__eq_top__DOT__b__DOT__dma_go = 0;
    IData/*21:0*/ __Vdly__eq_top__DOT__b__DOT__gd_lend;
    __Vdly__eq_top__DOT__b__DOT__gd_lend = 0;
    CData/*0:0*/ __Vdly__eq_top__DOT__b__DOT__dflag;
    __Vdly__eq_top__DOT__b__DOT__dflag = 0;
    CData/*2:0*/ __Vdly__eq_top__DOT__b__DOT__pw;
    __Vdly__eq_top__DOT__b__DOT__pw = 0;
    SData/*8:0*/ __Vdly__eq_top__DOT__b__DOT__rp;
    __Vdly__eq_top__DOT__b__DOT__rp = 0;
    IData/*20:0*/ __Vdly__eq_top__DOT__b__DOT__br_a;
    __Vdly__eq_top__DOT__b__DOT__br_a = 0;
    CData/*0:0*/ __Vdly__eq_top__DOT__b__DOT__nw;
    __Vdly__eq_top__DOT__b__DOT__nw = 0;
    CData/*7:0*/ __Vdly__eq_top__DOT__b__DOT__dtype;
    __Vdly__eq_top__DOT__b__DOT__dtype = 0;
    CData/*7:0*/ __Vdly__eq_top__DOT__b__DOT__ntoc;
    __Vdly__eq_top__DOT__b__DOT__ntoc = 0;
    CData/*7:0*/ __Vdly__eq_top__DOT__b__DOT__nsess;
    __Vdly__eq_top__DOT__b__DOT__nsess = 0;
    SData/*8:0*/ __Vdly__eq_top__DOT__b__DOT__sbeat;
    __Vdly__eq_top__DOT__b__DOT__sbeat = 0;
    SData/*15:0*/ __Vdly__eq_top__DOT__b__DOT__scnt;
    __Vdly__eq_top__DOT__b__DOT__scnt = 0;
    IData/*23:0*/ __Vdly__eq_top__DOT__b__DOT__fad;
    __Vdly__eq_top__DOT__b__DOT__fad = 0;
    CData/*0:0*/ __Vdly__eq_top__DOT__b__DOT__k_sect;
    __Vdly__eq_top__DOT__b__DOT__k_sect = 0;
    IData/*20:0*/ __Vdly__eq_top__DOT__b__DOT__fa;
    __Vdly__eq_top__DOT__b__DOT__fa = 0;
    CData/*6:0*/ __Vdly__eq_top__DOT__b__DOT__fleft;
    __Vdly__eq_top__DOT__b__DOT__fleft = 0;
    SData/*8:0*/ __Vdly__eq_top__DOT__b__DOT__wp;
    __Vdly__eq_top__DOT__b__DOT__wp = 0;
    CData/*2:0*/ __Vdly__eq_top__DOT__b__DOT__fw;
    __Vdly__eq_top__DOT__b__DOT__fw = 0;
    // Body
    __Vdlyvset__eq_top__DOT__b__DOT__ff__v0 = 0U;
    __Vdlyvset__eq_top__DOT__a__DOT__ff__v0 = 0U;
    __Vdly__eq_top__DOT__b__DOT__br_busy = vlSelf->eq_top__DOT__b__DOT__br_busy;
    __Vdly__b_rreq = vlSelf->b_rreq;
    __Vdly__eq_top__DOT__a__DOT__br_busy = vlSelf->eq_top__DOT__a__DOT__br_busy;
    __Vdly__a_rreq = vlSelf->a_rreq;
    __Vdly__eq_top__DOT__b__DOT__fw = vlSelf->eq_top__DOT__b__DOT__fw;
    __Vdly__eq_top__DOT__b__DOT__fleft = vlSelf->eq_top__DOT__b__DOT__fleft;
    __Vdly__eq_top__DOT__b__DOT__fa = vlSelf->eq_top__DOT__b__DOT__fa;
    __Vdly__eq_top__DOT__b__DOT__k_sect = vlSelf->eq_top__DOT__b__DOT__k_sect;
    __Vdly__eq_top__DOT__b__DOT__fad = vlSelf->eq_top__DOT__b__DOT__fad;
    __Vdly__eq_top__DOT__b__DOT__scnt = vlSelf->eq_top__DOT__b__DOT__scnt;
    __Vdly__eq_top__DOT__b__DOT__nsess = vlSelf->eq_top__DOT__b__DOT__nsess;
    __Vdly__eq_top__DOT__b__DOT__ntoc = vlSelf->eq_top__DOT__b__DOT__ntoc;
    __Vdly__eq_top__DOT__b__DOT__dtype = vlSelf->eq_top__DOT__b__DOT__dtype;
    __Vdly__eq_top__DOT__b__DOT__nw = vlSelf->eq_top__DOT__b__DOT__nw;
    __Vdly__eq_top__DOT__b__DOT__br_a = vlSelf->eq_top__DOT__b__DOT__br_a;
    __Vdly__eq_top__DOT__b__DOT__rp = vlSelf->eq_top__DOT__b__DOT__rp;
    __Vdly__eq_top__DOT__b__DOT__pw = vlSelf->eq_top__DOT__b__DOT__pw;
    __Vdly__eq_top__DOT__b__DOT__dflag = vlSelf->eq_top__DOT__b__DOT__dflag;
    __Vdly__eq_top__DOT__b__DOT__dma_go = vlSelf->eq_top__DOT__b__DOT__dma_go;
    __Vdly__eq_top__DOT__b__DOT__dma_wa = vlSelf->eq_top__DOT__b__DOT__dma_wa;
    __Vdly__eq_top__DOT__b__DOT__dfin = vlSelf->eq_top__DOT__b__DOT__dfin;
    __Vdly__eq_top__DOT__b__DOT__br_go = vlSelf->eq_top__DOT__b__DOT__br_go;
    __Vdly__eq_top__DOT__a__DOT__fw = vlSelf->eq_top__DOT__a__DOT__fw;
    __Vdly__eq_top__DOT__a__DOT__fleft = vlSelf->eq_top__DOT__a__DOT__fleft;
    __Vdly__eq_top__DOT__a__DOT__fa = vlSelf->eq_top__DOT__a__DOT__fa;
    __Vdly__eq_top__DOT__a__DOT__k_sect = vlSelf->eq_top__DOT__a__DOT__k_sect;
    __Vdly__eq_top__DOT__a__DOT__fad = vlSelf->eq_top__DOT__a__DOT__fad;
    __Vdly__eq_top__DOT__a__DOT__scnt = vlSelf->eq_top__DOT__a__DOT__scnt;
    __Vdly__eq_top__DOT__a__DOT__nsess = vlSelf->eq_top__DOT__a__DOT__nsess;
    __Vdly__eq_top__DOT__a__DOT__ntoc = vlSelf->eq_top__DOT__a__DOT__ntoc;
    __Vdly__eq_top__DOT__a__DOT__dtype = vlSelf->eq_top__DOT__a__DOT__dtype;
    __Vdly__eq_top__DOT__a__DOT__nw = vlSelf->eq_top__DOT__a__DOT__nw;
    __Vdly__eq_top__DOT__a__DOT__br_a = vlSelf->eq_top__DOT__a__DOT__br_a;
    __Vdly__eq_top__DOT__a__DOT__rp = vlSelf->eq_top__DOT__a__DOT__rp;
    __Vdly__eq_top__DOT__a__DOT__pw = vlSelf->eq_top__DOT__a__DOT__pw;
    __Vdly__eq_top__DOT__a__DOT__dflag = vlSelf->eq_top__DOT__a__DOT__dflag;
    __Vdly__eq_top__DOT__a__DOT__dma_go = vlSelf->eq_top__DOT__a__DOT__dma_go;
    __Vdly__eq_top__DOT__a__DOT__dma_wa = vlSelf->eq_top__DOT__a__DOT__dma_wa;
    __Vdly__eq_top__DOT__a__DOT__dfin = vlSelf->eq_top__DOT__a__DOT__dfin;
    __Vdly__eq_top__DOT__a__DOT__br_go = vlSelf->eq_top__DOT__a__DOT__br_go;
    __Vdly__eq_top__DOT__b__DOT__sbeat = vlSelf->eq_top__DOT__b__DOT__sbeat;
    __Vdly__eq_top__DOT__a__DOT__sbeat = vlSelf->eq_top__DOT__a__DOT__sbeat;
    __Vdly__eq_top__DOT__b__DOT__g = vlSelf->eq_top__DOT__b__DOT__g;
    __Vdly__eq_top__DOT__a__DOT__g = vlSelf->eq_top__DOT__a__DOT__g;
    __Vdly__eq_top__DOT__b__DOT__gd_lend = vlSelf->eq_top__DOT__b__DOT__gd_lend;
    __Vdly__eq_top__DOT__a__DOT__gd_lend = vlSelf->eq_top__DOT__a__DOT__gd_lend;
    __Vdly__eq_top__DOT__b__DOT__wp = vlSelf->eq_top__DOT__b__DOT__wp;
    __Vdly__eq_top__DOT__a__DOT__wp = vlSelf->eq_top__DOT__a__DOT__wp;
    __Vdly__eq_top__DOT__b__DOT__inw_q = vlSelf->eq_top__DOT__b__DOT__inw_q;
    __Vdly__eq_top__DOT__a__DOT__inw_q = vlSelf->eq_top__DOT__a__DOT__inw_q;
    if (vlSelf->eq_top__DOT__b__DOT__ff_we) {
        __Vdlyvval__eq_top__DOT__b__DOT__ff__v0 = vlSelf->eq_top__DOT__b__DOT__ff_wd;
        __Vdlyvset__eq_top__DOT__b__DOT__ff__v0 = 1U;
        __Vdlyvdim0__eq_top__DOT__b__DOT__ff__v0 = 
            (0xffU & (IData)(vlSelf->eq_top__DOT__b__DOT__wp));
    }
    if (vlSelf->eq_top__DOT__a__DOT__ff_we) {
        __Vdlyvval__eq_top__DOT__a__DOT__ff__v0 = vlSelf->eq_top__DOT__a__DOT__ff_wd;
        __Vdlyvset__eq_top__DOT__a__DOT__ff__v0 = 1U;
        __Vdlyvdim0__eq_top__DOT__a__DOT__ff__v0 = 
            (0xffU & (IData)(vlSelf->eq_top__DOT__a__DOT__wp));
    }
    __Vdly__eq_top__DOT__b__DOT__inw_q = ((0xffffffU 
                                           & (vlSelf->eq_top__DOT__b__DOT__fad 
                                              - vlSelf->eq_top__DOT__b__DOT__win_lo)) 
                                          < (IData)(vlSelf->eq_top__DOT__b__DOT__win_n));
    __Vdly__eq_top__DOT__a__DOT__inw_q = ((0xffffffU 
                                           & (vlSelf->eq_top__DOT__a__DOT__fad 
                                              - vlSelf->eq_top__DOT__a__DOT__win_lo)) 
                                          < (IData)(vlSelf->eq_top__DOT__a__DOT__win_n));
    vlSelf->eq_top__DOT__b__DOT__rbase = (0x7ffffU 
                                          & ((IData)(0x126U) 
                                             * (0x3ffU 
                                                & vlSelf->eq_top__DOT__b__DOT__fad)));
    vlSelf->eq_top__DOT__a__DOT__rbase = (0x7ffffU 
                                          & ((IData)(0x126U) 
                                             * (0x3ffU 
                                                & vlSelf->eq_top__DOT__a__DOT__fad)));
    vlSelf->eq_top__DOT__b__DOT__fq = vlSelf->eq_top__DOT__b__DOT__ff
        [(0xffU & (IData)(vlSelf->eq_top__DOT__b__DOT__rp))];
    vlSelf->eq_top__DOT__a__DOT__fq = vlSelf->eq_top__DOT__a__DOT__ff
        [(0xffU & (IData)(vlSelf->eq_top__DOT__a__DOT__rp))];
    if (__Vdlyvset__eq_top__DOT__b__DOT__ff__v0) {
        vlSelf->eq_top__DOT__b__DOT__ff[__Vdlyvdim0__eq_top__DOT__b__DOT__ff__v0] 
            = __Vdlyvval__eq_top__DOT__b__DOT__ff__v0;
    }
    if (__Vdlyvset__eq_top__DOT__a__DOT__ff__v0) {
        vlSelf->eq_top__DOT__a__DOT__ff[__Vdlyvdim0__eq_top__DOT__a__DOT__ff__v0] 
            = __Vdlyvval__eq_top__DOT__a__DOT__ff__v0;
    }
    vlSelf->b_dreq = 0U;
    vlSelf->b_idma = 0U;
    __Vdly__eq_top__DOT__b__DOT__br_go = 0U;
    __Vdly__eq_top__DOT__b__DOT__dfin = ((0U == (vlSelf->eq_top__DOT__b__DOT__dma_len 
                                                 >> 0x19U)) 
                                         & ((vlSelf->eq_top__DOT__b__DOT__gd_lend 
                                             << 3U) 
                                            >= (0x1ffffffU 
                                                & vlSelf->eq_top__DOT__b__DOT__dma_len)));
    if (vlSelf->eq_top__DOT__a__DOT__w_v) {
        if ((6U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
            if ((0x21U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                if ((0x22U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                    if ((0x23U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                        if ((0x24U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                            if ((0x25U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                if ((0x26U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                    if ((0x101U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                        if ((0x102U 
                                             != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                            if ((0x103U 
                                                 == (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                                vlSelf->eq_top__DOT__b__DOT__dma_dir 
                                                    = 
                                                    (1U 
                                                     & vlSelf->eq_top__DOT__a__DOT__w_data);
                                                vlSelf->eq_top__DOT__a__DOT__dma_dir 
                                                    = 
                                                    (1U 
                                                     & vlSelf->eq_top__DOT__a__DOT__w_data);
                                            }
                                        }
                                    }
                                    if ((0x101U == (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                        vlSelf->eq_top__DOT__b__DOT__dma_a 
                                            = (0xffffffU 
                                               & (vlSelf->eq_top__DOT__a__DOT__w_data 
                                                  >> 5U));
                                        vlSelf->eq_top__DOT__a__DOT__dma_a 
                                            = (0xffffffU 
                                               & (vlSelf->eq_top__DOT__a__DOT__w_data 
                                                  >> 5U));
                                    }
                                }
                                if ((0x26U == (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                    vlSelf->eq_top__DOT__b__DOT__drvsel 
                                        = (0xffU & vlSelf->eq_top__DOT__a__DOT__w_data);
                                    vlSelf->eq_top__DOT__a__DOT__drvsel 
                                        = (0xffU & vlSelf->eq_top__DOT__a__DOT__w_data);
                                }
                            }
                        }
                    }
                }
            }
        }
        if ((6U == (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
            if ((1U & (IData)(vlSelf->eq_top__DOT__a__DOT__w_be))) {
                vlSelf->eq_top__DOT__b__DOT__nien = 
                    (1U & (vlSelf->eq_top__DOT__a__DOT__w_data 
                           >> 1U));
                vlSelf->eq_top__DOT__a__DOT__nien = 
                    (1U & (vlSelf->eq_top__DOT__a__DOT__w_data 
                           >> 1U));
                if ((4U & vlSelf->eq_top__DOT__a__DOT__w_data)) {
                    __Vdly__eq_top__DOT__b__DOT__g = 0U;
                    vlSelf->eq_top__DOT__b__DOT__status = 0U;
                    vlSelf->eq_top__DOT__b__DOT__intrq = 0U;
                    vlSelf->eq_top__DOT__b__DOT__ireason = 0U;
                }
            }
        } else if ((0x21U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
            if ((0x22U == (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                vlSelf->eq_top__DOT__b__DOT__ireason 
                    = (0xffU & vlSelf->eq_top__DOT__a__DOT__w_data);
            } else if ((0x23U == (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                vlSelf->eq_top__DOT__b__DOT__secnum 
                    = (0xffU & vlSelf->eq_top__DOT__a__DOT__w_data);
            } else if ((0x24U == (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                vlSelf->eq_top__DOT__b__DOT__cyl = 
                    ((0xff00U & (IData)(vlSelf->eq_top__DOT__b__DOT__cyl)) 
                     | (0xffU & vlSelf->eq_top__DOT__a__DOT__w_data));
            } else if ((0x25U == (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                vlSelf->eq_top__DOT__b__DOT__cyl = 
                    ((0xffU & (IData)(vlSelf->eq_top__DOT__b__DOT__cyl)) 
                     | (0xff00U & (vlSelf->eq_top__DOT__a__DOT__w_data 
                                   << 8U)));
            } else if ((0x26U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                if ((0x101U == (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                    __Vdly__eq_top__DOT__b__DOT__dma_wa 
                        = (0x1ffffcU & (vlSelf->eq_top__DOT__a__DOT__w_data 
                                        >> 3U));
                } else if ((0x102U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                    if ((0x103U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                        if ((0x105U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                            if ((0x106U == (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                if ((vlSelf->eq_top__DOT__a__DOT__w_data 
                                     & (IData)(vlSelf->eq_top__DOT__b__DOT__dma_en))) {
                                    __Vdly__eq_top__DOT__b__DOT__dma_go = 1U;
                                    __Vdly__eq_top__DOT__b__DOT__gd_lend = 0U;
                                }
                            } else if ((0x27U == (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                vlSelf->eq_top__DOT__b__DOT__intrq = 0U;
                                __Vdly__eq_top__DOT__b__DOT__dflag 
                                    = (1U & (IData)(vlSelf->eq_top__DOT__b__DOT__feat));
                                vlSelf->eq_top__DOT__b__DOT__status = 0x80U;
                                if ((0xa0U == (0xffU 
                                               & vlSelf->eq_top__DOT__a__DOT__w_data))) {
                                    vlSelf->eq_top__DOT__b__DOT__ireason = 1U;
                                    __Vdly__eq_top__DOT__b__DOT__pw = 0U;
                                    vlSelf->eq_top__DOT__b__DOT__status = 0x58U;
                                    __Vdly__eq_top__DOT__b__DOT__g = 1U;
                                } else if ((0xefU == 
                                            (0xffU 
                                             & vlSelf->eq_top__DOT__a__DOT__w_data))) {
                                    if ((3U == (IData)(vlSelf->eq_top__DOT__b__DOT__feat))) {
                                        vlSelf->eq_top__DOT__b__DOT__error = 0U;
                                        vlSelf->eq_top__DOT__b__DOT__status = 0x50U;
                                    } else {
                                        vlSelf->eq_top__DOT__b__DOT__error = 4U;
                                        vlSelf->eq_top__DOT__b__DOT__status = 0x51U;
                                    }
                                    vlSelf->eq_top__DOT__b__DOT__intrq = 1U;
                                } else {
                                    vlSelf->eq_top__DOT__b__DOT__error = 4U;
                                    vlSelf->eq_top__DOT__b__DOT__status = 0x51U;
                                    vlSelf->eq_top__DOT__b__DOT__intrq = 1U;
                                }
                            } else if ((0x20U == (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                if ((1U == (IData)(vlSelf->eq_top__DOT__b__DOT__g))) {
                                    vlSelf->eq_top__DOT__b__DOT____Vlvbound_h6dc1c0af__0 
                                        = (0xffffU 
                                           & vlSelf->eq_top__DOT__a__DOT__w_data);
                                    if ((0x5fU >= (0x7fU 
                                                   & VL_SHIFTL_III(7,32,32, (IData)(vlSelf->eq_top__DOT__b__DOT__pw), 4U)))) {
                                        VL_ASSIGNSEL_WI(96,16,
                                                        (0x7fU 
                                                         & VL_SHIFTL_III(7,32,32, (IData)(vlSelf->eq_top__DOT__b__DOT__pw), 4U)), vlSelf->eq_top__DOT__b__DOT__pkt, vlSelf->eq_top__DOT__b__DOT____Vlvbound_h6dc1c0af__0);
                                    }
                                    __Vdly__eq_top__DOT__b__DOT__pw 
                                        = (7U & ((IData)(1U) 
                                                 + (IData)(vlSelf->eq_top__DOT__b__DOT__pw)));
                                    if ((5U == (IData)(vlSelf->eq_top__DOT__b__DOT__pw))) {
                                        vlSelf->eq_top__DOT__b__DOT__status = 0xd0U;
                                        __Vdly__eq_top__DOT__b__DOT__g = 2U;
                                    }
                                } else if ((8U == (IData)(vlSelf->eq_top__DOT__b__DOT__g))) {
                                    __Vdly__eq_top__DOT__b__DOT__rp 
                                        = (0x1ffU & 
                                           ((IData)(1U) 
                                            + (IData)(vlSelf->eq_top__DOT__b__DOT__rp)));
                                    if (((0x1ffU & 
                                          ((IData)(1U) 
                                           + (IData)(vlSelf->eq_top__DOT__b__DOT__rp))) 
                                         == (IData)(vlSelf->eq_top__DOT__b__DOT__fl))) {
                                        vlSelf->eq_top__DOT__b__DOT__status = 0xd0U;
                                        vlSelf->eq_top__DOT__b__DOT__error = 0U;
                                        vlSelf->eq_top__DOT__b__DOT__ireason = 3U;
                                        vlSelf->eq_top__DOT__b__DOT__intrq = 1U;
                                        __Vdly__eq_top__DOT__b__DOT__g = 0U;
                                        vlSelf->eq_top__DOT__b__DOT__status = 0x40U;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (vlSelf->p_rdone) {
        if ((0x27U == (IData)(vlSelf->p_raddr))) {
            vlSelf->eq_top__DOT__b__DOT__intrq = 0U;
        }
        if (((0x20U == (IData)(vlSelf->p_raddr)) & 
             (7U == (IData)(vlSelf->eq_top__DOT__b__DOT__g)))) {
            __Vdly__eq_top__DOT__b__DOT__rp = (0x1ffU 
                                               & ((IData)(1U) 
                                                  + (IData)(vlSelf->eq_top__DOT__b__DOT__rp)));
            if (((0x1ffU & ((IData)(1U) + (IData)(vlSelf->eq_top__DOT__b__DOT__rp))) 
                 == (IData)(vlSelf->eq_top__DOT__b__DOT__fl))) {
                vlSelf->eq_top__DOT__b__DOT__status = 0xd0U;
                __Vdly__eq_top__DOT__b__DOT__g = 9U;
            }
        }
    }
    if (vlSelf->eq_top__DOT__a__DOT__w_v) {
        if ((6U == (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
            if ((1U & (IData)(vlSelf->eq_top__DOT__a__DOT__w_be))) {
                if ((4U & vlSelf->eq_top__DOT__a__DOT__w_data)) {
                    __Vdly__eq_top__DOT__a__DOT__g = 0U;
                    vlSelf->eq_top__DOT__a__DOT__status = 0U;
                    vlSelf->eq_top__DOT__a__DOT__intrq = 0U;
                    vlSelf->eq_top__DOT__a__DOT__ireason = 0U;
                }
            }
        } else if ((0x21U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
            if ((0x22U == (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                vlSelf->eq_top__DOT__a__DOT__ireason 
                    = (0xffU & vlSelf->eq_top__DOT__a__DOT__w_data);
            } else if ((0x23U == (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                vlSelf->eq_top__DOT__a__DOT__secnum 
                    = (0xffU & vlSelf->eq_top__DOT__a__DOT__w_data);
            } else if ((0x24U == (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                vlSelf->eq_top__DOT__a__DOT__cyl = 
                    ((0xff00U & (IData)(vlSelf->eq_top__DOT__a__DOT__cyl)) 
                     | (0xffU & vlSelf->eq_top__DOT__a__DOT__w_data));
            } else if ((0x25U == (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                vlSelf->eq_top__DOT__a__DOT__cyl = 
                    ((0xffU & (IData)(vlSelf->eq_top__DOT__a__DOT__cyl)) 
                     | (0xff00U & (vlSelf->eq_top__DOT__a__DOT__w_data 
                                   << 8U)));
            } else if ((0x26U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                if ((0x101U == (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                    __Vdly__eq_top__DOT__a__DOT__dma_wa 
                        = (0x1ffffcU & (vlSelf->eq_top__DOT__a__DOT__w_data 
                                        >> 3U));
                } else if ((0x102U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                    if ((0x103U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                        if ((0x105U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                            if ((0x106U == (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                if ((vlSelf->eq_top__DOT__a__DOT__w_data 
                                     & (IData)(vlSelf->eq_top__DOT__a__DOT__dma_en))) {
                                    __Vdly__eq_top__DOT__a__DOT__dma_go = 1U;
                                    __Vdly__eq_top__DOT__a__DOT__gd_lend = 0U;
                                }
                            } else if ((0x27U == (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                vlSelf->eq_top__DOT__a__DOT__intrq = 0U;
                                __Vdly__eq_top__DOT__a__DOT__dflag 
                                    = (1U & (IData)(vlSelf->eq_top__DOT__a__DOT__feat));
                                vlSelf->eq_top__DOT__a__DOT__status = 0x80U;
                                if ((0xa0U == (0xffU 
                                               & vlSelf->eq_top__DOT__a__DOT__w_data))) {
                                    vlSelf->eq_top__DOT__a__DOT__ireason = 1U;
                                    __Vdly__eq_top__DOT__a__DOT__pw = 0U;
                                    vlSelf->eq_top__DOT__a__DOT__status = 0x58U;
                                    __Vdly__eq_top__DOT__a__DOT__g = 1U;
                                } else if ((0xefU == 
                                            (0xffU 
                                             & vlSelf->eq_top__DOT__a__DOT__w_data))) {
                                    if ((3U == (IData)(vlSelf->eq_top__DOT__a__DOT__feat))) {
                                        vlSelf->eq_top__DOT__a__DOT__error = 0U;
                                        vlSelf->eq_top__DOT__a__DOT__status = 0x50U;
                                    } else {
                                        vlSelf->eq_top__DOT__a__DOT__error = 4U;
                                        vlSelf->eq_top__DOT__a__DOT__status = 0x51U;
                                    }
                                    vlSelf->eq_top__DOT__a__DOT__intrq = 1U;
                                } else {
                                    vlSelf->eq_top__DOT__a__DOT__error = 4U;
                                    vlSelf->eq_top__DOT__a__DOT__status = 0x51U;
                                    vlSelf->eq_top__DOT__a__DOT__intrq = 1U;
                                }
                            } else if ((0x20U == (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                if ((1U == (IData)(vlSelf->eq_top__DOT__a__DOT__g))) {
                                    vlSelf->eq_top__DOT__a__DOT____Vlvbound_h6dc1c0af__0 
                                        = (0xffffU 
                                           & vlSelf->eq_top__DOT__a__DOT__w_data);
                                    if ((0x5fU >= (0x7fU 
                                                   & VL_SHIFTL_III(7,32,32, (IData)(vlSelf->eq_top__DOT__a__DOT__pw), 4U)))) {
                                        VL_ASSIGNSEL_WI(96,16,
                                                        (0x7fU 
                                                         & VL_SHIFTL_III(7,32,32, (IData)(vlSelf->eq_top__DOT__a__DOT__pw), 4U)), vlSelf->eq_top__DOT__a__DOT__pkt, vlSelf->eq_top__DOT__a__DOT____Vlvbound_h6dc1c0af__0);
                                    }
                                    __Vdly__eq_top__DOT__a__DOT__pw 
                                        = (7U & ((IData)(1U) 
                                                 + (IData)(vlSelf->eq_top__DOT__a__DOT__pw)));
                                    if ((5U == (IData)(vlSelf->eq_top__DOT__a__DOT__pw))) {
                                        vlSelf->eq_top__DOT__a__DOT__status = 0xd0U;
                                        __Vdly__eq_top__DOT__a__DOT__g = 2U;
                                    }
                                } else if ((8U == (IData)(vlSelf->eq_top__DOT__a__DOT__g))) {
                                    __Vdly__eq_top__DOT__a__DOT__rp 
                                        = (0x1ffU & 
                                           ((IData)(1U) 
                                            + (IData)(vlSelf->eq_top__DOT__a__DOT__rp)));
                                    if (((0x1ffU & 
                                          ((IData)(1U) 
                                           + (IData)(vlSelf->eq_top__DOT__a__DOT__rp))) 
                                         == (IData)(vlSelf->eq_top__DOT__a__DOT__fl))) {
                                        vlSelf->eq_top__DOT__a__DOT__status = 0xd0U;
                                        vlSelf->eq_top__DOT__a__DOT__error = 0U;
                                        vlSelf->eq_top__DOT__a__DOT__ireason = 3U;
                                        vlSelf->eq_top__DOT__a__DOT__intrq = 1U;
                                        __Vdly__eq_top__DOT__a__DOT__g = 0U;
                                        vlSelf->eq_top__DOT__a__DOT__status = 0x40U;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (vlSelf->p_rdone) {
        if ((0x27U == (IData)(vlSelf->p_raddr))) {
            vlSelf->eq_top__DOT__a__DOT__intrq = 0U;
        }
        if (((0x20U == (IData)(vlSelf->p_raddr)) & 
             (7U == (IData)(vlSelf->eq_top__DOT__a__DOT__g)))) {
            __Vdly__eq_top__DOT__a__DOT__rp = (0x1ffU 
                                               & ((IData)(1U) 
                                                  + (IData)(vlSelf->eq_top__DOT__a__DOT__rp)));
            if (((0x1ffU & ((IData)(1U) + (IData)(vlSelf->eq_top__DOT__a__DOT__rp))) 
                 == (IData)(vlSelf->eq_top__DOT__a__DOT__fl))) {
                vlSelf->eq_top__DOT__a__DOT__status = 0xd0U;
                __Vdly__eq_top__DOT__a__DOT__g = 9U;
            }
        }
    }
    if ((((IData)(vlSelf->disc_present) & (~ (IData)(vlSelf->eq_top__DOT__b__DOT__pres_q))) 
         & (0U == (IData)(vlSelf->eq_top__DOT__b__DOT__g)))) {
        __Vdly__eq_top__DOT__b__DOT__br_go = 1U;
        __Vdly__eq_top__DOT__b__DOT__br_a = 0xffe80U;
        __Vdly__eq_top__DOT__b__DOT__g = 0x11U;
    }
    if ((0xaU != (IData)(vlSelf->eq_top__DOT__b__DOT__g))) {
        __Vdly__eq_top__DOT__b__DOT__nw = 0U;
    }
    if ((0x10U & (IData)(vlSelf->eq_top__DOT__b__DOT__g))) {
        if ((1U & (~ ((IData)(vlSelf->eq_top__DOT__b__DOT__g) 
                      >> 3U)))) {
            if ((1U & (~ ((IData)(vlSelf->eq_top__DOT__b__DOT__g) 
                          >> 2U)))) {
                if ((1U & (~ ((IData)(vlSelf->eq_top__DOT__b__DOT__g) 
                              >> 1U)))) {
                    if ((1U & (IData)(vlSelf->eq_top__DOT__b__DOT__g))) {
                        if (vlSelf->eq_top__DOT__b__DOT__br_v) {
                            __Vdly__eq_top__DOT__b__DOT__dtype 
                                = (0xffU & (IData)(vlSelf->eq_top__DOT__b__DOT__br_q));
                            __Vdly__eq_top__DOT__b__DOT__ntoc 
                                = (0xffU & (IData)(
                                                   (vlSelf->eq_top__DOT__b__DOT__br_q 
                                                    >> 8U)));
                            __Vdly__eq_top__DOT__b__DOT__nsess 
                                = (0xffU & (IData)(
                                                   (vlSelf->eq_top__DOT__b__DOT__br_q 
                                                    >> 0x10U)));
                            vlSelf->eq_top__DOT__b__DOT__secnum 
                                = (0xffU & (2U | (IData)(vlSelf->eq_top__DOT__b__DOT__br_q)));
                            __Vdly__eq_top__DOT__b__DOT__g = 0U;
                        }
                    } else if (((IData)(vlSelf->b_wreq) 
                                & (IData)(vlSelf->m_wr_ready))) {
                        __Vdly__eq_top__DOT__b__DOT__dma_wa 
                            = (0x1fffffU & ((IData)(1U) 
                                            + vlSelf->eq_top__DOT__b__DOT__dma_wa));
                        __Vdly__eq_top__DOT__b__DOT__gd_lend 
                            = (0x3fffffU & ((IData)(1U) 
                                            + vlSelf->eq_top__DOT__b__DOT__gd_lend));
                        __Vdly__eq_top__DOT__b__DOT__sbeat 
                            = (0x1ffU & ((IData)(1U) 
                                         + (IData)(vlSelf->eq_top__DOT__b__DOT__sbeat)));
                        vlSelf->b_wreq = 0U;
                        __Vdly__eq_top__DOT__b__DOT__g = 0xeU;
                    }
                }
            }
        }
    } else if ((8U & (IData)(vlSelf->eq_top__DOT__b__DOT__g))) {
        if ((4U & (IData)(vlSelf->eq_top__DOT__b__DOT__g))) {
            if ((2U & (IData)(vlSelf->eq_top__DOT__b__DOT__g))) {
                if ((1U & (IData)(vlSelf->eq_top__DOT__b__DOT__g))) {
                    if (vlSelf->eq_top__DOT__b__DOT__br_v) {
                        vlSelf->b_wreq = 1U;
                        vlSelf->b_waddr = vlSelf->eq_top__DOT__b__DOT__dma_wa;
                        vlSelf->b_wdata = vlSelf->eq_top__DOT__b__DOT__br_q;
                        __Vdly__eq_top__DOT__b__DOT__g = 0x10U;
                    }
                } else if (vlSelf->eq_top__DOT__b__DOT__dwt) {
                    vlSelf->eq_top__DOT__b__DOT__dwt = 0U;
                    if (vlSelf->eq_top__DOT__b__DOT__dfin) {
                        __Vdly__eq_top__DOT__b__DOT__scnt = 0U;
                        __Vdly__eq_top__DOT__b__DOT__g = 0xaU;
                    } else if (((IData)(vlSelf->eq_top__DOT__b__DOT__sbeat) 
                                == (IData)(vlSelf->eq_top__DOT__b__DOT__beats_s))) {
                        __Vdly__eq_top__DOT__b__DOT__scnt 
                            = (0xffffU & ((IData)(vlSelf->eq_top__DOT__b__DOT__scnt) 
                                          - (IData)(1U)));
                        __Vdly__eq_top__DOT__b__DOT__sbeat = 0U;
                        __Vdly__eq_top__DOT__b__DOT__fad 
                            = (0xffffffU & ((IData)(1U) 
                                            + vlSelf->eq_top__DOT__b__DOT__fad));
                        __Vdly__eq_top__DOT__b__DOT__g = 0xaU;
                    } else {
                        __Vdly__eq_top__DOT__b__DOT__br_go = 1U;
                        __Vdly__eq_top__DOT__b__DOT__br_a 
                            = vlSelf->eq_top__DOT__b__DOT__sect_b;
                        __Vdly__eq_top__DOT__b__DOT__g = 0xfU;
                    }
                } else {
                    vlSelf->eq_top__DOT__b__DOT__dwt = 1U;
                }
            } else if ((1U & (IData)(vlSelf->eq_top__DOT__b__DOT__g))) {
                if (vlSelf->eq_top__DOT__b__DOT__dma_go) {
                    vlSelf->eq_top__DOT__b__DOT__dma_busy = 1U;
                    __Vdly__eq_top__DOT__b__DOT__g = 0xeU;
                }
            } else {
                __Vtask_eq_top__DOT__b__DOT__start_fill__26__beats 
                    = ((0x40U < (0x1ffU & ((IData)(vlSelf->eq_top__DOT__b__DOT__beats_s) 
                                           - (IData)(vlSelf->eq_top__DOT__b__DOT__sbeat))))
                        ? 0x40U : (0x7fU & ((IData)(vlSelf->eq_top__DOT__b__DOT__beats_s) 
                                            - (IData)(vlSelf->eq_top__DOT__b__DOT__sbeat))));
                __Vtask_eq_top__DOT__b__DOT__start_fill__26__a 
                    = vlSelf->eq_top__DOT__b__DOT__sect_b;
                __Vdly__eq_top__DOT__b__DOT__k_sect = 1U;
                __Vdly__eq_top__DOT__b__DOT__fa = __Vtask_eq_top__DOT__b__DOT__start_fill__26__a;
                __Vdly__eq_top__DOT__b__DOT__fleft 
                    = __Vtask_eq_top__DOT__b__DOT__start_fill__26__beats;
                __Vdly__eq_top__DOT__b__DOT__wp = 0U;
                __Vdly__eq_top__DOT__b__DOT__g = 4U;
                __Vdly__eq_top__DOT__b__DOT__sbeat 
                    = (0x1ffU & ((IData)(vlSelf->eq_top__DOT__b__DOT__sbeat) 
                                 + ((0x40U < (0x1ffU 
                                              & ((IData)(vlSelf->eq_top__DOT__b__DOT__beats_s) 
                                                 - (IData)(vlSelf->eq_top__DOT__b__DOT__sbeat))))
                                     ? 0x40U : ((IData)(vlSelf->eq_top__DOT__b__DOT__beats_s) 
                                                - (IData)(vlSelf->eq_top__DOT__b__DOT__sbeat)))));
            }
        } else if ((2U & (IData)(vlSelf->eq_top__DOT__b__DOT__g))) {
            if ((1U & (IData)(vlSelf->eq_top__DOT__b__DOT__g))) {
                if (vlSelf->disc_done) {
                    vlSelf->eq_top__DOT__b__DOT__win_lo 
                        = vlSelf->eq_top__DOT__b__DOT__fad;
                    vlSelf->eq_top__DOT__b__DOT__win_n 
                        = vlSelf->b_dcnt;
                    __Vdly__eq_top__DOT__b__DOT__g = 0xaU;
                }
            } else if (vlSelf->eq_top__DOT__b__DOT__nw) {
                __Vdly__eq_top__DOT__b__DOT__nw = 0U;
                if ((0U == (IData)(vlSelf->eq_top__DOT__b__DOT__scnt))) {
                    if (vlSelf->eq_top__DOT__b__DOT__dflag) {
                        vlSelf->eq_top__DOT__b__DOT__dma_busy = 0U;
                        __Vdly__eq_top__DOT__b__DOT__dma_go = 0U;
                        vlSelf->b_idma = 1U;
                    }
                    vlSelf->eq_top__DOT__b__DOT__error = 0U;
                    vlSelf->eq_top__DOT__b__DOT__ireason = 3U;
                    vlSelf->eq_top__DOT__b__DOT__status = 0x40U;
                    vlSelf->eq_top__DOT__b__DOT__intrq = 1U;
                    __Vdly__eq_top__DOT__b__DOT__g = 0U;
                } else if (vlSelf->eq_top__DOT__b__DOT__inw_q) {
                    __Vdly__eq_top__DOT__b__DOT__g 
                        = ((IData)(vlSelf->eq_top__DOT__b__DOT__dflag)
                            ? 0xdU : 0xcU);
                } else {
                    vlSelf->b_dreq = 1U;
                    vlSelf->b_dfad = vlSelf->eq_top__DOT__b__DOT__fad;
                    vlSelf->b_dcnt = ((0x40U < (IData)(vlSelf->eq_top__DOT__b__DOT__scnt))
                                       ? 0x40U : (0x7fU 
                                                  & (IData)(vlSelf->eq_top__DOT__b__DOT__scnt)));
                    __Vdly__eq_top__DOT__b__DOT__g = 0xbU;
                }
            } else {
                __Vdly__eq_top__DOT__b__DOT__nw = 1U;
            }
        } else if ((1U & (IData)(vlSelf->eq_top__DOT__b__DOT__g))) {
            if (vlSelf->eq_top__DOT__b__DOT__k_sect) {
                if (((IData)(vlSelf->eq_top__DOT__b__DOT__sbeat) 
                     == (IData)(vlSelf->eq_top__DOT__b__DOT__beats_s))) {
                    __Vdly__eq_top__DOT__b__DOT__sbeat = 0U;
                    __Vdly__eq_top__DOT__b__DOT__fad 
                        = (0xffffffU & ((IData)(1U) 
                                        + vlSelf->eq_top__DOT__b__DOT__fad));
                    __Vdly__eq_top__DOT__b__DOT__scnt 
                        = (0xffffU & ((IData)(vlSelf->eq_top__DOT__b__DOT__scnt) 
                                      - (IData)(1U)));
                    __Vdly__eq_top__DOT__b__DOT__g = 0xaU;
                } else {
                    __Vdly__eq_top__DOT__b__DOT__g = 0xcU;
                }
            } else {
                vlSelf->eq_top__DOT__b__DOT__error = 0U;
                vlSelf->eq_top__DOT__b__DOT__ireason = 3U;
                vlSelf->eq_top__DOT__b__DOT__status = 0x40U;
                vlSelf->eq_top__DOT__b__DOT__intrq = 1U;
                __Vdly__eq_top__DOT__b__DOT__g = 0U;
            }
        }
    } else if ((4U & (IData)(vlSelf->eq_top__DOT__b__DOT__g))) {
        if ((2U & (IData)(vlSelf->eq_top__DOT__b__DOT__g))) {
            if ((1U & (~ (IData)(vlSelf->eq_top__DOT__b__DOT__g)))) {
                if ((1U & (~ (IData)(vlSelf->eq_top__DOT__b__DOT__ses_st)))) {
                    vlSelf->eq_top__DOT__b__DOT__bw 
                        = (3U & ((IData)(1U) + (IData)(vlSelf->eq_top__DOT__b__DOT__bw)));
                }
                __Vdly__eq_top__DOT__b__DOT__wp = (0x1ffU 
                                                   & ((IData)(1U) 
                                                      + (IData)(vlSelf->eq_top__DOT__b__DOT__wp)));
                __Vdly__eq_top__DOT__b__DOT__fw = (7U 
                                                   & ((IData)(vlSelf->eq_top__DOT__b__DOT__fw) 
                                                      - (IData)(1U)));
                vlSelf->eq_top__DOT__b__DOT__ses_st = 0U;
                if ((1U == (IData)(vlSelf->eq_top__DOT__b__DOT__fw))) {
                    __Vdly__eq_top__DOT__b__DOT__fa 
                        = (0x1fffffU & ((IData)(1U) 
                                        + vlSelf->eq_top__DOT__b__DOT__fa));
                    __Vdly__eq_top__DOT__b__DOT__fleft 
                        = (0x7fU & ((IData)(vlSelf->eq_top__DOT__b__DOT__fleft) 
                                    - (IData)(1U)));
                    if ((1U == (IData)(vlSelf->eq_top__DOT__b__DOT__fleft))) {
                        __Vtask_eq_top__DOT__b__DOT__present__29__words 
                            = (0x1ffU & ((IData)(1U) 
                                         + (IData)(vlSelf->eq_top__DOT__b__DOT__wp)));
                        vlSelf->eq_top__DOT__b__DOT__ireason = 2U;
                        vlSelf->eq_top__DOT__b__DOT__cyl 
                            = ((IData)(__Vtask_eq_top__DOT__b__DOT__present__29__words) 
                               << 1U);
                        __Vdly__eq_top__DOT__b__DOT__rp = 0U;
                        vlSelf->eq_top__DOT__b__DOT__status = 0x58U;
                        vlSelf->eq_top__DOT__b__DOT__intrq = 1U;
                        __Vdly__eq_top__DOT__b__DOT__g = 7U;
                        vlSelf->eq_top__DOT__b__DOT__fl 
                            = __Vtask_eq_top__DOT__b__DOT__present__29__words;
                    } else {
                        __Vdly__eq_top__DOT__b__DOT__g = 4U;
                    }
                }
            }
        } else if ((1U & (IData)(vlSelf->eq_top__DOT__b__DOT__g))) {
            if (vlSelf->eq_top__DOT__b__DOT__br_v) {
                if (vlSelf->eq_top__DOT__b__DOT__ses_beat) {
                    vlSelf->eq_top__DOT__b__DOT__bw 
                        = (2U & (vlSelf->eq_top__DOT__b__DOT__pb
                                 [2U] << 1U));
                    vlSelf->eq_top__DOT__b__DOT__ses_st = 1U;
                    __Vdly__eq_top__DOT__b__DOT__fw = 3U;
                } else {
                    vlSelf->eq_top__DOT__b__DOT__bw = 0U;
                    vlSelf->eq_top__DOT__b__DOT__ses_st = 0U;
                    __Vdly__eq_top__DOT__b__DOT__fw = 4U;
                }
                __Vdly__eq_top__DOT__b__DOT__g = 6U;
            }
        } else {
            __Vdly__eq_top__DOT__b__DOT__br_go = 1U;
            __Vdly__eq_top__DOT__b__DOT__br_a = vlSelf->eq_top__DOT__b__DOT__fa;
            __Vdly__eq_top__DOT__b__DOT__g = 5U;
        }
    } else if ((2U & (IData)(vlSelf->eq_top__DOT__b__DOT__g))) {
        if ((1U & (IData)(vlSelf->eq_top__DOT__b__DOT__g))) {
            __Vdly__eq_top__DOT__b__DOT__wp = (0x1ffU 
                                               & ((IData)(1U) 
                                                  + (IData)(vlSelf->eq_top__DOT__b__DOT__wp)));
            if (((0x1ffU & ((IData)(2U) + (0x1feU & 
                                           ((IData)(vlSelf->eq_top__DOT__b__DOT__wp) 
                                            << 1U)))) 
                 >= (IData)(vlSelf->eq_top__DOT__b__DOT__nbytes))) {
                __Vtask_eq_top__DOT__b__DOT__present__30__words 
                    = (0x1ffU & ((IData)(1U) + (IData)(vlSelf->eq_top__DOT__b__DOT__wp)));
                vlSelf->eq_top__DOT__b__DOT__ireason = 2U;
                vlSelf->eq_top__DOT__b__DOT__cyl = 
                    ((IData)(__Vtask_eq_top__DOT__b__DOT__present__30__words) 
                     << 1U);
                __Vdly__eq_top__DOT__b__DOT__rp = 0U;
                vlSelf->eq_top__DOT__b__DOT__status = 0x58U;
                vlSelf->eq_top__DOT__b__DOT__intrq = 1U;
                __Vdly__eq_top__DOT__b__DOT__g = 7U;
                vlSelf->eq_top__DOT__b__DOT__fl = __Vtask_eq_top__DOT__b__DOT__present__30__words;
            }
        } else if (((((((((IData)(vlSelf->eq_top__DOT__b__DOT__o_fin0) 
                          | (IData)(vlSelf->eq_top__DOT__b__DOT__o_71)) 
                         | (IData)(vlSelf->eq_top__DOT__b__DOT__o_11)) 
                        | (IData)(vlSelf->eq_top__DOT__b__DOT__o_12)) 
                       | (IData)(vlSelf->eq_top__DOT__b__DOT__o_13)) 
                      | (IData)(vlSelf->eq_top__DOT__b__DOT__o_14)) 
                     | (IData)(vlSelf->eq_top__DOT__b__DOT__o_15)) 
                    | (IData)(vlSelf->eq_top__DOT__b__DOT__o_20))) {
            if (vlSelf->eq_top__DOT__b__DOT__o_fin0) {
                vlSelf->eq_top__DOT__b__DOT__error = 0U;
                vlSelf->eq_top__DOT__b__DOT__ireason = 3U;
                vlSelf->eq_top__DOT__b__DOT__status = 0x40U;
                vlSelf->eq_top__DOT__b__DOT__intrq = 1U;
                __Vdly__eq_top__DOT__b__DOT__g = 0U;
            } else if (vlSelf->eq_top__DOT__b__DOT__o_71) {
                vlSelf->eq_top__DOT__b__DOT__kconst = 1U;
                vlSelf->eq_top__DOT__b__DOT__nbytes = 6U;
                __Vdly__eq_top__DOT__b__DOT__wp = 0U;
                __Vdly__eq_top__DOT__b__DOT__k_sect = 0U;
                __Vdly__eq_top__DOT__b__DOT__g = 3U;
                vlSelf->eq_top__DOT__b__DOT__secnum 
                    = ((0xf0U & (IData)(vlSelf->eq_top__DOT__b__DOT__secnum)) 
                       | (((0x80U == (IData)(vlSelf->eq_top__DOT__b__DOT__dtype)) 
                           | (0x20U == (IData)(vlSelf->eq_top__DOT__b__DOT__dtype)))
                           ? 1U : 2U));
            } else if (vlSelf->eq_top__DOT__b__DOT__o_11) {
                if (vlSelf->eq_top__DOT__b__DOT__f_11a) {
                    vlSelf->eq_top__DOT__b__DOT__kconst = 2U;
                    vlSelf->eq_top__DOT__b__DOT__nbytes = 8U;
                    __Vdly__eq_top__DOT__b__DOT__wp = 0U;
                    __Vdly__eq_top__DOT__b__DOT__k_sect = 0U;
                    __Vdly__eq_top__DOT__b__DOT__g = 3U;
                } else if (vlSelf->eq_top__DOT__b__DOT__f_11b) {
                    vlSelf->eq_top__DOT__b__DOT__kconst = 3U;
                    vlSelf->eq_top__DOT__b__DOT__nbytes = 0xaU;
                    __Vdly__eq_top__DOT__b__DOT__wp = 0U;
                    __Vdly__eq_top__DOT__b__DOT__k_sect = 0U;
                    __Vdly__eq_top__DOT__b__DOT__g = 3U;
                } else {
                    vlSelf->eq_top__DOT__b__DOT__error = 0x50U;
                    vlSelf->eq_top__DOT__b__DOT__ireason = 3U;
                    vlSelf->eq_top__DOT__b__DOT__status = 0x51U;
                    vlSelf->eq_top__DOT__b__DOT__intrq = 1U;
                    __Vdly__eq_top__DOT__b__DOT__g = 0U;
                }
            } else if (vlSelf->eq_top__DOT__b__DOT__o_12) {
                if (vlSelf->eq_top__DOT__b__DOT__f_11b) {
                    vlSelf->eq_top__DOT__b__DOT__ireason = 0U;
                    vlSelf->eq_top__DOT__b__DOT__cyl = 0xaU;
                    vlSelf->eq_top__DOT__b__DOT__fl = 5U;
                    __Vdly__eq_top__DOT__b__DOT__rp = 0U;
                    vlSelf->eq_top__DOT__b__DOT__status = 0x58U;
                    vlSelf->eq_top__DOT__b__DOT__intrq = 1U;
                    __Vdly__eq_top__DOT__b__DOT__g = 8U;
                } else {
                    vlSelf->eq_top__DOT__b__DOT__error = 0x50U;
                    vlSelf->eq_top__DOT__b__DOT__ireason = 3U;
                    vlSelf->eq_top__DOT__b__DOT__status = 0x51U;
                    vlSelf->eq_top__DOT__b__DOT__intrq = 1U;
                    __Vdly__eq_top__DOT__b__DOT__g = 0U;
                }
            } else if (vlSelf->eq_top__DOT__b__DOT__o_13) {
                vlSelf->eq_top__DOT__b__DOT__kconst = 5U;
                vlSelf->eq_top__DOT__b__DOT__nbytes = 0xaU;
                __Vdly__eq_top__DOT__b__DOT__wp = 0U;
                __Vdly__eq_top__DOT__b__DOT__k_sect = 0U;
                __Vdly__eq_top__DOT__b__DOT__g = 3U;
            } else if (vlSelf->eq_top__DOT__b__DOT__o_14) {
                if (vlSelf->eq_top__DOT__b__DOT__f_toc) {
                    __Vtask_eq_top__DOT__b__DOT__start_fill__34__a 
                        = (0x1fffffU & ((IData)(0xffe00U) 
                                        + ((1U & vlSelf->eq_top__DOT__b__DOT__pb
                                            [1U]) ? 0x40U
                                            : 0U)));
                    __Vdly__eq_top__DOT__b__DOT__k_sect = 0U;
                    vlSelf->eq_top__DOT__b__DOT__ses_beat = 0U;
                    __Vdly__eq_top__DOT__b__DOT__fa 
                        = __Vtask_eq_top__DOT__b__DOT__start_fill__34__a;
                    __Vdly__eq_top__DOT__b__DOT__fleft = 0x33U;
                    __Vdly__eq_top__DOT__b__DOT__wp = 0U;
                    __Vdly__eq_top__DOT__b__DOT__g = 4U;
                } else {
                    vlSelf->eq_top__DOT__b__DOT__error = 0x50U;
                    vlSelf->eq_top__DOT__b__DOT__ireason = 3U;
                    vlSelf->eq_top__DOT__b__DOT__status = 0x51U;
                    vlSelf->eq_top__DOT__b__DOT__intrq = 1U;
                    __Vdly__eq_top__DOT__b__DOT__g = 0U;
                }
            } else if (vlSelf->eq_top__DOT__b__DOT__o_15) {
                if (vlSelf->eq_top__DOT__b__DOT__f_ses) {
                    __Vtask_eq_top__DOT__b__DOT__start_fill__36__a 
                        = (0x1fffffU & ((IData)(0xffe81U) 
                                        + (3U & (vlSelf->eq_top__DOT__b__DOT__pb
                                                 [2U] 
                                                 >> 1U))));
                    __Vdly__eq_top__DOT__b__DOT__k_sect = 0U;
                    vlSelf->eq_top__DOT__b__DOT__ses_beat = 1U;
                    __Vdly__eq_top__DOT__b__DOT__fa 
                        = __Vtask_eq_top__DOT__b__DOT__start_fill__36__a;
                    __Vdly__eq_top__DOT__b__DOT__fleft = 1U;
                    __Vdly__eq_top__DOT__b__DOT__wp = 0U;
                    __Vdly__eq_top__DOT__b__DOT__g = 4U;
                } else {
                    vlSelf->eq_top__DOT__b__DOT__error = 0x50U;
                    vlSelf->eq_top__DOT__b__DOT__ireason = 3U;
                    vlSelf->eq_top__DOT__b__DOT__status = 0x51U;
                    vlSelf->eq_top__DOT__b__DOT__intrq = 1U;
                    __Vdly__eq_top__DOT__b__DOT__g = 0U;
                }
            } else {
                vlSelf->eq_top__DOT__b__DOT__error = 0U;
                vlSelf->eq_top__DOT__b__DOT__ireason = 3U;
                vlSelf->eq_top__DOT__b__DOT__status = 0x40U;
                vlSelf->eq_top__DOT__b__DOT__intrq = 1U;
                __Vdly__eq_top__DOT__b__DOT__g = 0U;
            }
        } else if (vlSelf->eq_top__DOT__b__DOT__o_30) {
            __Vdly__eq_top__DOT__b__DOT__fad = vlSelf->eq_top__DOT__b__DOT__pfad;
            __Vdly__eq_top__DOT__b__DOT__scnt = vlSelf->eq_top__DOT__b__DOT__pcnt;
            __Vdly__eq_top__DOT__b__DOT__sbeat = 0U;
            if ((0x10U & vlSelf->eq_top__DOT__b__DOT__pb
                 [1U])) {
                vlSelf->eq_top__DOT__b__DOT__beats_s = 0x126U;
                vlSelf->eq_top__DOT__b__DOT__soffb = 0U;
            } else {
                vlSelf->eq_top__DOT__b__DOT__beats_s = 0x100U;
                vlSelf->eq_top__DOT__b__DOT__soffb 
                    = (((vlSelf->eq_top__DOT__b__DOT__pb
                         [1U] >> 6U) & (0x20U == (IData)(vlSelf->eq_top__DOT__b__DOT__dtype)))
                        ? 3U : 2U);
            }
            __Vdly__eq_top__DOT__b__DOT__k_sect = 1U;
            vlSelf->eq_top__DOT__b__DOT__ses_beat = 0U;
            if ((0U == (IData)(vlSelf->eq_top__DOT__b__DOT__pcnt))) {
                vlSelf->eq_top__DOT__b__DOT__error = 0U;
                vlSelf->eq_top__DOT__b__DOT__ireason = 3U;
                vlSelf->eq_top__DOT__b__DOT__status = 0x40U;
                vlSelf->eq_top__DOT__b__DOT__intrq = 1U;
                __Vdly__eq_top__DOT__b__DOT__g = 0U;
            } else {
                __Vdly__eq_top__DOT__b__DOT__g = 0xaU;
            }
        } else if (vlSelf->eq_top__DOT__b__DOT__o_40) {
            if (vlSelf->eq_top__DOT__b__DOT__f_scd) {
                vlSelf->eq_top__DOT__b__DOT__kconst = 4U;
                vlSelf->eq_top__DOT__b__DOT__scd_f0 
                    = (0U == vlSelf->eq_top__DOT__b__DOT__pb
                       [1U]);
                vlSelf->eq_top__DOT__b__DOT__nbytes 
                    = vlSelf->eq_top__DOT__b__DOT__pb
                    [4U];
                __Vdly__eq_top__DOT__b__DOT__wp = 0U;
                __Vdly__eq_top__DOT__b__DOT__k_sect = 0U;
                __Vdly__eq_top__DOT__b__DOT__g = 3U;
            } else {
                vlSelf->eq_top__DOT__b__DOT__error = 4U;
                vlSelf->eq_top__DOT__b__DOT__ireason = 3U;
                vlSelf->eq_top__DOT__b__DOT__status = 0x51U;
                vlSelf->eq_top__DOT__b__DOT__intrq = 1U;
                __Vdly__eq_top__DOT__b__DOT__g = 0U;
            }
        } else {
            vlSelf->eq_top__DOT__b__DOT__error = 4U;
            vlSelf->eq_top__DOT__b__DOT__ireason = 3U;
            vlSelf->eq_top__DOT__b__DOT__status = 0x51U;
            vlSelf->eq_top__DOT__b__DOT__intrq = 1U;
            __Vdly__eq_top__DOT__b__DOT__g = 0U;
        }
    }
    vlSelf->a_dreq = 0U;
    vlSelf->a_idma = 0U;
    __Vdly__eq_top__DOT__a__DOT__br_go = 0U;
    __Vdly__eq_top__DOT__a__DOT__dfin = ((0U == (vlSelf->eq_top__DOT__a__DOT__dma_len 
                                                 >> 0x19U)) 
                                         & ((vlSelf->eq_top__DOT__a__DOT__gd_lend 
                                             << 3U) 
                                            >= (0x1ffffffU 
                                                & vlSelf->eq_top__DOT__a__DOT__dma_len)));
    if ((((IData)(vlSelf->disc_present) & (~ (IData)(vlSelf->eq_top__DOT__a__DOT__pres_q))) 
         & (0U == (IData)(vlSelf->eq_top__DOT__a__DOT__g)))) {
        __Vdly__eq_top__DOT__a__DOT__br_go = 1U;
        __Vdly__eq_top__DOT__a__DOT__br_a = 0xffe80U;
        __Vdly__eq_top__DOT__a__DOT__g = 0x11U;
    }
    if ((0xaU != (IData)(vlSelf->eq_top__DOT__a__DOT__g))) {
        __Vdly__eq_top__DOT__a__DOT__nw = 0U;
    }
    if ((0x10U & (IData)(vlSelf->eq_top__DOT__a__DOT__g))) {
        if ((1U & (~ ((IData)(vlSelf->eq_top__DOT__a__DOT__g) 
                      >> 3U)))) {
            if ((1U & (~ ((IData)(vlSelf->eq_top__DOT__a__DOT__g) 
                          >> 2U)))) {
                if ((1U & (~ ((IData)(vlSelf->eq_top__DOT__a__DOT__g) 
                              >> 1U)))) {
                    if ((1U & (IData)(vlSelf->eq_top__DOT__a__DOT__g))) {
                        if (vlSelf->eq_top__DOT__a__DOT__br_v) {
                            __Vdly__eq_top__DOT__a__DOT__dtype 
                                = (0xffU & (IData)(vlSelf->eq_top__DOT__a__DOT__br_q));
                            __Vdly__eq_top__DOT__a__DOT__ntoc 
                                = (0xffU & (IData)(
                                                   (vlSelf->eq_top__DOT__a__DOT__br_q 
                                                    >> 8U)));
                            __Vdly__eq_top__DOT__a__DOT__nsess 
                                = (0xffU & (IData)(
                                                   (vlSelf->eq_top__DOT__a__DOT__br_q 
                                                    >> 0x10U)));
                            vlSelf->eq_top__DOT__a__DOT__secnum 
                                = (0xffU & (2U | (IData)(vlSelf->eq_top__DOT__a__DOT__br_q)));
                            __Vdly__eq_top__DOT__a__DOT__g = 0U;
                        }
                    } else if (((IData)(vlSelf->a_wreq) 
                                & (IData)(vlSelf->m_wr_ready))) {
                        __Vdly__eq_top__DOT__a__DOT__dma_wa 
                            = (0x1fffffU & ((IData)(1U) 
                                            + vlSelf->eq_top__DOT__a__DOT__dma_wa));
                        __Vdly__eq_top__DOT__a__DOT__gd_lend 
                            = (0x3fffffU & ((IData)(1U) 
                                            + vlSelf->eq_top__DOT__a__DOT__gd_lend));
                        __Vdly__eq_top__DOT__a__DOT__sbeat 
                            = (0x1ffU & ((IData)(1U) 
                                         + (IData)(vlSelf->eq_top__DOT__a__DOT__sbeat)));
                        vlSelf->a_wreq = 0U;
                        __Vdly__eq_top__DOT__a__DOT__g = 0xeU;
                    }
                }
            }
        }
    } else if ((8U & (IData)(vlSelf->eq_top__DOT__a__DOT__g))) {
        if ((4U & (IData)(vlSelf->eq_top__DOT__a__DOT__g))) {
            if ((2U & (IData)(vlSelf->eq_top__DOT__a__DOT__g))) {
                if ((1U & (IData)(vlSelf->eq_top__DOT__a__DOT__g))) {
                    if (vlSelf->eq_top__DOT__a__DOT__br_v) {
                        vlSelf->a_wreq = 1U;
                        vlSelf->a_waddr = vlSelf->eq_top__DOT__a__DOT__dma_wa;
                        vlSelf->a_wdata = vlSelf->eq_top__DOT__a__DOT__br_q;
                        __Vdly__eq_top__DOT__a__DOT__g = 0x10U;
                    }
                } else if (vlSelf->eq_top__DOT__a__DOT__dwt) {
                    vlSelf->eq_top__DOT__a__DOT__dwt = 0U;
                    if (vlSelf->eq_top__DOT__a__DOT__dfin) {
                        __Vdly__eq_top__DOT__a__DOT__scnt = 0U;
                        __Vdly__eq_top__DOT__a__DOT__g = 0xaU;
                    } else if (((IData)(vlSelf->eq_top__DOT__a__DOT__sbeat) 
                                == (IData)(vlSelf->eq_top__DOT__a__DOT__beats_s))) {
                        __Vdly__eq_top__DOT__a__DOT__scnt 
                            = (0xffffU & ((IData)(vlSelf->eq_top__DOT__a__DOT__scnt) 
                                          - (IData)(1U)));
                        __Vdly__eq_top__DOT__a__DOT__sbeat = 0U;
                        __Vdly__eq_top__DOT__a__DOT__fad 
                            = (0xffffffU & ((IData)(1U) 
                                            + vlSelf->eq_top__DOT__a__DOT__fad));
                        __Vdly__eq_top__DOT__a__DOT__g = 0xaU;
                    } else {
                        __Vdly__eq_top__DOT__a__DOT__br_go = 1U;
                        __Vdly__eq_top__DOT__a__DOT__br_a 
                            = vlSelf->eq_top__DOT__a__DOT__sect_b;
                        __Vdly__eq_top__DOT__a__DOT__g = 0xfU;
                    }
                } else {
                    vlSelf->eq_top__DOT__a__DOT__dwt = 1U;
                }
            } else if ((1U & (IData)(vlSelf->eq_top__DOT__a__DOT__g))) {
                if (vlSelf->eq_top__DOT__a__DOT__dma_go) {
                    vlSelf->eq_top__DOT__a__DOT__dma_busy = 1U;
                    __Vdly__eq_top__DOT__a__DOT__g = 0xeU;
                }
            } else {
                __Vtask_eq_top__DOT__a__DOT__start_fill__5__beats 
                    = ((0x40U < (0x1ffU & ((IData)(vlSelf->eq_top__DOT__a__DOT__beats_s) 
                                           - (IData)(vlSelf->eq_top__DOT__a__DOT__sbeat))))
                        ? 0x40U : (0x7fU & ((IData)(vlSelf->eq_top__DOT__a__DOT__beats_s) 
                                            - (IData)(vlSelf->eq_top__DOT__a__DOT__sbeat))));
                __Vtask_eq_top__DOT__a__DOT__start_fill__5__a 
                    = vlSelf->eq_top__DOT__a__DOT__sect_b;
                __Vdly__eq_top__DOT__a__DOT__k_sect = 1U;
                __Vdly__eq_top__DOT__a__DOT__fa = __Vtask_eq_top__DOT__a__DOT__start_fill__5__a;
                __Vdly__eq_top__DOT__a__DOT__fleft 
                    = __Vtask_eq_top__DOT__a__DOT__start_fill__5__beats;
                __Vdly__eq_top__DOT__a__DOT__wp = 0U;
                __Vdly__eq_top__DOT__a__DOT__g = 4U;
                __Vdly__eq_top__DOT__a__DOT__sbeat 
                    = (0x1ffU & ((IData)(vlSelf->eq_top__DOT__a__DOT__sbeat) 
                                 + ((0x40U < (0x1ffU 
                                              & ((IData)(vlSelf->eq_top__DOT__a__DOT__beats_s) 
                                                 - (IData)(vlSelf->eq_top__DOT__a__DOT__sbeat))))
                                     ? 0x40U : ((IData)(vlSelf->eq_top__DOT__a__DOT__beats_s) 
                                                - (IData)(vlSelf->eq_top__DOT__a__DOT__sbeat)))));
            }
        } else if ((2U & (IData)(vlSelf->eq_top__DOT__a__DOT__g))) {
            if ((1U & (IData)(vlSelf->eq_top__DOT__a__DOT__g))) {
                if (vlSelf->disc_done) {
                    vlSelf->eq_top__DOT__a__DOT__win_lo 
                        = vlSelf->eq_top__DOT__a__DOT__fad;
                    vlSelf->eq_top__DOT__a__DOT__win_n 
                        = vlSelf->a_dcnt;
                    __Vdly__eq_top__DOT__a__DOT__g = 0xaU;
                }
            } else if (vlSelf->eq_top__DOT__a__DOT__nw) {
                __Vdly__eq_top__DOT__a__DOT__nw = 0U;
                if ((0U == (IData)(vlSelf->eq_top__DOT__a__DOT__scnt))) {
                    if (vlSelf->eq_top__DOT__a__DOT__dflag) {
                        vlSelf->eq_top__DOT__a__DOT__dma_busy = 0U;
                        __Vdly__eq_top__DOT__a__DOT__dma_go = 0U;
                        vlSelf->a_idma = 1U;
                    }
                    vlSelf->eq_top__DOT__a__DOT__error = 0U;
                    vlSelf->eq_top__DOT__a__DOT__ireason = 3U;
                    vlSelf->eq_top__DOT__a__DOT__status = 0x40U;
                    vlSelf->eq_top__DOT__a__DOT__intrq = 1U;
                    __Vdly__eq_top__DOT__a__DOT__g = 0U;
                } else if (vlSelf->eq_top__DOT__a__DOT__inw_q) {
                    __Vdly__eq_top__DOT__a__DOT__g 
                        = ((IData)(vlSelf->eq_top__DOT__a__DOT__dflag)
                            ? 0xdU : 0xcU);
                } else {
                    vlSelf->a_dreq = 1U;
                    vlSelf->a_dfad = vlSelf->eq_top__DOT__a__DOT__fad;
                    vlSelf->a_dcnt = ((0x40U < (IData)(vlSelf->eq_top__DOT__a__DOT__scnt))
                                       ? 0x40U : (0x7fU 
                                                  & (IData)(vlSelf->eq_top__DOT__a__DOT__scnt)));
                    __Vdly__eq_top__DOT__a__DOT__g = 0xbU;
                }
            } else {
                __Vdly__eq_top__DOT__a__DOT__nw = 1U;
            }
        } else if ((1U & (IData)(vlSelf->eq_top__DOT__a__DOT__g))) {
            if (vlSelf->eq_top__DOT__a__DOT__k_sect) {
                if (((IData)(vlSelf->eq_top__DOT__a__DOT__sbeat) 
                     == (IData)(vlSelf->eq_top__DOT__a__DOT__beats_s))) {
                    __Vdly__eq_top__DOT__a__DOT__sbeat = 0U;
                    __Vdly__eq_top__DOT__a__DOT__fad 
                        = (0xffffffU & ((IData)(1U) 
                                        + vlSelf->eq_top__DOT__a__DOT__fad));
                    __Vdly__eq_top__DOT__a__DOT__scnt 
                        = (0xffffU & ((IData)(vlSelf->eq_top__DOT__a__DOT__scnt) 
                                      - (IData)(1U)));
                    __Vdly__eq_top__DOT__a__DOT__g = 0xaU;
                } else {
                    __Vdly__eq_top__DOT__a__DOT__g = 0xcU;
                }
            } else {
                vlSelf->eq_top__DOT__a__DOT__error = 0U;
                vlSelf->eq_top__DOT__a__DOT__ireason = 3U;
                vlSelf->eq_top__DOT__a__DOT__status = 0x40U;
                vlSelf->eq_top__DOT__a__DOT__intrq = 1U;
                __Vdly__eq_top__DOT__a__DOT__g = 0U;
            }
        }
    } else if ((4U & (IData)(vlSelf->eq_top__DOT__a__DOT__g))) {
        if ((2U & (IData)(vlSelf->eq_top__DOT__a__DOT__g))) {
            if ((1U & (~ (IData)(vlSelf->eq_top__DOT__a__DOT__g)))) {
                if ((1U & (~ (IData)(vlSelf->eq_top__DOT__a__DOT__ses_st)))) {
                    vlSelf->eq_top__DOT__a__DOT__bw 
                        = (3U & ((IData)(1U) + (IData)(vlSelf->eq_top__DOT__a__DOT__bw)));
                }
                __Vdly__eq_top__DOT__a__DOT__wp = (0x1ffU 
                                                   & ((IData)(1U) 
                                                      + (IData)(vlSelf->eq_top__DOT__a__DOT__wp)));
                __Vdly__eq_top__DOT__a__DOT__fw = (7U 
                                                   & ((IData)(vlSelf->eq_top__DOT__a__DOT__fw) 
                                                      - (IData)(1U)));
                vlSelf->eq_top__DOT__a__DOT__ses_st = 0U;
                if ((1U == (IData)(vlSelf->eq_top__DOT__a__DOT__fw))) {
                    __Vdly__eq_top__DOT__a__DOT__fa 
                        = (0x1fffffU & ((IData)(1U) 
                                        + vlSelf->eq_top__DOT__a__DOT__fa));
                    __Vdly__eq_top__DOT__a__DOT__fleft 
                        = (0x7fU & ((IData)(vlSelf->eq_top__DOT__a__DOT__fleft) 
                                    - (IData)(1U)));
                    if ((1U == (IData)(vlSelf->eq_top__DOT__a__DOT__fleft))) {
                        __Vtask_eq_top__DOT__a__DOT__present__8__words 
                            = (0x1ffU & ((IData)(1U) 
                                         + (IData)(vlSelf->eq_top__DOT__a__DOT__wp)));
                        vlSelf->eq_top__DOT__a__DOT__ireason = 2U;
                        vlSelf->eq_top__DOT__a__DOT__cyl 
                            = ((IData)(__Vtask_eq_top__DOT__a__DOT__present__8__words) 
                               << 1U);
                        __Vdly__eq_top__DOT__a__DOT__rp = 0U;
                        vlSelf->eq_top__DOT__a__DOT__status = 0x58U;
                        vlSelf->eq_top__DOT__a__DOT__intrq = 1U;
                        __Vdly__eq_top__DOT__a__DOT__g = 7U;
                        vlSelf->eq_top__DOT__a__DOT__fl 
                            = __Vtask_eq_top__DOT__a__DOT__present__8__words;
                    } else {
                        __Vdly__eq_top__DOT__a__DOT__g = 4U;
                    }
                }
            }
        } else if ((1U & (IData)(vlSelf->eq_top__DOT__a__DOT__g))) {
            if (vlSelf->eq_top__DOT__a__DOT__br_v) {
                if (vlSelf->eq_top__DOT__a__DOT__ses_beat) {
                    vlSelf->eq_top__DOT__a__DOT__bw 
                        = (2U & (vlSelf->eq_top__DOT__a__DOT__pb
                                 [2U] << 1U));
                    vlSelf->eq_top__DOT__a__DOT__ses_st = 1U;
                    __Vdly__eq_top__DOT__a__DOT__fw = 3U;
                } else {
                    vlSelf->eq_top__DOT__a__DOT__bw = 0U;
                    vlSelf->eq_top__DOT__a__DOT__ses_st = 0U;
                    __Vdly__eq_top__DOT__a__DOT__fw = 4U;
                }
                __Vdly__eq_top__DOT__a__DOT__g = 6U;
            }
        } else {
            __Vdly__eq_top__DOT__a__DOT__br_go = 1U;
            __Vdly__eq_top__DOT__a__DOT__br_a = vlSelf->eq_top__DOT__a__DOT__fa;
            __Vdly__eq_top__DOT__a__DOT__g = 5U;
        }
    } else if ((2U & (IData)(vlSelf->eq_top__DOT__a__DOT__g))) {
        if ((1U & (IData)(vlSelf->eq_top__DOT__a__DOT__g))) {
            __Vdly__eq_top__DOT__a__DOT__wp = (0x1ffU 
                                               & ((IData)(1U) 
                                                  + (IData)(vlSelf->eq_top__DOT__a__DOT__wp)));
            if (((0x1ffU & ((IData)(2U) + (0x1feU & 
                                           ((IData)(vlSelf->eq_top__DOT__a__DOT__wp) 
                                            << 1U)))) 
                 >= (IData)(vlSelf->eq_top__DOT__a__DOT__nbytes))) {
                __Vtask_eq_top__DOT__a__DOT__present__9__words 
                    = (0x1ffU & ((IData)(1U) + (IData)(vlSelf->eq_top__DOT__a__DOT__wp)));
                vlSelf->eq_top__DOT__a__DOT__ireason = 2U;
                vlSelf->eq_top__DOT__a__DOT__cyl = 
                    ((IData)(__Vtask_eq_top__DOT__a__DOT__present__9__words) 
                     << 1U);
                __Vdly__eq_top__DOT__a__DOT__rp = 0U;
                vlSelf->eq_top__DOT__a__DOT__status = 0x58U;
                vlSelf->eq_top__DOT__a__DOT__intrq = 1U;
                __Vdly__eq_top__DOT__a__DOT__g = 7U;
                vlSelf->eq_top__DOT__a__DOT__fl = __Vtask_eq_top__DOT__a__DOT__present__9__words;
            }
        } else if (((((((((IData)(vlSelf->eq_top__DOT__a__DOT__o_fin0) 
                          | (IData)(vlSelf->eq_top__DOT__a__DOT__o_71)) 
                         | (IData)(vlSelf->eq_top__DOT__a__DOT__o_11)) 
                        | (IData)(vlSelf->eq_top__DOT__a__DOT__o_12)) 
                       | (IData)(vlSelf->eq_top__DOT__a__DOT__o_13)) 
                      | (IData)(vlSelf->eq_top__DOT__a__DOT__o_14)) 
                     | (IData)(vlSelf->eq_top__DOT__a__DOT__o_15)) 
                    | (IData)(vlSelf->eq_top__DOT__a__DOT__o_20))) {
            if (vlSelf->eq_top__DOT__a__DOT__o_fin0) {
                vlSelf->eq_top__DOT__a__DOT__error = 0U;
                vlSelf->eq_top__DOT__a__DOT__ireason = 3U;
                vlSelf->eq_top__DOT__a__DOT__status = 0x40U;
                vlSelf->eq_top__DOT__a__DOT__intrq = 1U;
                __Vdly__eq_top__DOT__a__DOT__g = 0U;
            } else if (vlSelf->eq_top__DOT__a__DOT__o_71) {
                vlSelf->eq_top__DOT__a__DOT__kconst = 1U;
                vlSelf->eq_top__DOT__a__DOT__nbytes = 6U;
                __Vdly__eq_top__DOT__a__DOT__wp = 0U;
                __Vdly__eq_top__DOT__a__DOT__k_sect = 0U;
                __Vdly__eq_top__DOT__a__DOT__g = 3U;
                vlSelf->eq_top__DOT__a__DOT__secnum 
                    = ((0xf0U & (IData)(vlSelf->eq_top__DOT__a__DOT__secnum)) 
                       | (((0x80U == (IData)(vlSelf->eq_top__DOT__a__DOT__dtype)) 
                           | (0x20U == (IData)(vlSelf->eq_top__DOT__a__DOT__dtype)))
                           ? 1U : 2U));
            } else if (vlSelf->eq_top__DOT__a__DOT__o_11) {
                if (vlSelf->eq_top__DOT__a__DOT__f_11a) {
                    vlSelf->eq_top__DOT__a__DOT__kconst = 2U;
                    vlSelf->eq_top__DOT__a__DOT__nbytes = 8U;
                    __Vdly__eq_top__DOT__a__DOT__wp = 0U;
                    __Vdly__eq_top__DOT__a__DOT__k_sect = 0U;
                    __Vdly__eq_top__DOT__a__DOT__g = 3U;
                } else if (vlSelf->eq_top__DOT__a__DOT__f_11b) {
                    vlSelf->eq_top__DOT__a__DOT__kconst = 3U;
                    vlSelf->eq_top__DOT__a__DOT__nbytes = 0xaU;
                    __Vdly__eq_top__DOT__a__DOT__wp = 0U;
                    __Vdly__eq_top__DOT__a__DOT__k_sect = 0U;
                    __Vdly__eq_top__DOT__a__DOT__g = 3U;
                } else {
                    vlSelf->eq_top__DOT__a__DOT__error = 0x50U;
                    vlSelf->eq_top__DOT__a__DOT__ireason = 3U;
                    vlSelf->eq_top__DOT__a__DOT__status = 0x51U;
                    vlSelf->eq_top__DOT__a__DOT__intrq = 1U;
                    __Vdly__eq_top__DOT__a__DOT__g = 0U;
                }
            } else if (vlSelf->eq_top__DOT__a__DOT__o_12) {
                if (vlSelf->eq_top__DOT__a__DOT__f_11b) {
                    vlSelf->eq_top__DOT__a__DOT__ireason = 0U;
                    vlSelf->eq_top__DOT__a__DOT__cyl = 0xaU;
                    vlSelf->eq_top__DOT__a__DOT__fl = 5U;
                    __Vdly__eq_top__DOT__a__DOT__rp = 0U;
                    vlSelf->eq_top__DOT__a__DOT__status = 0x58U;
                    vlSelf->eq_top__DOT__a__DOT__intrq = 1U;
                    __Vdly__eq_top__DOT__a__DOT__g = 8U;
                } else {
                    vlSelf->eq_top__DOT__a__DOT__error = 0x50U;
                    vlSelf->eq_top__DOT__a__DOT__ireason = 3U;
                    vlSelf->eq_top__DOT__a__DOT__status = 0x51U;
                    vlSelf->eq_top__DOT__a__DOT__intrq = 1U;
                    __Vdly__eq_top__DOT__a__DOT__g = 0U;
                }
            } else if (vlSelf->eq_top__DOT__a__DOT__o_13) {
                vlSelf->eq_top__DOT__a__DOT__kconst = 5U;
                vlSelf->eq_top__DOT__a__DOT__nbytes = 0xaU;
                __Vdly__eq_top__DOT__a__DOT__wp = 0U;
                __Vdly__eq_top__DOT__a__DOT__k_sect = 0U;
                __Vdly__eq_top__DOT__a__DOT__g = 3U;
            } else if (vlSelf->eq_top__DOT__a__DOT__o_14) {
                if (vlSelf->eq_top__DOT__a__DOT__f_toc) {
                    __Vtask_eq_top__DOT__a__DOT__start_fill__13__a 
                        = (0x1fffffU & ((IData)(0xffe00U) 
                                        + ((1U & vlSelf->eq_top__DOT__a__DOT__pb
                                            [1U]) ? 0x40U
                                            : 0U)));
                    __Vdly__eq_top__DOT__a__DOT__k_sect = 0U;
                    vlSelf->eq_top__DOT__a__DOT__ses_beat = 0U;
                    __Vdly__eq_top__DOT__a__DOT__fa 
                        = __Vtask_eq_top__DOT__a__DOT__start_fill__13__a;
                    __Vdly__eq_top__DOT__a__DOT__fleft = 0x33U;
                    __Vdly__eq_top__DOT__a__DOT__wp = 0U;
                    __Vdly__eq_top__DOT__a__DOT__g = 4U;
                } else {
                    vlSelf->eq_top__DOT__a__DOT__error = 0x50U;
                    vlSelf->eq_top__DOT__a__DOT__ireason = 3U;
                    vlSelf->eq_top__DOT__a__DOT__status = 0x51U;
                    vlSelf->eq_top__DOT__a__DOT__intrq = 1U;
                    __Vdly__eq_top__DOT__a__DOT__g = 0U;
                }
            } else if (vlSelf->eq_top__DOT__a__DOT__o_15) {
                if (vlSelf->eq_top__DOT__a__DOT__f_ses) {
                    __Vtask_eq_top__DOT__a__DOT__start_fill__15__a 
                        = (0x1fffffU & ((IData)(0xffe81U) 
                                        + (3U & (vlSelf->eq_top__DOT__a__DOT__pb
                                                 [2U] 
                                                 >> 1U))));
                    __Vdly__eq_top__DOT__a__DOT__k_sect = 0U;
                    vlSelf->eq_top__DOT__a__DOT__ses_beat = 1U;
                    __Vdly__eq_top__DOT__a__DOT__fa 
                        = __Vtask_eq_top__DOT__a__DOT__start_fill__15__a;
                    __Vdly__eq_top__DOT__a__DOT__fleft = 1U;
                    __Vdly__eq_top__DOT__a__DOT__wp = 0U;
                    __Vdly__eq_top__DOT__a__DOT__g = 4U;
                } else {
                    vlSelf->eq_top__DOT__a__DOT__error = 0x50U;
                    vlSelf->eq_top__DOT__a__DOT__ireason = 3U;
                    vlSelf->eq_top__DOT__a__DOT__status = 0x51U;
                    vlSelf->eq_top__DOT__a__DOT__intrq = 1U;
                    __Vdly__eq_top__DOT__a__DOT__g = 0U;
                }
            } else {
                vlSelf->eq_top__DOT__a__DOT__error = 0U;
                vlSelf->eq_top__DOT__a__DOT__ireason = 3U;
                vlSelf->eq_top__DOT__a__DOT__status = 0x40U;
                vlSelf->eq_top__DOT__a__DOT__intrq = 1U;
                __Vdly__eq_top__DOT__a__DOT__g = 0U;
            }
        } else if (vlSelf->eq_top__DOT__a__DOT__o_30) {
            __Vdly__eq_top__DOT__a__DOT__fad = vlSelf->eq_top__DOT__a__DOT__pfad;
            __Vdly__eq_top__DOT__a__DOT__scnt = vlSelf->eq_top__DOT__a__DOT__pcnt;
            __Vdly__eq_top__DOT__a__DOT__sbeat = 0U;
            if ((0x10U & vlSelf->eq_top__DOT__a__DOT__pb
                 [1U])) {
                vlSelf->eq_top__DOT__a__DOT__beats_s = 0x126U;
                vlSelf->eq_top__DOT__a__DOT__soffb = 0U;
            } else {
                vlSelf->eq_top__DOT__a__DOT__beats_s = 0x100U;
                vlSelf->eq_top__DOT__a__DOT__soffb 
                    = (((vlSelf->eq_top__DOT__a__DOT__pb
                         [1U] >> 6U) & (0x20U == (IData)(vlSelf->eq_top__DOT__a__DOT__dtype)))
                        ? 3U : 2U);
            }
            __Vdly__eq_top__DOT__a__DOT__k_sect = 1U;
            vlSelf->eq_top__DOT__a__DOT__ses_beat = 0U;
            if ((0U == (IData)(vlSelf->eq_top__DOT__a__DOT__pcnt))) {
                vlSelf->eq_top__DOT__a__DOT__error = 0U;
                vlSelf->eq_top__DOT__a__DOT__ireason = 3U;
                vlSelf->eq_top__DOT__a__DOT__status = 0x40U;
                vlSelf->eq_top__DOT__a__DOT__intrq = 1U;
                __Vdly__eq_top__DOT__a__DOT__g = 0U;
            } else {
                __Vdly__eq_top__DOT__a__DOT__g = 0xaU;
            }
        } else if (vlSelf->eq_top__DOT__a__DOT__o_40) {
            if (vlSelf->eq_top__DOT__a__DOT__f_scd) {
                vlSelf->eq_top__DOT__a__DOT__kconst = 4U;
                vlSelf->eq_top__DOT__a__DOT__scd_f0 
                    = (0U == vlSelf->eq_top__DOT__a__DOT__pb
                       [1U]);
                vlSelf->eq_top__DOT__a__DOT__nbytes 
                    = vlSelf->eq_top__DOT__a__DOT__pb
                    [4U];
                __Vdly__eq_top__DOT__a__DOT__wp = 0U;
                __Vdly__eq_top__DOT__a__DOT__k_sect = 0U;
                __Vdly__eq_top__DOT__a__DOT__g = 3U;
            } else {
                vlSelf->eq_top__DOT__a__DOT__error = 4U;
                vlSelf->eq_top__DOT__a__DOT__ireason = 3U;
                vlSelf->eq_top__DOT__a__DOT__status = 0x51U;
                vlSelf->eq_top__DOT__a__DOT__intrq = 1U;
                __Vdly__eq_top__DOT__a__DOT__g = 0U;
            }
        } else {
            vlSelf->eq_top__DOT__a__DOT__error = 4U;
            vlSelf->eq_top__DOT__a__DOT__ireason = 3U;
            vlSelf->eq_top__DOT__a__DOT__status = 0x51U;
            vlSelf->eq_top__DOT__a__DOT__intrq = 1U;
            __Vdly__eq_top__DOT__a__DOT__g = 0U;
        }
    }
    vlSelf->eq_top__DOT__b__DOT__inw_q = __Vdly__eq_top__DOT__b__DOT__inw_q;
    vlSelf->eq_top__DOT__b__DOT__dfin = __Vdly__eq_top__DOT__b__DOT__dfin;
    if (vlSelf->rst) {
        vlSelf->eq_top__DOT__b__DOT__dma_dir = 0U;
        vlSelf->eq_top__DOT__b__DOT__drvsel = 0U;
        vlSelf->eq_top__DOT__b__DOT__dma_a = 0U;
        vlSelf->eq_top__DOT__b__DOT__nien = 0U;
        vlSelf->eq_top__DOT__a__DOT__dma_dir = 0U;
        vlSelf->eq_top__DOT__a__DOT__drvsel = 0U;
        vlSelf->eq_top__DOT__a__DOT__dma_a = 0U;
        vlSelf->eq_top__DOT__a__DOT__nien = 0U;
        vlSelf->eq_top__DOT__b__DOT__dwt = 0U;
        __Vdly__eq_top__DOT__b__DOT__nw = 0U;
        __Vdly__eq_top__DOT__b__DOT__g = 0U;
        vlSelf->eq_top__DOT__b__DOT__status = 0U;
        vlSelf->eq_top__DOT__b__DOT__error = 0U;
        vlSelf->eq_top__DOT__b__DOT__ireason = 0U;
        vlSelf->eq_top__DOT__b__DOT__secnum = 6U;
        vlSelf->eq_top__DOT__b__DOT__cyl = 0U;
        vlSelf->eq_top__DOT__b__DOT__intrq = 0U;
        __Vdly__eq_top__DOT__b__DOT__dma_go = 0U;
        vlSelf->eq_top__DOT__b__DOT__dma_busy = 0U;
        __Vdly__eq_top__DOT__b__DOT__gd_lend = 0U;
        vlSelf->eq_top__DOT__b__DOT__win_lo = 0U;
        vlSelf->eq_top__DOT__b__DOT__win_n = 0U;
        __Vdly__eq_top__DOT__b__DOT__dtype = 0U;
        __Vdly__eq_top__DOT__b__DOT__ntoc = 0U;
        __Vdly__eq_top__DOT__b__DOT__nsess = 0U;
        vlSelf->b_wreq = 0U;
        __Vdly__eq_top__DOT__b__DOT__dma_wa = 0U;
        vlSelf->eq_top__DOT__b__DOT__dma_wa = __Vdly__eq_top__DOT__b__DOT__dma_wa;
        vlSelf->eq_top__DOT__b__DOT__dma_go = __Vdly__eq_top__DOT__b__DOT__dma_go;
        vlSelf->eq_top__DOT__b__DOT__dflag = __Vdly__eq_top__DOT__b__DOT__dflag;
        vlSelf->eq_top__DOT__b__DOT__pw = __Vdly__eq_top__DOT__b__DOT__pw;
        vlSelf->eq_top__DOT__b__DOT__rp = __Vdly__eq_top__DOT__b__DOT__rp;
        vlSelf->eq_top__DOT__b__DOT__nw = __Vdly__eq_top__DOT__b__DOT__nw;
        vlSelf->eq_top__DOT__b__DOT__dtype = __Vdly__eq_top__DOT__b__DOT__dtype;
        vlSelf->eq_top__DOT__b__DOT__scnt = __Vdly__eq_top__DOT__b__DOT__scnt;
        vlSelf->eq_top__DOT__b__DOT__k_sect = __Vdly__eq_top__DOT__b__DOT__k_sect;
        vlSelf->eq_top__DOT__b__DOT__fa = __Vdly__eq_top__DOT__b__DOT__fa;
        vlSelf->eq_top__DOT__b__DOT__fleft = __Vdly__eq_top__DOT__b__DOT__fleft;
        vlSelf->eq_top__DOT__b__DOT__fw = __Vdly__eq_top__DOT__b__DOT__fw;
        vlSelf->eq_top__DOT__b__DOT__fad = __Vdly__eq_top__DOT__b__DOT__fad;
        vlSelf->eq_top__DOT__b__DOT__sbeat = __Vdly__eq_top__DOT__b__DOT__sbeat;
        vlSelf->eq_top__DOT__b__DOT__g = __Vdly__eq_top__DOT__b__DOT__g;
        vlSelf->eq_top__DOT__b__DOT__gd_lend = __Vdly__eq_top__DOT__b__DOT__gd_lend;
        vlSelf->eq_top__DOT__b__DOT__wp = __Vdly__eq_top__DOT__b__DOT__wp;
        vlSelf->eq_top__DOT__a__DOT__inw_q = __Vdly__eq_top__DOT__a__DOT__inw_q;
        vlSelf->eq_top__DOT__a__DOT__dfin = __Vdly__eq_top__DOT__a__DOT__dfin;
        vlSelf->eq_top__DOT__a__DOT__dwt = 0U;
        __Vdly__eq_top__DOT__a__DOT__nw = 0U;
        __Vdly__eq_top__DOT__a__DOT__g = 0U;
        vlSelf->eq_top__DOT__a__DOT__status = 0U;
        vlSelf->eq_top__DOT__a__DOT__error = 0U;
        vlSelf->eq_top__DOT__a__DOT__ireason = 0U;
        vlSelf->eq_top__DOT__a__DOT__secnum = 6U;
        vlSelf->eq_top__DOT__a__DOT__cyl = 0U;
        vlSelf->eq_top__DOT__a__DOT__intrq = 0U;
        __Vdly__eq_top__DOT__a__DOT__dma_go = 0U;
        vlSelf->eq_top__DOT__a__DOT__dma_busy = 0U;
        __Vdly__eq_top__DOT__a__DOT__gd_lend = 0U;
        vlSelf->eq_top__DOT__a__DOT__win_lo = 0U;
        vlSelf->eq_top__DOT__a__DOT__win_n = 0U;
        __Vdly__eq_top__DOT__a__DOT__dtype = 0U;
        __Vdly__eq_top__DOT__a__DOT__ntoc = 0U;
        __Vdly__eq_top__DOT__a__DOT__nsess = 0U;
        vlSelf->a_wreq = 0U;
        __Vdly__eq_top__DOT__a__DOT__dma_wa = 0U;
    } else {
        vlSelf->eq_top__DOT__b__DOT__dma_wa = __Vdly__eq_top__DOT__b__DOT__dma_wa;
        vlSelf->eq_top__DOT__b__DOT__dma_go = __Vdly__eq_top__DOT__b__DOT__dma_go;
        vlSelf->eq_top__DOT__b__DOT__dflag = __Vdly__eq_top__DOT__b__DOT__dflag;
        vlSelf->eq_top__DOT__b__DOT__pw = __Vdly__eq_top__DOT__b__DOT__pw;
        vlSelf->eq_top__DOT__b__DOT__rp = __Vdly__eq_top__DOT__b__DOT__rp;
        vlSelf->eq_top__DOT__b__DOT__nw = __Vdly__eq_top__DOT__b__DOT__nw;
        vlSelf->eq_top__DOT__b__DOT__dtype = __Vdly__eq_top__DOT__b__DOT__dtype;
        vlSelf->eq_top__DOT__b__DOT__scnt = __Vdly__eq_top__DOT__b__DOT__scnt;
        vlSelf->eq_top__DOT__b__DOT__k_sect = __Vdly__eq_top__DOT__b__DOT__k_sect;
        vlSelf->eq_top__DOT__b__DOT__fa = __Vdly__eq_top__DOT__b__DOT__fa;
        vlSelf->eq_top__DOT__b__DOT__fleft = __Vdly__eq_top__DOT__b__DOT__fleft;
        vlSelf->eq_top__DOT__b__DOT__fw = __Vdly__eq_top__DOT__b__DOT__fw;
        vlSelf->eq_top__DOT__b__DOT__fad = __Vdly__eq_top__DOT__b__DOT__fad;
        vlSelf->eq_top__DOT__b__DOT__sbeat = __Vdly__eq_top__DOT__b__DOT__sbeat;
        vlSelf->eq_top__DOT__b__DOT__g = __Vdly__eq_top__DOT__b__DOT__g;
        vlSelf->eq_top__DOT__b__DOT__gd_lend = __Vdly__eq_top__DOT__b__DOT__gd_lend;
        vlSelf->eq_top__DOT__b__DOT__wp = __Vdly__eq_top__DOT__b__DOT__wp;
        vlSelf->eq_top__DOT__a__DOT__inw_q = __Vdly__eq_top__DOT__a__DOT__inw_q;
        vlSelf->eq_top__DOT__a__DOT__dfin = __Vdly__eq_top__DOT__a__DOT__dfin;
    }
    vlSelf->eq_top__DOT__a__DOT__dma_wa = __Vdly__eq_top__DOT__a__DOT__dma_wa;
    vlSelf->eq_top__DOT__a__DOT__dma_go = __Vdly__eq_top__DOT__a__DOT__dma_go;
    vlSelf->eq_top__DOT__a__DOT__dflag = __Vdly__eq_top__DOT__a__DOT__dflag;
    vlSelf->eq_top__DOT__a__DOT__pw = __Vdly__eq_top__DOT__a__DOT__pw;
    vlSelf->eq_top__DOT__a__DOT__rp = __Vdly__eq_top__DOT__a__DOT__rp;
    vlSelf->eq_top__DOT__a__DOT__nw = __Vdly__eq_top__DOT__a__DOT__nw;
    vlSelf->eq_top__DOT__a__DOT__dtype = __Vdly__eq_top__DOT__a__DOT__dtype;
    vlSelf->eq_top__DOT__a__DOT__scnt = __Vdly__eq_top__DOT__a__DOT__scnt;
    vlSelf->eq_top__DOT__a__DOT__k_sect = __Vdly__eq_top__DOT__a__DOT__k_sect;
    vlSelf->eq_top__DOT__a__DOT__fa = __Vdly__eq_top__DOT__a__DOT__fa;
    vlSelf->eq_top__DOT__a__DOT__fleft = __Vdly__eq_top__DOT__a__DOT__fleft;
    vlSelf->eq_top__DOT__a__DOT__fw = __Vdly__eq_top__DOT__a__DOT__fw;
    vlSelf->eq_top__DOT__a__DOT__fad = __Vdly__eq_top__DOT__a__DOT__fad;
    vlSelf->eq_top__DOT__a__DOT__sbeat = __Vdly__eq_top__DOT__a__DOT__sbeat;
    vlSelf->eq_top__DOT__a__DOT__g = __Vdly__eq_top__DOT__a__DOT__g;
    vlSelf->eq_top__DOT__a__DOT__gd_lend = __Vdly__eq_top__DOT__a__DOT__gd_lend;
    vlSelf->eq_top__DOT__a__DOT__wp = __Vdly__eq_top__DOT__a__DOT__wp;
    vlSelf->b_icmd = ((~ (IData)(vlSelf->eq_top__DOT__b__DOT__nien)) 
                      & (IData)(vlSelf->eq_top__DOT__b__DOT__intrq));
    vlSelf->eq_top__DOT__b__DOT__sect_b = (0x1fffffU 
                                           & ((IData)(0x100000U) 
                                              + (vlSelf->eq_top__DOT__b__DOT__rbase 
                                                 + 
                                                 ((IData)(vlSelf->eq_top__DOT__b__DOT__soffb) 
                                                  + (IData)(vlSelf->eq_top__DOT__b__DOT__sbeat)))));
    vlSelf->eq_top__DOT__b__DOT__ff_we = 0U;
    vlSelf->eq_top__DOT__b__DOT__gd_shown = (0x1ffffe0U 
                                             & (((IData)(vlSelf->eq_top__DOT__b__DOT__dma_busy)
                                                  ? 
                                                 ((0x100000U 
                                                   & ((0xfffffU 
                                                       & (vlSelf->eq_top__DOT__b__DOT__gd_lend 
                                                          >> 2U)) 
                                                      - (IData)(0x40U)))
                                                   ? 0U
                                                   : 
                                                  ((vlSelf->eq_top__DOT__b__DOT__gd_lend 
                                                    >> 2U) 
                                                   - (IData)(0x40U)))
                                                  : 
                                                 (vlSelf->eq_top__DOT__b__DOT__gd_lend 
                                                  >> 2U)) 
                                                << 5U));
    if ((3U == (IData)(vlSelf->eq_top__DOT__b__DOT__g))) {
        vlSelf->eq_top__DOT__b__DOT__ff_we = 1U;
    } else if ((6U == (IData)(vlSelf->eq_top__DOT__b__DOT__g))) {
        vlSelf->eq_top__DOT__b__DOT__ff_we = 1U;
    } else if (((1U == (IData)(vlSelf->eq_top__DOT__b__DOT__g)) 
                | (8U == (IData)(vlSelf->eq_top__DOT__b__DOT__g)))) {
        vlSelf->eq_top__DOT__b__DOT__ff_we = 0U;
    }
    eq_top__DOT__b__DOT__cb0 = ((5U == (IData)(vlSelf->eq_top__DOT__b__DOT__kconst))
                                 ? ((0U == (IData)(vlSelf->eq_top__DOT__b__DOT__wp))
                                     ? 0xf0U : 0U) : 
                                ((4U == (IData)(vlSelf->eq_top__DOT__b__DOT__kconst))
                                  ? ([&]() {
                    vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__21__f0 
                        = vlSelf->eq_top__DOT__b__DOT__scd_f0;
                    vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__21__n 
                        = (0x1feU & ((IData)(vlSelf->eq_top__DOT__b__DOT__wp) 
                                     << 1U));
                    {
                        if ((3U == (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__21__n))) {
                            vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__21__Vfuncout 
                                = ((IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__21__f0)
                                    ? 0x64U : 0xeU);
                            goto __Vlabel1;
                        }
                        if ((1U & ((4U > (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__21__n)) 
                                   | (~ (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__21__f0))))) {
                            vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__21__Vfuncout = 0U;
                            goto __Vlabel1;
                        }
                        vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__21__Vfuncout 
                            = ((0x54U > (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__21__n))
                                ? 0x3fU : 0x7fU);
                        __Vlabel1: ;
                    }
                }(), (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__21__Vfuncout))
                                  : ((IData)((8U == 
                                              (0xfU 
                                               & (IData)(vlSelf->eq_top__DOT__b__DOT__wp))))
                                      ? 0U : ([&]() {
                        vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i 
                            = (6U & ((IData)(vlSelf->eq_top__DOT__b__DOT__wp) 
                                     << 1U));
                        vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__k 
                            = vlSelf->eq_top__DOT__b__DOT__kconst;
                        vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__Vfuncout 
                            = ((1U == (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__k))
                                ? ((4U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i))
                                    ? ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i))
                                        ? 0x1fU : (
                                                   (1U 
                                                    & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i))
                                                    ? 0x1fU
                                                    : 0x6aU))
                                    : ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i))
                                        ? ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i))
                                            ? 0xcaU
                                            : 0xdU)
                                        : ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i))
                                            ? 6U : 0xbaU)))
                                : ((2U == (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__k))
                                    ? ((4U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i))
                                        ? ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i))
                                            ? ((1U 
                                                & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i))
                                                ? 0x37U
                                                : 0x30U)
                                            : ((1U 
                                                & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i))
                                                ? 0x2eU
                                                : 0x35U))
                                        : ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i))
                                            ? ((1U 
                                                & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i))
                                                ? 0x20U
                                                : 0x76U)
                                            : ((1U 
                                                & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i))
                                                ? 0x65U
                                                : 0x52U)))
                                    : 0U));
                    }(), (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__Vfuncout)))));
    eq_top__DOT__b__DOT__cb1 = ((4U == (IData)(vlSelf->eq_top__DOT__b__DOT__kconst))
                                 ? ([&]() {
                vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__23__f0 
                    = vlSelf->eq_top__DOT__b__DOT__scd_f0;
                vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__23__n 
                    = (1U | (0x1feU & ((IData)(vlSelf->eq_top__DOT__b__DOT__wp) 
                                       << 1U)));
                {
                    if ((3U == (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__23__n))) {
                        vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__23__Vfuncout 
                            = ((IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__23__f0)
                                ? 0x64U : 0xeU);
                        goto __Vlabel2;
                    }
                    if ((1U & ((4U > (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__23__n)) 
                               | (~ (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__23__f0))))) {
                        vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__23__Vfuncout = 0U;
                        goto __Vlabel2;
                    }
                    vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__23__Vfuncout 
                        = ((0x54U > (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__23__n))
                            ? 0x3fU : 0x7fU);
                    __Vlabel2: ;
                }
            }(), (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__23__Vfuncout))
                                 : ([&]() {
                vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i 
                    = (1U | (6U & ((IData)(vlSelf->eq_top__DOT__b__DOT__wp) 
                                   << 1U)));
                vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__k 
                    = vlSelf->eq_top__DOT__b__DOT__kconst;
                vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__Vfuncout 
                    = ((1U == (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__k))
                        ? ((4U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i))
                            ? ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i))
                                ? 0x1fU : ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i))
                                            ? 0x1fU
                                            : 0x6aU))
                            : ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i))
                                ? ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i))
                                    ? 0xcaU : 0xdU)
                                : ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i))
                                    ? 6U : 0xbaU)))
                        : ((2U == (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__k))
                            ? ((4U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i))
                                ? ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i))
                                    ? ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i))
                                        ? 0x37U : 0x30U)
                                    : ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i))
                                        ? 0x2eU : 0x35U))
                                : ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i))
                                    ? ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i))
                                        ? 0x20U : 0x76U)
                                    : ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i))
                                        ? 0x65U : 0x52U)))
                            : 0U));
            }(), (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__Vfuncout)));
    vlSelf->eq_top__DOT__b__DOT__pres_q = vlSelf->disc_present;
    vlSelf->eq_top__DOT__b__DOT__br_v = 0U;
    if (vlSelf->eq_top__DOT__b__DOT__br_go) {
        __Vdly__b_rreq = 1U;
        vlSelf->b_raddr = vlSelf->eq_top__DOT__b__DOT__br_a;
        __Vdly__eq_top__DOT__b__DOT__br_busy = 1U;
    }
    if (((IData)(vlSelf->b_rreq) & (IData)(vlSelf->m_rd_ready))) {
        __Vdly__b_rreq = 0U;
    }
    if (((IData)(vlSelf->eq_top__DOT__b__DOT__br_busy) 
         & (IData)(vlSelf->m_rd_valid))) {
        vlSelf->eq_top__DOT__b__DOT__br_q = vlSelf->m_rd_data;
        vlSelf->eq_top__DOT__b__DOT__br_v = 1U;
        __Vdly__eq_top__DOT__b__DOT__br_busy = 0U;
    }
    vlSelf->eq_top__DOT__b__DOT__pfad = ((0xff0000U 
                                          & vlSelf->eq_top__DOT__b__DOT__pkt[0U]) 
                                         | ((0xff00U 
                                             & (vlSelf->eq_top__DOT__b__DOT__pkt[0U] 
                                                >> 0x10U)) 
                                            | (0xffU 
                                               & vlSelf->eq_top__DOT__b__DOT__pkt[1U])));
    vlSelf->eq_top__DOT__b__DOT__pcnt = ((0xff00U & 
                                          vlSelf->eq_top__DOT__b__DOT__pkt[2U]) 
                                         | (0xffU & 
                                            (vlSelf->eq_top__DOT__b__DOT__pkt[2U] 
                                             >> 0x10U)));
    vlSelf->eq_top__DOT__b__DOT__f_11a = ((0x12U == 
                                           vlSelf->eq_top__DOT__b__DOT__pb
                                           [2U]) & 
                                          (8U == vlSelf->eq_top__DOT__b__DOT__pb
                                           [4U]));
    vlSelf->eq_top__DOT__b__DOT__f_11b = ((0U == vlSelf->eq_top__DOT__b__DOT__pb
                                           [2U]) & 
                                          (0xaU == 
                                           vlSelf->eq_top__DOT__b__DOT__pb
                                           [4U]));
    vlSelf->eq_top__DOT__b__DOT__f_scd = ((0U == vlSelf->eq_top__DOT__b__DOT__pb
                                           [3U]) & 
                                          (((1U == 
                                             vlSelf->eq_top__DOT__b__DOT__pb
                                             [1U]) 
                                            & (0xeU 
                                               == vlSelf->eq_top__DOT__b__DOT__pb
                                               [4U])) 
                                           | ((0U == 
                                               vlSelf->eq_top__DOT__b__DOT__pb
                                               [1U]) 
                                              & (0x64U 
                                                 == 
                                                 vlSelf->eq_top__DOT__b__DOT__pb
                                                 [4U]))));
    vlSelf->eq_top__DOT__b__DOT__f_toc = (vlSelf->eq_top__DOT__b__DOT__pb
                                          [1U] < (IData)(vlSelf->eq_top__DOT__b__DOT__ntoc));
    vlSelf->eq_top__DOT__b__DOT__f_ses = (vlSelf->eq_top__DOT__b__DOT__pb
                                          [2U] < (IData)(vlSelf->eq_top__DOT__b__DOT__nsess));
    eq_top__DOT__b__DOT__unnamedblk1__DOT__opn = ((0xa0U 
                                                   == (IData)(vlSelf->eq_top__DOT__b__DOT__op))
                                                   ? 
                                                  vlSelf->eq_top__DOT__b__DOT__pb
                                                  [0U]
                                                   : 0xffU);
    vlSelf->eq_top__DOT__b__DOT__o_fin0 = ((0U == (IData)(eq_top__DOT__b__DOT__unnamedblk1__DOT__opn)) 
                                           | (0x70U 
                                              == (IData)(eq_top__DOT__b__DOT__unnamedblk1__DOT__opn)));
    vlSelf->eq_top__DOT__b__DOT__o_71 = (0x71U == (IData)(eq_top__DOT__b__DOT__unnamedblk1__DOT__opn));
    vlSelf->eq_top__DOT__b__DOT__o_11 = (0x11U == (IData)(eq_top__DOT__b__DOT__unnamedblk1__DOT__opn));
    vlSelf->eq_top__DOT__b__DOT__o_12 = (0x12U == (IData)(eq_top__DOT__b__DOT__unnamedblk1__DOT__opn));
    vlSelf->eq_top__DOT__b__DOT__o_13 = (0x13U == (IData)(eq_top__DOT__b__DOT__unnamedblk1__DOT__opn));
    vlSelf->eq_top__DOT__b__DOT__o_14 = (0x14U == (IData)(eq_top__DOT__b__DOT__unnamedblk1__DOT__opn));
    vlSelf->eq_top__DOT__b__DOT__o_15 = (0x15U == (IData)(eq_top__DOT__b__DOT__unnamedblk1__DOT__opn));
    vlSelf->eq_top__DOT__b__DOT__o_20 = ((0x20U == (IData)(eq_top__DOT__b__DOT__unnamedblk1__DOT__opn)) 
                                         | (0x21U == (IData)(eq_top__DOT__b__DOT__unnamedblk1__DOT__opn)));
    vlSelf->eq_top__DOT__b__DOT__o_30 = (0x30U == (IData)(eq_top__DOT__b__DOT__unnamedblk1__DOT__opn));
    vlSelf->eq_top__DOT__b__DOT__o_40 = (0x40U == (IData)(eq_top__DOT__b__DOT__unnamedblk1__DOT__opn));
    vlSelf->a_icmd = ((~ (IData)(vlSelf->eq_top__DOT__a__DOT__nien)) 
                      & (IData)(vlSelf->eq_top__DOT__a__DOT__intrq));
    vlSelf->eq_top__DOT__a__DOT__sect_b = (0x1fffffU 
                                           & ((IData)(0x100000U) 
                                              + (vlSelf->eq_top__DOT__a__DOT__rbase 
                                                 + 
                                                 ((IData)(vlSelf->eq_top__DOT__a__DOT__soffb) 
                                                  + (IData)(vlSelf->eq_top__DOT__a__DOT__sbeat)))));
    vlSelf->eq_top__DOT__a__DOT__ff_we = 0U;
    vlSelf->eq_top__DOT__a__DOT__w_be = vlSelf->p_be;
    vlSelf->eq_top__DOT__a__DOT__gd_shown = (0x1ffffe0U 
                                             & (((IData)(vlSelf->eq_top__DOT__a__DOT__dma_busy)
                                                  ? 
                                                 ((0x100U 
                                                   < vlSelf->eq_top__DOT__a__DOT__gd_lend)
                                                   ? 
                                                  (0xfffffU 
                                                   & ((vlSelf->eq_top__DOT__a__DOT__gd_lend 
                                                       - (IData)(0x100U)) 
                                                      >> 2U))
                                                   : 0U)
                                                  : 
                                                 (vlSelf->eq_top__DOT__a__DOT__gd_lend 
                                                  >> 2U)) 
                                                << 5U));
    if (vlSelf->rst) {
        vlSelf->eq_top__DOT__b__DOT__pres_q = 0U;
        __Vdly__b_rreq = 0U;
        __Vdly__eq_top__DOT__b__DOT__br_busy = 0U;
    }
    if (vlSelf->eq_top__DOT__a__DOT__w_v) {
        if ((6U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
            if ((0x21U == (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                vlSelf->eq_top__DOT__b__DOT__feat = 
                    (0xffU & vlSelf->eq_top__DOT__a__DOT__w_data);
            }
        }
    }
    if (vlSelf->rst) {
        vlSelf->eq_top__DOT__b__DOT__feat = 0U;
    }
    if (vlSelf->eq_top__DOT__a__DOT__w_v) {
        if ((6U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
            if ((0x21U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                if ((0x22U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                    if ((0x23U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                        if ((0x24U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                            if ((0x25U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                if ((0x26U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                    if ((0x101U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                        if ((0x102U 
                                             == (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                            vlSelf->eq_top__DOT__b__DOT__dma_len 
                                                = vlSelf->eq_top__DOT__a__DOT__w_data;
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
    if (vlSelf->rst) {
        vlSelf->eq_top__DOT__b__DOT__dma_len = 0U;
    }
    if (vlSelf->eq_top__DOT__a__DOT__w_v) {
        if ((6U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
            if ((0x21U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                if ((0x22U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                    if ((0x23U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                        if ((0x24U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                            if ((0x25U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                if ((0x26U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                    if ((0x101U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                        if ((0x102U 
                                             != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                            if ((0x103U 
                                                 != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                                if (
                                                    (0x105U 
                                                     == (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                                    vlSelf->eq_top__DOT__b__DOT__dma_en 
                                                        = 
                                                        (1U 
                                                         & vlSelf->eq_top__DOT__a__DOT__w_data);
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
    }
    if (vlSelf->rst) {
        vlSelf->eq_top__DOT__b__DOT__dma_en = 0U;
    }
    if ((3U == (IData)(vlSelf->eq_top__DOT__a__DOT__g))) {
        vlSelf->eq_top__DOT__a__DOT__ff_we = 1U;
    } else if ((6U == (IData)(vlSelf->eq_top__DOT__a__DOT__g))) {
        vlSelf->eq_top__DOT__a__DOT__ff_we = 1U;
    } else if (((1U == (IData)(vlSelf->eq_top__DOT__a__DOT__g)) 
                | (8U == (IData)(vlSelf->eq_top__DOT__a__DOT__g)))) {
        vlSelf->eq_top__DOT__a__DOT__ff_we = 0U;
    }
    eq_top__DOT__a__DOT__cb0 = ((5U == (IData)(vlSelf->eq_top__DOT__a__DOT__kconst))
                                 ? ((0U == (IData)(vlSelf->eq_top__DOT__a__DOT__wp))
                                     ? 0xf0U : 0U) : 
                                ((4U == (IData)(vlSelf->eq_top__DOT__a__DOT__kconst))
                                  ? ([&]() {
                    vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__0__f0 
                        = vlSelf->eq_top__DOT__a__DOT__scd_f0;
                    vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__0__n 
                        = (0x1feU & ((IData)(vlSelf->eq_top__DOT__a__DOT__wp) 
                                     << 1U));
                    {
                        if ((3U == (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__0__n))) {
                            vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__0__Vfuncout 
                                = ((IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__0__f0)
                                    ? 0x64U : 0xeU);
                            goto __Vlabel3;
                        }
                        if ((1U & ((4U > (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__0__n)) 
                                   | (~ (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__0__f0))))) {
                            vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__0__Vfuncout = 0U;
                            goto __Vlabel3;
                        }
                        vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__0__Vfuncout 
                            = ((0x54U > (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__0__n))
                                ? 0x3fU : 0x7fU);
                        __Vlabel3: ;
                    }
                }(), (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__0__Vfuncout))
                                  : ((IData)((8U == 
                                              (0xfU 
                                               & (IData)(vlSelf->eq_top__DOT__a__DOT__wp))))
                                      ? 0U : ([&]() {
                        vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i 
                            = (6U & ((IData)(vlSelf->eq_top__DOT__a__DOT__wp) 
                                     << 1U));
                        vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__k 
                            = vlSelf->eq_top__DOT__a__DOT__kconst;
                        vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__Vfuncout 
                            = ((1U == (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__k))
                                ? ((4U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i))
                                    ? ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i))
                                        ? 0x1fU : (
                                                   (1U 
                                                    & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i))
                                                    ? 0x1fU
                                                    : 0x6aU))
                                    : ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i))
                                        ? ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i))
                                            ? 0xcaU
                                            : 0xdU)
                                        : ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i))
                                            ? 6U : 0xbaU)))
                                : ((2U == (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__k))
                                    ? ((4U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i))
                                        ? ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i))
                                            ? ((1U 
                                                & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i))
                                                ? 0x37U
                                                : 0x30U)
                                            : ((1U 
                                                & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i))
                                                ? 0x2eU
                                                : 0x35U))
                                        : ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i))
                                            ? ((1U 
                                                & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i))
                                                ? 0x20U
                                                : 0x76U)
                                            : ((1U 
                                                & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i))
                                                ? 0x65U
                                                : 0x52U)))
                                    : 0U));
                    }(), (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__Vfuncout)))));
    eq_top__DOT__a__DOT__cb1 = ((4U == (IData)(vlSelf->eq_top__DOT__a__DOT__kconst))
                                 ? ([&]() {
                vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__2__f0 
                    = vlSelf->eq_top__DOT__a__DOT__scd_f0;
                vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__2__n 
                    = (1U | (0x1feU & ((IData)(vlSelf->eq_top__DOT__a__DOT__wp) 
                                       << 1U)));
                {
                    if ((3U == (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__2__n))) {
                        vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__2__Vfuncout 
                            = ((IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__2__f0)
                                ? 0x64U : 0xeU);
                        goto __Vlabel4;
                    }
                    if ((1U & ((4U > (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__2__n)) 
                               | (~ (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__2__f0))))) {
                        vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__2__Vfuncout = 0U;
                        goto __Vlabel4;
                    }
                    vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__2__Vfuncout 
                        = ((0x54U > (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__2__n))
                            ? 0x3fU : 0x7fU);
                    __Vlabel4: ;
                }
            }(), (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__2__Vfuncout))
                                 : ([&]() {
                vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i 
                    = (1U | (6U & ((IData)(vlSelf->eq_top__DOT__a__DOT__wp) 
                                   << 1U)));
                vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__k 
                    = vlSelf->eq_top__DOT__a__DOT__kconst;
                vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__Vfuncout 
                    = ((1U == (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__k))
                        ? ((4U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i))
                            ? ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i))
                                ? 0x1fU : ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i))
                                            ? 0x1fU
                                            : 0x6aU))
                            : ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i))
                                ? ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i))
                                    ? 0xcaU : 0xdU)
                                : ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i))
                                    ? 6U : 0xbaU)))
                        : ((2U == (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__k))
                            ? ((4U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i))
                                ? ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i))
                                    ? ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i))
                                        ? 0x37U : 0x30U)
                                    : ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i))
                                        ? 0x2eU : 0x35U))
                                : ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i))
                                    ? ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i))
                                        ? 0x20U : 0x76U)
                                    : ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i))
                                        ? 0x65U : 0x52U)))
                            : 0U));
            }(), (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__Vfuncout)));
    vlSelf->eq_top__DOT__a__DOT__pres_q = vlSelf->disc_present;
    vlSelf->eq_top__DOT__a__DOT__br_v = 0U;
    if (vlSelf->eq_top__DOT__a__DOT__br_go) {
        __Vdly__a_rreq = 1U;
        vlSelf->a_raddr = vlSelf->eq_top__DOT__a__DOT__br_a;
        __Vdly__eq_top__DOT__a__DOT__br_busy = 1U;
    }
    if (((IData)(vlSelf->a_rreq) & (IData)(vlSelf->m_rd_ready))) {
        __Vdly__a_rreq = 0U;
    }
    if (((IData)(vlSelf->eq_top__DOT__a__DOT__br_busy) 
         & (IData)(vlSelf->m_rd_valid))) {
        vlSelf->eq_top__DOT__a__DOT__br_q = vlSelf->m_rd_data;
        vlSelf->eq_top__DOT__a__DOT__br_v = 1U;
        __Vdly__eq_top__DOT__a__DOT__br_busy = 0U;
    }
    if (vlSelf->rst) {
        vlSelf->eq_top__DOT__a__DOT__pres_q = 0U;
        __Vdly__a_rreq = 0U;
        __Vdly__eq_top__DOT__a__DOT__br_busy = 0U;
    }
    if (vlSelf->eq_top__DOT__a__DOT__w_v) {
        if ((6U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
            if ((0x21U == (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                vlSelf->eq_top__DOT__a__DOT__feat = 
                    (0xffU & vlSelf->eq_top__DOT__a__DOT__w_data);
            }
        }
    }
    if (vlSelf->rst) {
        vlSelf->eq_top__DOT__a__DOT__feat = 0U;
    }
    if (vlSelf->eq_top__DOT__a__DOT__w_v) {
        if ((6U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
            if ((0x21U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                if ((0x22U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                    if ((0x23U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                        if ((0x24U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                            if ((0x25U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                if ((0x26U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                    if ((0x101U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                        if ((0x102U 
                                             == (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                            vlSelf->eq_top__DOT__a__DOT__dma_len 
                                                = vlSelf->eq_top__DOT__a__DOT__w_data;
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
    if (vlSelf->rst) {
        vlSelf->eq_top__DOT__a__DOT__dma_len = 0U;
    }
    if (vlSelf->eq_top__DOT__a__DOT__w_v) {
        if ((6U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
            if ((0x21U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                if ((0x22U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                    if ((0x23U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                        if ((0x24U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                            if ((0x25U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                if ((0x26U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                    if ((0x101U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                        if ((0x102U 
                                             != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                            if ((0x103U 
                                                 != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                                if (
                                                    (0x105U 
                                                     == (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                                    vlSelf->eq_top__DOT__a__DOT__dma_en 
                                                        = 
                                                        (1U 
                                                         & vlSelf->eq_top__DOT__a__DOT__w_data);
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
    }
    if (vlSelf->rst) {
        vlSelf->eq_top__DOT__a__DOT__dma_en = 0U;
    }
    vlSelf->eq_top__DOT__a__DOT__pfad = ((0xff0000U 
                                          & vlSelf->eq_top__DOT__a__DOT__pkt[0U]) 
                                         | ((0xff00U 
                                             & (vlSelf->eq_top__DOT__a__DOT__pkt[0U] 
                                                >> 0x10U)) 
                                            | (0xffU 
                                               & vlSelf->eq_top__DOT__a__DOT__pkt[1U])));
    vlSelf->eq_top__DOT__a__DOT__pcnt = ((0xff00U & 
                                          vlSelf->eq_top__DOT__a__DOT__pkt[2U]) 
                                         | (0xffU & 
                                            (vlSelf->eq_top__DOT__a__DOT__pkt[2U] 
                                             >> 0x10U)));
    vlSelf->eq_top__DOT__a__DOT__f_11a = ((0x12U == 
                                           vlSelf->eq_top__DOT__a__DOT__pb
                                           [2U]) & 
                                          (8U == vlSelf->eq_top__DOT__a__DOT__pb
                                           [4U]));
    vlSelf->eq_top__DOT__a__DOT__f_11b = ((0U == vlSelf->eq_top__DOT__a__DOT__pb
                                           [2U]) & 
                                          (0xaU == 
                                           vlSelf->eq_top__DOT__a__DOT__pb
                                           [4U]));
    vlSelf->eq_top__DOT__a__DOT__f_scd = ((0U == vlSelf->eq_top__DOT__a__DOT__pb
                                           [3U]) & 
                                          (((1U == 
                                             vlSelf->eq_top__DOT__a__DOT__pb
                                             [1U]) 
                                            & (0xeU 
                                               == vlSelf->eq_top__DOT__a__DOT__pb
                                               [4U])) 
                                           | ((0U == 
                                               vlSelf->eq_top__DOT__a__DOT__pb
                                               [1U]) 
                                              & (0x64U 
                                                 == 
                                                 vlSelf->eq_top__DOT__a__DOT__pb
                                                 [4U]))));
    vlSelf->eq_top__DOT__a__DOT__f_toc = (vlSelf->eq_top__DOT__a__DOT__pb
                                          [1U] < (IData)(vlSelf->eq_top__DOT__a__DOT__ntoc));
    vlSelf->eq_top__DOT__a__DOT__f_ses = (vlSelf->eq_top__DOT__a__DOT__pb
                                          [2U] < (IData)(vlSelf->eq_top__DOT__a__DOT__nsess));
    eq_top__DOT__a__DOT__unnamedblk1__DOT__opn = ((0xa0U 
                                                   == (IData)(vlSelf->eq_top__DOT__a__DOT__op))
                                                   ? 
                                                  vlSelf->eq_top__DOT__a__DOT__pb
                                                  [0U]
                                                   : 0xffU);
    if (vlSelf->eq_top__DOT__a__DOT__w_v) {
        if ((6U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
            if ((0x21U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                if ((0x22U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                    if ((0x23U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                        if ((0x24U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                            if ((0x25U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                if ((0x26U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                    if ((0x101U != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                        if ((0x102U 
                                             != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                            if ((0x103U 
                                                 != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                                if (
                                                    (0x105U 
                                                     != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                                    if (
                                                        (0x106U 
                                                         != (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                                        if (
                                                            (0x27U 
                                                             == (IData)(vlSelf->eq_top__DOT__a__DOT__w_a))) {
                                                            vlSelf->eq_top__DOT__b__DOT__op 
                                                                = 
                                                                (0xffU 
                                                                 & vlSelf->eq_top__DOT__a__DOT__w_data);
                                                            vlSelf->eq_top__DOT__a__DOT__op 
                                                                = 
                                                                (0xffU 
                                                                 & vlSelf->eq_top__DOT__a__DOT__w_data);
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
            }
        }
    }
    vlSelf->eq_top__DOT__a__DOT__o_fin0 = ((0U == (IData)(eq_top__DOT__a__DOT__unnamedblk1__DOT__opn)) 
                                           | (0x70U 
                                              == (IData)(eq_top__DOT__a__DOT__unnamedblk1__DOT__opn)));
    vlSelf->eq_top__DOT__a__DOT__o_71 = (0x71U == (IData)(eq_top__DOT__a__DOT__unnamedblk1__DOT__opn));
    vlSelf->eq_top__DOT__a__DOT__o_11 = (0x11U == (IData)(eq_top__DOT__a__DOT__unnamedblk1__DOT__opn));
    vlSelf->eq_top__DOT__a__DOT__o_12 = (0x12U == (IData)(eq_top__DOT__a__DOT__unnamedblk1__DOT__opn));
    vlSelf->eq_top__DOT__a__DOT__o_13 = (0x13U == (IData)(eq_top__DOT__a__DOT__unnamedblk1__DOT__opn));
    vlSelf->eq_top__DOT__a__DOT__o_14 = (0x14U == (IData)(eq_top__DOT__a__DOT__unnamedblk1__DOT__opn));
    vlSelf->eq_top__DOT__a__DOT__o_15 = (0x15U == (IData)(eq_top__DOT__a__DOT__unnamedblk1__DOT__opn));
    vlSelf->eq_top__DOT__a__DOT__o_20 = ((0x20U == (IData)(eq_top__DOT__a__DOT__unnamedblk1__DOT__opn)) 
                                         | (0x21U == (IData)(eq_top__DOT__a__DOT__unnamedblk1__DOT__opn)));
    vlSelf->eq_top__DOT__a__DOT__o_30 = (0x30U == (IData)(eq_top__DOT__a__DOT__unnamedblk1__DOT__opn));
    vlSelf->eq_top__DOT__a__DOT__o_40 = (0x40U == (IData)(eq_top__DOT__a__DOT__unnamedblk1__DOT__opn));
    vlSelf->eq_top__DOT__b__DOT__br_go = __Vdly__eq_top__DOT__b__DOT__br_go;
    vlSelf->eq_top__DOT__b__DOT__br_a = __Vdly__eq_top__DOT__b__DOT__br_a;
    vlSelf->b_rreq = __Vdly__b_rreq;
    vlSelf->eq_top__DOT__b__DOT__br_busy = __Vdly__eq_top__DOT__b__DOT__br_busy;
    vlSelf->eq_top__DOT__b__DOT__ntoc = __Vdly__eq_top__DOT__b__DOT__ntoc;
    vlSelf->eq_top__DOT__b__DOT__nsess = __Vdly__eq_top__DOT__b__DOT__nsess;
    vlSelf->eq_top__DOT__b__DOT__pb[0U] = (0xffU & 
                                           vlSelf->eq_top__DOT__b__DOT__pkt[0U]);
    vlSelf->eq_top__DOT__b__DOT__pb[1U] = (0xffU & 
                                           (vlSelf->eq_top__DOT__b__DOT__pkt[0U] 
                                            >> 8U));
    vlSelf->eq_top__DOT__b__DOT__pb[2U] = (0xffU & 
                                           (vlSelf->eq_top__DOT__b__DOT__pkt[0U] 
                                            >> 0x10U));
    vlSelf->eq_top__DOT__b__DOT__pb[3U] = (vlSelf->eq_top__DOT__b__DOT__pkt[0U] 
                                           >> 0x18U);
    vlSelf->eq_top__DOT__b__DOT__pb[4U] = (0xffU & 
                                           vlSelf->eq_top__DOT__b__DOT__pkt[1U]);
    vlSelf->eq_top__DOT__b__DOT__pb[5U] = (0xffU & 
                                           (vlSelf->eq_top__DOT__b__DOT__pkt[1U] 
                                            >> 8U));
    vlSelf->eq_top__DOT__b__DOT__pb[6U] = (0xffU & 
                                           (vlSelf->eq_top__DOT__b__DOT__pkt[1U] 
                                            >> 0x10U));
    vlSelf->eq_top__DOT__b__DOT__pb[7U] = (vlSelf->eq_top__DOT__b__DOT__pkt[1U] 
                                           >> 0x18U);
    vlSelf->eq_top__DOT__b__DOT__pb[8U] = (0xffU & 
                                           vlSelf->eq_top__DOT__b__DOT__pkt[2U]);
    vlSelf->eq_top__DOT__b__DOT__pb[9U] = (0xffU & 
                                           (vlSelf->eq_top__DOT__b__DOT__pkt[2U] 
                                            >> 8U));
    vlSelf->eq_top__DOT__b__DOT__pb[0xaU] = (0xffU 
                                             & (vlSelf->eq_top__DOT__b__DOT__pkt[2U] 
                                                >> 0x10U));
    vlSelf->eq_top__DOT__b__DOT__pb[0xbU] = (vlSelf->eq_top__DOT__b__DOT__pkt[2U] 
                                             >> 0x18U);
    vlSelf->eq_top__DOT__a__DOT__br_go = __Vdly__eq_top__DOT__a__DOT__br_go;
    vlSelf->eq_top__DOT__a__DOT__br_a = __Vdly__eq_top__DOT__a__DOT__br_a;
    vlSelf->a_rreq = __Vdly__a_rreq;
    vlSelf->eq_top__DOT__a__DOT__br_busy = __Vdly__eq_top__DOT__a__DOT__br_busy;
    vlSelf->eq_top__DOT__a__DOT__ntoc = __Vdly__eq_top__DOT__a__DOT__ntoc;
    vlSelf->eq_top__DOT__a__DOT__nsess = __Vdly__eq_top__DOT__a__DOT__nsess;
    vlSelf->eq_top__DOT__a__DOT__pb[0U] = (0xffU & 
                                           vlSelf->eq_top__DOT__a__DOT__pkt[0U]);
    vlSelf->eq_top__DOT__a__DOT__pb[1U] = (0xffU & 
                                           (vlSelf->eq_top__DOT__a__DOT__pkt[0U] 
                                            >> 8U));
    vlSelf->eq_top__DOT__a__DOT__pb[2U] = (0xffU & 
                                           (vlSelf->eq_top__DOT__a__DOT__pkt[0U] 
                                            >> 0x10U));
    vlSelf->eq_top__DOT__a__DOT__pb[3U] = (vlSelf->eq_top__DOT__a__DOT__pkt[0U] 
                                           >> 0x18U);
    vlSelf->eq_top__DOT__a__DOT__pb[4U] = (0xffU & 
                                           vlSelf->eq_top__DOT__a__DOT__pkt[1U]);
    vlSelf->eq_top__DOT__a__DOT__pb[5U] = (0xffU & 
                                           (vlSelf->eq_top__DOT__a__DOT__pkt[1U] 
                                            >> 8U));
    vlSelf->eq_top__DOT__a__DOT__pb[6U] = (0xffU & 
                                           (vlSelf->eq_top__DOT__a__DOT__pkt[1U] 
                                            >> 0x10U));
    vlSelf->eq_top__DOT__a__DOT__pb[7U] = (vlSelf->eq_top__DOT__a__DOT__pkt[1U] 
                                           >> 0x18U);
    vlSelf->eq_top__DOT__a__DOT__pb[8U] = (0xffU & 
                                           vlSelf->eq_top__DOT__a__DOT__pkt[2U]);
    vlSelf->eq_top__DOT__a__DOT__pb[9U] = (0xffU & 
                                           (vlSelf->eq_top__DOT__a__DOT__pkt[2U] 
                                            >> 8U));
    vlSelf->eq_top__DOT__a__DOT__pb[0xaU] = (0xffU 
                                             & (vlSelf->eq_top__DOT__a__DOT__pkt[2U] 
                                                >> 0x10U));
    vlSelf->eq_top__DOT__a__DOT__pb[0xbU] = (vlSelf->eq_top__DOT__a__DOT__pkt[2U] 
                                             >> 0x18U);
    vlSelf->eq_top__DOT__b__DOT__ff_wd = 0U;
    if ((3U == (IData)(vlSelf->eq_top__DOT__b__DOT__g))) {
        vlSelf->eq_top__DOT__b__DOT__ff_wd = (((IData)(eq_top__DOT__b__DOT__cb1) 
                                               << 8U) 
                                              | (IData)(eq_top__DOT__b__DOT__cb0));
    } else if ((6U == (IData)(vlSelf->eq_top__DOT__b__DOT__g))) {
        vlSelf->eq_top__DOT__b__DOT__ff_wd = (0xffffU 
                                              & ((IData)(vlSelf->eq_top__DOT__b__DOT__ses_st)
                                                  ? 
                                                 (0xfU 
                                                  & (IData)(vlSelf->eq_top__DOT__b__DOT__secnum))
                                                  : (IData)(
                                                            (vlSelf->eq_top__DOT__b__DOT__br_q 
                                                             >> 
                                                             (0x3fU 
                                                              & VL_SHIFTL_III(6,32,32, (IData)(vlSelf->eq_top__DOT__b__DOT__bw), 4U))))));
    }
    vlSelf->eq_top__DOT__a__DOT__ff_wd = 0U;
    if ((3U == (IData)(vlSelf->eq_top__DOT__a__DOT__g))) {
        vlSelf->eq_top__DOT__a__DOT__ff_wd = (((IData)(eq_top__DOT__a__DOT__cb1) 
                                               << 8U) 
                                              | (IData)(eq_top__DOT__a__DOT__cb0));
    } else if ((6U == (IData)(vlSelf->eq_top__DOT__a__DOT__g))) {
        vlSelf->eq_top__DOT__a__DOT__ff_wd = (0xffffU 
                                              & ((IData)(vlSelf->eq_top__DOT__a__DOT__ses_st)
                                                  ? 
                                                 (0xfU 
                                                  & (IData)(vlSelf->eq_top__DOT__a__DOT__secnum))
                                                  : (IData)(
                                                            (vlSelf->eq_top__DOT__a__DOT__br_q 
                                                             >> 
                                                             (0x3fU 
                                                              & VL_SHIFTL_III(6,32,32, (IData)(vlSelf->eq_top__DOT__a__DOT__bw), 4U))))));
    }
    vlSelf->eq_top__DOT__a__DOT__w_a = vlSelf->p_addr;
    vlSelf->eq_top__DOT__a__DOT__w_data = vlSelf->p_wdata;
    vlSelf->eq_top__DOT__a__DOT__w_v = (((IData)(vlSelf->p_sel) 
                                         & (IData)(vlSelf->p_we)) 
                                        & (~ (IData)(vlSelf->rst)));
}

VL_INLINE_OPT void Veq_top___024root___nba_sequent__TOP__1(Veq_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Veq_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Veq_top___024root___nba_sequent__TOP__1\n"); );
    // Body
    vlSelf->a_rdata = 0U;
    if (vlSelf->eq_top__DOT__a__DOT____VdfgExtracted_h594646f7__0) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__status;
    } else if ((0x20U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__fq;
    } else if ((0x21U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__error;
    } else if ((0x22U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__ireason;
    } else if ((0x23U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__secnum;
    } else if ((0x24U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = (0xffU & (IData)(vlSelf->eq_top__DOT__a__DOT__cyl));
    } else if ((0x25U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = (0xffU & ((IData)(vlSelf->eq_top__DOT__a__DOT__cyl) 
                                    >> 8U));
    } else if ((0x26U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__drvsel;
    } else if ((0x101U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = (vlSelf->eq_top__DOT__a__DOT__dma_a 
                           << 5U);
    } else if ((0x102U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__dma_len;
    } else if ((0x103U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__dma_dir;
    } else if ((0x105U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__dma_en;
    } else if ((0x106U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__dma_busy;
    } else if ((0x13bU == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = 3U;
    } else if ((0x13dU == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = ((vlSelf->eq_top__DOT__a__DOT__dma_a 
                            << 5U) + vlSelf->eq_top__DOT__a__DOT__gd_shown);
    } else if ((0x13eU == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__gd_shown;
    }
    vlSelf->b_rdata = (((- (IData)((IData)(vlSelf->eq_top__DOT__a__DOT____VdfgExtracted_h594646f7__0))) 
                        & (IData)(vlSelf->eq_top__DOT__b__DOT__status)) 
                       | (((- (IData)((0x20U == (IData)(vlSelf->p_raddr)))) 
                           & (IData)(vlSelf->eq_top__DOT__b__DOT__fq)) 
                          | (((- (IData)((0x21U == (IData)(vlSelf->p_raddr)))) 
                              & (IData)(vlSelf->eq_top__DOT__b__DOT__error)) 
                             | (((- (IData)((0x22U 
                                             == (IData)(vlSelf->p_raddr)))) 
                                 & (IData)(vlSelf->eq_top__DOT__b__DOT__ireason)) 
                                | (((- (IData)((0x23U 
                                                == (IData)(vlSelf->p_raddr)))) 
                                    & (IData)(vlSelf->eq_top__DOT__b__DOT__secnum)) 
                                   | ((0xffU & ((- (IData)(
                                                           (0x24U 
                                                            == (IData)(vlSelf->p_raddr)))) 
                                                & (IData)(vlSelf->eq_top__DOT__b__DOT__cyl))) 
                                      | ((0xffU & (
                                                   (- (IData)(
                                                              (0x25U 
                                                               == (IData)(vlSelf->p_raddr)))) 
                                                   & ((IData)(vlSelf->eq_top__DOT__b__DOT__cyl) 
                                                      >> 8U))) 
                                         | (((- (IData)(
                                                        (0x26U 
                                                         == (IData)(vlSelf->p_raddr)))) 
                                             & (IData)(vlSelf->eq_top__DOT__b__DOT__drvsel)) 
                                            | (((- (IData)(
                                                           (0x101U 
                                                            == (IData)(vlSelf->p_raddr)))) 
                                                & (vlSelf->eq_top__DOT__b__DOT__dma_a 
                                                   << 5U)) 
                                               | (((- (IData)(
                                                              (0x102U 
                                                               == (IData)(vlSelf->p_raddr)))) 
                                                   & vlSelf->eq_top__DOT__b__DOT__dma_len) 
                                                  | (((- (IData)(
                                                                 (0x103U 
                                                                  == (IData)(vlSelf->p_raddr)))) 
                                                      & (IData)(vlSelf->eq_top__DOT__b__DOT__dma_dir)) 
                                                     | (((- (IData)(
                                                                    (0x105U 
                                                                     == (IData)(vlSelf->p_raddr)))) 
                                                         & (IData)(vlSelf->eq_top__DOT__b__DOT__dma_en)) 
                                                        | (((- (IData)(
                                                                       (0x106U 
                                                                        == (IData)(vlSelf->p_raddr)))) 
                                                            & (IData)(vlSelf->eq_top__DOT__b__DOT__dma_busy)) 
                                                           | ((3U 
                                                               & (- (IData)(
                                                                            (0x13bU 
                                                                             == (IData)(vlSelf->p_raddr))))) 
                                                              | (((- (IData)(
                                                                             (0x13dU 
                                                                              == (IData)(vlSelf->p_raddr)))) 
                                                                  & ((vlSelf->eq_top__DOT__b__DOT__dma_a 
                                                                      << 5U) 
                                                                     + vlSelf->eq_top__DOT__b__DOT__gd_shown)) 
                                                                 | ((- (IData)(
                                                                               (0x13eU 
                                                                                == (IData)(vlSelf->p_raddr)))) 
                                                                    & vlSelf->eq_top__DOT__b__DOT__gd_shown))))))))))))))));
}

void Veq_top___024root___eval_nba(Veq_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Veq_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Veq_top___024root___eval_nba\n"); );
    // Body
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        Veq_top___024root___nba_sequent__TOP__0(vlSelf);
        Veq_top___024root___nba_sequent__TOP__1(vlSelf);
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
    if (VL_UNLIKELY((vlSelf->p_rdone & 0xfeU))) {
        Verilated::overWidthError("p_rdone");}
    if (VL_UNLIKELY((vlSelf->p_addr & 0xfc00U))) {
        Verilated::overWidthError("p_addr");}
    if (VL_UNLIKELY((vlSelf->p_raddr & 0xfc00U))) {
        Verilated::overWidthError("p_raddr");}
    if (VL_UNLIKELY((vlSelf->p_be & 0xf0U))) {
        Verilated::overWidthError("p_be");}
    if (VL_UNLIKELY((vlSelf->m_rd_ready & 0xfeU))) {
        Verilated::overWidthError("m_rd_ready");}
    if (VL_UNLIKELY((vlSelf->m_rd_valid & 0xfeU))) {
        Verilated::overWidthError("m_rd_valid");}
    if (VL_UNLIKELY((vlSelf->m_wr_ready & 0xfeU))) {
        Verilated::overWidthError("m_wr_ready");}
    if (VL_UNLIKELY((vlSelf->disc_present & 0xfeU))) {
        Verilated::overWidthError("disc_present");}
    if (VL_UNLIKELY((vlSelf->disc_done & 0xfeU))) {
        Verilated::overWidthError("disc_done");}
}
#endif  // VL_DEBUG
