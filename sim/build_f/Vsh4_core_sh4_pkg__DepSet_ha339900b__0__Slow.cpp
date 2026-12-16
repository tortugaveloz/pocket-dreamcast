// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vsh4_core.h for the primary calling header

#include "Vsh4_core__pch.h"
#include "Vsh4_core_sh4_pkg.h"

VL_ATTR_COLD void Vsh4_core_sh4_pkg___ctor_var_reset(Vsh4_core_sh4_pkg* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+          Vsh4_core_sh4_pkg___ctor_var_reset\n"); );
    // Body
    vlSelf->__Vlvbound_hce7a2151__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vlvbound_hcc9f8cc0__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vlvbound_hcc9f8cc0__1 = VL_RAND_RESET_I(1);
    vlSelf->__Vlvbound_hce7a2151__1 = VL_RAND_RESET_I(1);
}
