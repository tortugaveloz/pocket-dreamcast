// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vsh4_core.h for the primary calling header

#include "Vsh4_core__pch.h"
#include "Vsh4_core__Syms.h"
#include "Vsh4_core___024root.h"

#ifdef VL_DEBUG
VL_ATTR_COLD void Vsh4_core___024root___dump_triggers__stl(Vsh4_core___024root* vlSelf);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vsh4_core___024root___eval_triggers__stl(Vsh4_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_core___024root___eval_triggers__stl\n"); );
    // Body
    vlSelf->__VstlTriggered.set(0U, (IData)(vlSelf->__VstlFirstIteration));
    vlSelf->__VstlTriggered.set(1U, ((IData)(vlSelf->sh4_core__DOT__jp_iss) 
                                     != (IData)(vlSelf->__Vtrigprevexpr___TOP__sh4_core__DOT__jp_iss__0)));
    vlSelf->__Vtrigprevexpr___TOP__sh4_core__DOT__jp_iss__0 
        = vlSelf->sh4_core__DOT__jp_iss;
    if (VL_UNLIKELY((1U & (~ (IData)(vlSelf->__VstlDidInit))))) {
        vlSelf->__VstlDidInit = 1U;
        vlSelf->__VstlTriggered.set(1U, 1U);
    }
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vsh4_core___024root___dump_triggers__stl(vlSelf);
    }
#endif
}
