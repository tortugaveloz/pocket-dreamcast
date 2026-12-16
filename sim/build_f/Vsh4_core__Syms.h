// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table internal header
//
// Internal details; most calling programs do not need this header,
// unless using verilator public meta comments.

#ifndef VERILATED_VSH4_CORE__SYMS_H_
#define VERILATED_VSH4_CORE__SYMS_H_  // guard

#include "verilated.h"

// INCLUDE MODEL CLASS

#include "Vsh4_core.h"

// INCLUDE MODULE CLASSES
#include "Vsh4_core___024root.h"
#include "Vsh4_core_sh4_pkg.h"
#include "Vsh4_core_sh4_fp_pkg.h"

// DPI TYPES for DPI Export callbacks (Internal use)

// SYMS CLASS (contains all model state)
class alignas(VL_CACHE_LINE_BYTES)Vsh4_core__Syms final : public VerilatedSyms {
  public:
    // INTERNAL STATE
    Vsh4_core* const __Vm_modelp;
    VlDeleter __Vm_deleter;
    bool __Vm_didInit = false;

    // MODULE INSTANCE STATE
    Vsh4_core___024root            TOP;
    Vsh4_core_sh4_fp_pkg           TOP__sh4_fp_pkg;
    Vsh4_core_sh4_pkg              TOP__sh4_pkg;

    // SCOPE NAMES
    VerilatedScope __Vscope_TOP;
    VerilatedScope __Vscope_sh4_core;
    VerilatedScope __Vscope_sh4_core__alu;
    VerilatedScope __Vscope_sh4_core__byp_a;
    VerilatedScope __Vscope_sh4_core__byp_b;
    VerilatedScope __Vscope_sh4_core__dec;
    VerilatedScope __Vscope_sh4_core__dec__unnamedblk1;
    VerilatedScope __Vscope_sh4_core__g_fpu__fpu;
    VerilatedScope __Vscope_sh4_core__g_fpu__fpu__cmpu;
    VerilatedScope __Vscope_sh4_core__g_fpu__fpu__cmpu32;
    VerilatedScope __Vscope_sh4_core__g_fpu__fpu__dsq;
    VerilatedScope __Vscope_sh4_core__g_fpu__fpu__fma;
    VerilatedScope __Vscope_sh4_core__g_fpu__fpu__fma__unnamedblk1;
    VerilatedScope __Vscope_sh4_core__g_fpu__fpu__g_rd__BRA__0__KET____p;
    VerilatedScope __Vscope_sh4_core__g_fpu__fpu__g_rd__BRA__1__KET____p;
    VerilatedScope __Vscope_sh4_core__g_fpu__fpu__g_rd__BRA__2__KET____p;
    VerilatedScope __Vscope_sh4_core__g_fpu__fpu__g_rd__BRA__3__KET____p;
    VerilatedScope __Vscope_sh4_core__g_fpu__fpu__trg;
    VerilatedScope __Vscope_sh4_core__g_fpu__fpu__trg__rom;
    VerilatedScope __Vscope_sh4_core__g_fpu__fpu__unnamedblk1;
    VerilatedScope __Vscope_sh4_core__g_fpu__fpu__unnamedblk2;
    VerilatedScope __Vscope_sh4_core__g_fpu__fpu__unnamedblk5;
    VerilatedScope __Vscope_sh4_core__g_fpu__fpu__unnamedblk6;
    VerilatedScope __Vscope_sh4_core__g_fpu__fpu__unnamedblk7;
    VerilatedScope __Vscope_sh4_core__g_fpu__fpu__unnamedblk8;
    VerilatedScope __Vscope_sh4_core__mt;
    VerilatedScope __Vscope_sh4_core__mulu;
    VerilatedScope __Vscope_sh4_core__rf;
    VerilatedScope __Vscope_sh4_core__rf__g_rd__BRA__0__KET____p;
    VerilatedScope __Vscope_sh4_core__rf__g_rd__BRA__1__KET____p;
    VerilatedScope __Vscope_sh4_core__rf__g_rd__BRA__2__KET____p;
    VerilatedScope __Vscope_sh4_core__unnamedblk1;
    VerilatedScope __Vscope_sh4_core__unnamedblk10;
    VerilatedScope __Vscope_sh4_core__unnamedblk2;
    VerilatedScope __Vscope_sh4_core__unnamedblk3;
    VerilatedScope __Vscope_sh4_core__unnamedblk4;
    VerilatedScope __Vscope_sh4_core__unnamedblk5;
    VerilatedScope __Vscope_sh4_core__unnamedblk6;
    VerilatedScope __Vscope_sh4_core__unnamedblk9;
    VerilatedScope __Vscope_sh4_fp_pkg;
    VerilatedScope __Vscope_sh4_pkg;

    // CONSTRUCTORS
    Vsh4_core__Syms(VerilatedContext* contextp, const char* namep, Vsh4_core* modelp);
    ~Vsh4_core__Syms();

    // METHODS
    const char* name() { return TOP.name(); }
};

#endif  // guard
