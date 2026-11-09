// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vsh4_top.h for the primary calling header

#include "Vsh4_top__pch.h"
#include "Vsh4_top__Syms.h"
#include "Vsh4_top___024root.h"

#ifdef VL_DEBUG
VL_ATTR_COLD void Vsh4_top___024root___dump_triggers__stl(Vsh4_top___024root* vlSelf);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vsh4_top___024root___eval_triggers__stl(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___eval_triggers__stl\n"); );
    // Body
    vlSelf->__VstlTriggered.set(0U, (IData)(vlSelf->__VstlFirstIteration));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vsh4_top___024root___dump_triggers__stl(vlSelf);
    }
#endif
}

VL_ATTR_COLD void Vsh4_top___024root___stl_sequent__TOP__0(Vsh4_top___024root* vlSelf);
void Vsh4_top_sh4_decode___nba_sequent__TOP__sh4_top__DOT__core__DOT__dec__0(Vsh4_top_sh4_decode* vlSelf);
void Vsh4_top_sh4_decode___nba_sequent__TOP__sh4_top__DOT__core__DOT__decs__0(Vsh4_top_sh4_decode* vlSelf);
void Vsh4_top_sh4_decode___nba_sequent__TOP__sh4_top__DOT__core__DOT__decs2__0(Vsh4_top_sh4_decode* vlSelf);
void Vsh4_top___024root___nba_sequent__TOP__2(Vsh4_top___024root* vlSelf);

VL_ATTR_COLD void Vsh4_top___024root___eval_stl(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___eval_stl\n"); );
    // Body
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vsh4_top___024root___stl_sequent__TOP__0(vlSelf);
        Vsh4_top_sh4_decode___nba_sequent__TOP__sh4_top__DOT__core__DOT__dec__0((&vlSymsp->TOP__sh4_top__DOT__core__DOT__dec));
        Vsh4_top_sh4_decode___nba_sequent__TOP__sh4_top__DOT__core__DOT__decs__0((&vlSymsp->TOP__sh4_top__DOT__core__DOT__decs));
        Vsh4_top_sh4_decode___nba_sequent__TOP__sh4_top__DOT__core__DOT__decs2__0((&vlSymsp->TOP__sh4_top__DOT__core__DOT__decs2));
        Vsh4_top___024root___nba_sequent__TOP__2(vlSelf);
    }
}
