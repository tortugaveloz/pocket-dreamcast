// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table internal header
//
// Internal details; most calling programs do not need this header,
// unless using verilator public meta comments.

#ifndef VERILATED_VSH4_TOP__SYMS_H_
#define VERILATED_VSH4_TOP__SYMS_H_  // guard

#include "verilated.h"

// INCLUDE MODEL CLASS

#include "Vsh4_top.h"

// INCLUDE MODULE CLASSES
#include "Vsh4_top___024root.h"
#include "Vsh4_top_sh4_decode.h"

// SYMS CLASS (contains all model state)
class alignas(VL_CACHE_LINE_BYTES)Vsh4_top__Syms final : public VerilatedSyms {
  public:
    // INTERNAL STATE
    Vsh4_top* const __Vm_modelp;
    VlDeleter __Vm_deleter;
    bool __Vm_didInit = false;

    // MODULE INSTANCE STATE
    Vsh4_top___024root             TOP;
    Vsh4_top_sh4_decode            TOP__sh4_top__DOT__core__DOT__dec;
    Vsh4_top_sh4_decode            TOP__sh4_top__DOT__core__DOT__decs;
    Vsh4_top_sh4_decode            TOP__sh4_top__DOT__core__DOT__decs2;

    // CONSTRUCTORS
    Vsh4_top__Syms(VerilatedContext* contextp, const char* namep, Vsh4_top* modelp);
    ~Vsh4_top__Syms();

    // METHODS
    const char* name() { return TOP.name(); }
};

#endif  // guard
