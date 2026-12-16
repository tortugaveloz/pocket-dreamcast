// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vsh4_core.h for the primary calling header

#ifndef VERILATED_VSH4_CORE_SH4_FP_PKG_H_
#define VERILATED_VSH4_CORE_SH4_FP_PKG_H_  // guard

#include "verilated.h"


class Vsh4_core__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vsh4_core_sh4_fp_pkg final : public VerilatedModule {
  public:

    // INTERNAL VARIABLES
    Vsh4_core__Syms* const vlSymsp;

    // PARAMETERS
    static constexpr CData/*7:0*/ INFO_NONE = 1U;
    static constexpr IData/*31:0*/ QNAN = 0x7fbfffffU;
    static constexpr IData/*31:0*/ FE = 5U;
    static constexpr IData/*31:0*/ FV = 4U;
    static constexpr IData/*31:0*/ FZ = 3U;
    static constexpr IData/*31:0*/ FO = 2U;
    static constexpr IData/*31:0*/ FU = 1U;
    static constexpr IData/*31:0*/ FI = 0U;

    // CONSTRUCTORS
    Vsh4_core_sh4_fp_pkg(Vsh4_core__Syms* symsp, const char* v__name);
    ~Vsh4_core_sh4_fp_pkg();
    VL_UNCOPYABLE(Vsh4_core_sh4_fp_pkg);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
