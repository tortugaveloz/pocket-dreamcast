// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vsh4_core.h for the primary calling header

#ifndef VERILATED_VSH4_CORE_SH4_PKG_H_
#define VERILATED_VSH4_CORE_SH4_PKG_H_  // guard

#include "verilated.h"


class Vsh4_core__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vsh4_core_sh4_pkg final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    CData/*0:0*/ __Vlvbound_hce7a2151__0;
    CData/*0:0*/ __Vlvbound_hcc9f8cc0__0;
    CData/*0:0*/ __Vlvbound_hcc9f8cc0__1;
    CData/*0:0*/ __Vlvbound_hce7a2151__1;

    // INTERNAL VARIABLES
    Vsh4_core__Syms* const vlSymsp;

    // PARAMETERS
    static constexpr CData/*2:0*/ G_MT = 0U;
    static constexpr CData/*2:0*/ G_EX = 1U;
    static constexpr CData/*2:0*/ G_BR = 2U;
    static constexpr CData/*2:0*/ G_LS = 3U;
    static constexpr CData/*2:0*/ G_FE = 4U;
    static constexpr CData/*2:0*/ G_CO = 5U;
    static constexpr CData/*5:0*/ A_NOP = 0U;
    static constexpr CData/*5:0*/ A_ADD = 1U;
    static constexpr CData/*5:0*/ A_ADDC = 2U;
    static constexpr CData/*5:0*/ A_ADDV = 3U;
    static constexpr CData/*5:0*/ A_SUB = 4U;
    static constexpr CData/*5:0*/ A_SUBC = 5U;
    static constexpr CData/*5:0*/ A_SUBV = 6U;
    static constexpr CData/*5:0*/ A_NEG = 7U;
    static constexpr CData/*5:0*/ A_NEGC = 8U;
    static constexpr CData/*5:0*/ A_AND = 9U;
    static constexpr CData/*5:0*/ A_OR = 0x0aU;
    static constexpr CData/*5:0*/ A_XOR = 0x0bU;
    static constexpr CData/*5:0*/ A_NOT = 0x0cU;
    static constexpr CData/*5:0*/ A_MOV = 0x0dU;
    static constexpr CData/*5:0*/ A_EXTSB = 0x0eU;
    static constexpr CData/*5:0*/ A_EXTSW = 0x0fU;
    static constexpr CData/*5:0*/ A_EXTUB = 0x10U;
    static constexpr CData/*5:0*/ A_EXTUW = 0x11U;
    static constexpr CData/*5:0*/ A_SWAPB = 0x12U;
    static constexpr CData/*5:0*/ A_SWAPW = 0x13U;
    static constexpr CData/*5:0*/ A_XTRCT = 0x14U;
    static constexpr CData/*5:0*/ A_DIV0S = 0x15U;
    static constexpr CData/*5:0*/ A_DIV0U = 0x16U;
    static constexpr CData/*5:0*/ A_DIV1 = 0x17U;
    static constexpr CData/*5:0*/ A_DT = 0x18U;
    static constexpr CData/*5:0*/ A_MOVT = 0x19U;
    static constexpr CData/*5:0*/ A_SHLL = 0x1aU;
    static constexpr CData/*5:0*/ A_SHLR = 0x1bU;
    static constexpr CData/*5:0*/ A_SHAR = 0x1cU;
    static constexpr CData/*5:0*/ A_ROTL = 0x1dU;
    static constexpr CData/*5:0*/ A_ROTR = 0x1eU;
    static constexpr CData/*5:0*/ A_ROTCL = 0x1fU;
    static constexpr CData/*5:0*/ A_ROTCR = 0x20U;
    static constexpr CData/*5:0*/ A_SHLL2 = 0x21U;
    static constexpr CData/*5:0*/ A_SHLR2 = 0x22U;
    static constexpr CData/*5:0*/ A_SHLL8 = 0x23U;
    static constexpr CData/*5:0*/ A_SHLR8 = 0x24U;
    static constexpr CData/*5:0*/ A_SHLL16 = 0x25U;
    static constexpr CData/*5:0*/ A_SHLR16 = 0x26U;
    static constexpr CData/*5:0*/ A_SHAD = 0x27U;
    static constexpr CData/*5:0*/ A_SHLD = 0x28U;
    static constexpr CData/*5:0*/ A_SHPRE = 0x29U;
    static constexpr CData/*5:0*/ M_NOP = 0U;
    static constexpr CData/*5:0*/ M_MOV = 1U;
    static constexpr CData/*5:0*/ M_EQ = 2U;
    static constexpr CData/*5:0*/ M_HS = 3U;
    static constexpr CData/*5:0*/ M_GE = 4U;
    static constexpr CData/*5:0*/ M_HI = 5U;
    static constexpr CData/*5:0*/ M_GT = 6U;
    static constexpr CData/*5:0*/ M_PZ = 7U;
    static constexpr CData/*5:0*/ M_PL = 8U;
    static constexpr CData/*5:0*/ M_STR = 9U;
    static constexpr CData/*5:0*/ M_TST = 0x0aU;
    static constexpr CData/*5:0*/ M_SETT = 0x0bU;
    static constexpr CData/*5:0*/ M_CLRT = 0x0cU;
    static constexpr CData/*2:0*/ AM_REG = 0U;
    static constexpr CData/*2:0*/ AM_POST = 1U;
    static constexpr CData/*2:0*/ AM_PRE = 2U;
    static constexpr CData/*2:0*/ AM_DISP = 3U;
    static constexpr CData/*2:0*/ AM_R0 = 4U;
    static constexpr CData/*2:0*/ AM_GBRD = 5U;
    static constexpr CData/*2:0*/ AM_GBR0 = 6U;
    static constexpr CData/*2:0*/ AM_ABS = 7U;
    static constexpr CData/*2:0*/ MO_NONE = 0U;
    static constexpr CData/*2:0*/ MO_OCBI = 1U;
    static constexpr CData/*2:0*/ MO_PREF = 2U;
    static constexpr CData/*2:0*/ MO_OCBP = 3U;
    static constexpr CData/*2:0*/ MO_OCBWB = 4U;
    static constexpr CData/*2:0*/ MO_MOVCA = 5U;
    static constexpr CData/*3:0*/ B_NONE = 0U;
    static constexpr CData/*3:0*/ B_BRA = 1U;
    static constexpr CData/*3:0*/ B_BSR = 2U;
    static constexpr CData/*3:0*/ B_BT = 3U;
    static constexpr CData/*3:0*/ B_BF = 4U;
    static constexpr CData/*3:0*/ B_JMP = 5U;
    static constexpr CData/*3:0*/ B_JSR = 6U;
    static constexpr CData/*3:0*/ B_RTS = 7U;
    static constexpr CData/*3:0*/ B_BRAF = 8U;
    static constexpr CData/*3:0*/ B_BSRF = 9U;
    static constexpr CData/*3:0*/ B_RTE = 0x0aU;
    static constexpr CData/*3:0*/ B_TRAPA = 0x0bU;
    static constexpr CData/*3:0*/ CR_SR = 0U;
    static constexpr CData/*3:0*/ CR_GBR = 1U;
    static constexpr CData/*3:0*/ CR_VBR = 2U;
    static constexpr CData/*3:0*/ CR_SSR = 3U;
    static constexpr CData/*3:0*/ CR_SPC = 4U;
    static constexpr CData/*3:0*/ CR_SGR = 5U;
    static constexpr CData/*3:0*/ CR_DBR = 6U;
    static constexpr CData/*3:0*/ CR_MACH = 7U;
    static constexpr CData/*3:0*/ CR_MACL = 8U;
    static constexpr CData/*3:0*/ CR_PR = 9U;
    static constexpr CData/*3:0*/ CR_FPUL = 0x0aU;
    static constexpr CData/*3:0*/ CR_FPSCR = 0x0bU;
    static constexpr CData/*3:0*/ MU_NONE = 0U;
    static constexpr CData/*3:0*/ MU_MULL = 1U;
    static constexpr CData/*3:0*/ MU_MULSW = 2U;
    static constexpr CData/*3:0*/ MU_MULUW = 3U;
    static constexpr CData/*3:0*/ MU_DMULS = 4U;
    static constexpr CData/*3:0*/ MU_DMULU = 5U;
    static constexpr CData/*3:0*/ MU_MACW = 6U;
    static constexpr CData/*3:0*/ MU_MACL = 7U;
    static constexpr CData/*3:0*/ MU_CLR = 8U;
    static constexpr CData/*3:0*/ SQ_NONE = 0U;
    static constexpr CData/*3:0*/ SQ_MACW = 1U;
    static constexpr CData/*3:0*/ SQ_MACL = 2U;
    static constexpr CData/*3:0*/ SQ_TAS = 3U;
    static constexpr CData/*3:0*/ SQ_TSTB = 4U;
    static constexpr CData/*3:0*/ SQ_ANDB = 5U;
    static constexpr CData/*3:0*/ SQ_ORB = 6U;
    static constexpr CData/*3:0*/ SQ_XORB = 7U;
    static constexpr CData/*3:0*/ SQ_LDCL = 8U;
    static constexpr CData/*3:0*/ SQ_STCL = 9U;
    static constexpr CData/*3:0*/ SQ_LDCB = 0x0aU;
    static constexpr CData/*3:0*/ SQ_STCB = 0x0bU;
    static constexpr CData/*4:0*/ F_NONE = 0U;
    static constexpr CData/*4:0*/ F_ADD = 1U;
    static constexpr CData/*4:0*/ F_SUB = 2U;
    static constexpr CData/*4:0*/ F_MUL = 3U;
    static constexpr CData/*4:0*/ F_DIV = 4U;
    static constexpr CData/*4:0*/ F_CMPEQ = 5U;
    static constexpr CData/*4:0*/ F_CMPGT = 6U;
    static constexpr CData/*4:0*/ F_FLOAT = 7U;
    static constexpr CData/*4:0*/ F_FTRC = 8U;
    static constexpr CData/*4:0*/ F_SQRT = 9U;
    static constexpr CData/*4:0*/ F_MAC = 0x0aU;
    static constexpr CData/*4:0*/ F_IPR = 0x0bU;
    static constexpr CData/*4:0*/ F_TRV = 0x0cU;
    static constexpr CData/*4:0*/ F_NEG = 0x0dU;
    static constexpr CData/*4:0*/ F_ABS = 0x0eU;
    static constexpr CData/*4:0*/ F_LDI0 = 0x0fU;
    static constexpr CData/*4:0*/ F_LDI1 = 0x10U;
    static constexpr CData/*4:0*/ F_MOV = 0x11U;
    static constexpr CData/*4:0*/ F_LDS = 0x12U;
    static constexpr CData/*4:0*/ F_STS = 0x13U;
    static constexpr CData/*4:0*/ F_CNVSD = 0x14U;
    static constexpr CData/*4:0*/ F_CNVDS = 0x15U;
    static constexpr CData/*4:0*/ F_RCHG = 0x16U;
    static constexpr CData/*4:0*/ F_SCHG = 0x17U;
    static constexpr CData/*4:0*/ F_LD = 0x18U;
    static constexpr CData/*4:0*/ F_ST = 0x19U;
    static constexpr CData/*4:0*/ F_SRRA = 0x1aU;
    static constexpr CData/*4:0*/ F_SCA = 0x1bU;
    static constexpr CData/*3:0*/ SQ_SHD = 0x0fU;
    static constexpr CData/*3:0*/ SQ_FMOVLD = 0x0cU;
    static constexpr CData/*3:0*/ SQ_FMOVST = 0x0dU;
    static constexpr CData/*3:0*/ SQ_FMOVRR = 0x0eU;
    static constexpr SData/*11:0*/ EX_POWERON = 0U;
    static constexpr SData/*11:0*/ EX_MANUAL = 0x0020U;
    static constexpr SData/*11:0*/ EX_ADERR_R = 0x00e0U;
    static constexpr SData/*11:0*/ EX_ADERR_W = 0x0100U;
    static constexpr SData/*11:0*/ EX_TLBM_R = 0x0040U;
    static constexpr SData/*11:0*/ EX_TLBM_W = 0x0060U;
    static constexpr SData/*11:0*/ EX_TLBP_R = 0x00a0U;
    static constexpr SData/*11:0*/ EX_TLBP_W = 0x00c0U;
    static constexpr SData/*11:0*/ EX_IPW = 0x0080U;
    static constexpr SData/*11:0*/ EX_ILLEGAL = 0x0180U;
    static constexpr SData/*11:0*/ EX_SLOTILL = 0x01a0U;
    static constexpr SData/*11:0*/ EX_FPUDIS = 0x0800U;
    static constexpr SData/*11:0*/ EX_SLOTFPU = 0x0820U;
    static constexpr SData/*11:0*/ EX_TRAPA = 0x0160U;
    static constexpr SData/*11:0*/ EX_FPU = 0x0120U;
    static constexpr SData/*11:0*/ EX_MULTIHIT = 0x0140U;
    static constexpr SData/*11:0*/ EX_NMI = 0x01c0U;

    // CONSTRUCTORS
    Vsh4_core_sh4_pkg(Vsh4_core__Syms* symsp, const char* v__name);
    ~Vsh4_core_sh4_pkg();
    VL_UNCOPYABLE(Vsh4_core_sh4_pkg);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
