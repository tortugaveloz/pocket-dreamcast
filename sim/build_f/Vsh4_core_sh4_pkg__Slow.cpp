// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vsh4_core.h for the primary calling header

#include "Vsh4_core__pch.h"
#include "Vsh4_core__Syms.h"
#include "Vsh4_core_sh4_pkg.h"

// Parameter definitions for Vsh4_core_sh4_pkg
constexpr CData/*2:0*/ Vsh4_core_sh4_pkg::G_MT;
constexpr CData/*2:0*/ Vsh4_core_sh4_pkg::G_EX;
constexpr CData/*2:0*/ Vsh4_core_sh4_pkg::G_BR;
constexpr CData/*2:0*/ Vsh4_core_sh4_pkg::G_LS;
constexpr CData/*2:0*/ Vsh4_core_sh4_pkg::G_FE;
constexpr CData/*2:0*/ Vsh4_core_sh4_pkg::G_CO;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_NOP;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_ADD;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_ADDC;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_ADDV;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_SUB;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_SUBC;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_SUBV;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_NEG;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_NEGC;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_AND;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_OR;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_XOR;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_NOT;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_MOV;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_EXTSB;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_EXTSW;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_EXTUB;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_EXTUW;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_SWAPB;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_SWAPW;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_XTRCT;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_DIV0S;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_DIV0U;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_DIV1;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_DT;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_MOVT;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_SHLL;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_SHLR;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_SHAR;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_ROTL;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_ROTR;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_ROTCL;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_ROTCR;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_SHLL2;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_SHLR2;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_SHLL8;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_SHLR8;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_SHLL16;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_SHLR16;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_SHAD;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_SHLD;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::A_SHPRE;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::M_NOP;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::M_MOV;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::M_EQ;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::M_HS;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::M_GE;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::M_HI;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::M_GT;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::M_PZ;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::M_PL;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::M_STR;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::M_TST;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::M_SETT;
constexpr CData/*5:0*/ Vsh4_core_sh4_pkg::M_CLRT;
constexpr CData/*2:0*/ Vsh4_core_sh4_pkg::AM_REG;
constexpr CData/*2:0*/ Vsh4_core_sh4_pkg::AM_POST;
constexpr CData/*2:0*/ Vsh4_core_sh4_pkg::AM_PRE;
constexpr CData/*2:0*/ Vsh4_core_sh4_pkg::AM_DISP;
constexpr CData/*2:0*/ Vsh4_core_sh4_pkg::AM_R0;
constexpr CData/*2:0*/ Vsh4_core_sh4_pkg::AM_GBRD;
constexpr CData/*2:0*/ Vsh4_core_sh4_pkg::AM_GBR0;
constexpr CData/*2:0*/ Vsh4_core_sh4_pkg::AM_ABS;
constexpr CData/*2:0*/ Vsh4_core_sh4_pkg::MO_NONE;
constexpr CData/*2:0*/ Vsh4_core_sh4_pkg::MO_OCBI;
constexpr CData/*2:0*/ Vsh4_core_sh4_pkg::MO_PREF;
constexpr CData/*2:0*/ Vsh4_core_sh4_pkg::MO_OCBP;
constexpr CData/*2:0*/ Vsh4_core_sh4_pkg::MO_OCBWB;
constexpr CData/*2:0*/ Vsh4_core_sh4_pkg::MO_MOVCA;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::B_NONE;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::B_BRA;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::B_BSR;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::B_BT;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::B_BF;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::B_JMP;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::B_JSR;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::B_RTS;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::B_BRAF;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::B_BSRF;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::B_RTE;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::B_TRAPA;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::CR_SR;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::CR_GBR;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::CR_VBR;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::CR_SSR;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::CR_SPC;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::CR_SGR;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::CR_DBR;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::CR_MACH;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::CR_MACL;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::CR_PR;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::CR_FPUL;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::CR_FPSCR;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::MU_NONE;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::MU_MULL;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::MU_MULSW;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::MU_MULUW;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::MU_DMULS;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::MU_DMULU;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::MU_MACW;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::MU_MACL;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::MU_CLR;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::SQ_NONE;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::SQ_MACW;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::SQ_MACL;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::SQ_TAS;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::SQ_TSTB;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::SQ_ANDB;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::SQ_ORB;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::SQ_XORB;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::SQ_LDCL;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::SQ_STCL;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::SQ_LDCB;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::SQ_STCB;
constexpr CData/*4:0*/ Vsh4_core_sh4_pkg::F_NONE;
constexpr CData/*4:0*/ Vsh4_core_sh4_pkg::F_ADD;
constexpr CData/*4:0*/ Vsh4_core_sh4_pkg::F_SUB;
constexpr CData/*4:0*/ Vsh4_core_sh4_pkg::F_MUL;
constexpr CData/*4:0*/ Vsh4_core_sh4_pkg::F_DIV;
constexpr CData/*4:0*/ Vsh4_core_sh4_pkg::F_CMPEQ;
constexpr CData/*4:0*/ Vsh4_core_sh4_pkg::F_CMPGT;
constexpr CData/*4:0*/ Vsh4_core_sh4_pkg::F_FLOAT;
constexpr CData/*4:0*/ Vsh4_core_sh4_pkg::F_FTRC;
constexpr CData/*4:0*/ Vsh4_core_sh4_pkg::F_SQRT;
constexpr CData/*4:0*/ Vsh4_core_sh4_pkg::F_MAC;
constexpr CData/*4:0*/ Vsh4_core_sh4_pkg::F_IPR;
constexpr CData/*4:0*/ Vsh4_core_sh4_pkg::F_TRV;
constexpr CData/*4:0*/ Vsh4_core_sh4_pkg::F_NEG;
constexpr CData/*4:0*/ Vsh4_core_sh4_pkg::F_ABS;
constexpr CData/*4:0*/ Vsh4_core_sh4_pkg::F_LDI0;
constexpr CData/*4:0*/ Vsh4_core_sh4_pkg::F_LDI1;
constexpr CData/*4:0*/ Vsh4_core_sh4_pkg::F_MOV;
constexpr CData/*4:0*/ Vsh4_core_sh4_pkg::F_LDS;
constexpr CData/*4:0*/ Vsh4_core_sh4_pkg::F_STS;
constexpr CData/*4:0*/ Vsh4_core_sh4_pkg::F_CNVSD;
constexpr CData/*4:0*/ Vsh4_core_sh4_pkg::F_CNVDS;
constexpr CData/*4:0*/ Vsh4_core_sh4_pkg::F_RCHG;
constexpr CData/*4:0*/ Vsh4_core_sh4_pkg::F_SCHG;
constexpr CData/*4:0*/ Vsh4_core_sh4_pkg::F_LD;
constexpr CData/*4:0*/ Vsh4_core_sh4_pkg::F_ST;
constexpr CData/*4:0*/ Vsh4_core_sh4_pkg::F_SRRA;
constexpr CData/*4:0*/ Vsh4_core_sh4_pkg::F_SCA;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::SQ_SHD;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::SQ_FMOVLD;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::SQ_FMOVST;
constexpr CData/*3:0*/ Vsh4_core_sh4_pkg::SQ_FMOVRR;
constexpr SData/*11:0*/ Vsh4_core_sh4_pkg::EX_POWERON;
constexpr SData/*11:0*/ Vsh4_core_sh4_pkg::EX_MANUAL;
constexpr SData/*11:0*/ Vsh4_core_sh4_pkg::EX_ADERR_R;
constexpr SData/*11:0*/ Vsh4_core_sh4_pkg::EX_ADERR_W;
constexpr SData/*11:0*/ Vsh4_core_sh4_pkg::EX_TLBM_R;
constexpr SData/*11:0*/ Vsh4_core_sh4_pkg::EX_TLBM_W;
constexpr SData/*11:0*/ Vsh4_core_sh4_pkg::EX_TLBP_R;
constexpr SData/*11:0*/ Vsh4_core_sh4_pkg::EX_TLBP_W;
constexpr SData/*11:0*/ Vsh4_core_sh4_pkg::EX_IPW;
constexpr SData/*11:0*/ Vsh4_core_sh4_pkg::EX_ILLEGAL;
constexpr SData/*11:0*/ Vsh4_core_sh4_pkg::EX_SLOTILL;
constexpr SData/*11:0*/ Vsh4_core_sh4_pkg::EX_FPUDIS;
constexpr SData/*11:0*/ Vsh4_core_sh4_pkg::EX_SLOTFPU;
constexpr SData/*11:0*/ Vsh4_core_sh4_pkg::EX_TRAPA;
constexpr SData/*11:0*/ Vsh4_core_sh4_pkg::EX_FPU;
constexpr SData/*11:0*/ Vsh4_core_sh4_pkg::EX_MULTIHIT;
constexpr SData/*11:0*/ Vsh4_core_sh4_pkg::EX_NMI;


void Vsh4_core_sh4_pkg___ctor_var_reset(Vsh4_core_sh4_pkg* vlSelf);

Vsh4_core_sh4_pkg::Vsh4_core_sh4_pkg(Vsh4_core__Syms* symsp, const char* v__name)
    : VerilatedModule{v__name}
    , vlSymsp{symsp}
 {
    // Reset structure values
    Vsh4_core_sh4_pkg___ctor_var_reset(this);
}

void Vsh4_core_sh4_pkg::__Vconfigure(bool first) {
    if (false && first) {}  // Prevent unused
}

Vsh4_core_sh4_pkg::~Vsh4_core_sh4_pkg() {
}
