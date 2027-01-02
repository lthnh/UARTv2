// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_baud_rate_gen.h for the primary calling header

#include "Vtb_baud_rate_gen__pch.h"

void Vtb_baud_rate_gen___024root___ctor_var_reset(Vtb_baud_rate_gen___024root* vlSelf);

void Vtb_baud_rate_gen___024root__ctor(Vtb_baud_rate_gen___024root* vlSelf, Vtb_baud_rate_gen__Syms* symsp, const char* namep) {
    vlSelf->vlSymsp = symsp;
    vlSelf->vlNamep = strdup(namep);
    // Construct members
    VL_INPLACE_CONSTRUCT(vlSelf->__Vnontrivs.__VdlySched, *vlSelf->vlSymsp->_vm_contextp__);
    VL_INPLACE_CONSTRUCT(vlSelf->__Vnontrivs.__VtrigSched_h28af70b9__0);
    VL_INPLACE_CONSTRUCT(vlSelf->__Vnontrivs.__VtrigSched_h28af7180__0);
    // Reset structure values
    Vtb_baud_rate_gen___024root___ctor_var_reset(vlSelf);
}

Vtb_baud_rate_gen___024root::Vtb_baud_rate_gen___024root(Vtb_baud_rate_gen__Syms* symsp, const char* namep) {
    Vtb_baud_rate_gen___024root__ctor(this, symsp, namep);
}

void Vtb_baud_rate_gen___024root__dtor(Vtb_baud_rate_gen___024root* vlSelf) {
    // Destroy members
    VL_INPLACE_DESTRUCT(vlSelf->__Vnontrivs.__VtrigSched_h28af7180__0);
    VL_INPLACE_DESTRUCT(vlSelf->__Vnontrivs.__VtrigSched_h28af70b9__0);
    VL_INPLACE_DESTRUCT(vlSelf->__Vnontrivs.__VdlySched);
    VL_DO_DANGLING(std::free(const_cast<char*>(vlSelf->vlNamep)), vlSelf->vlNamep);
}

Vtb_baud_rate_gen___024root::~Vtb_baud_rate_gen___024root() {
    Vtb_baud_rate_gen___024root__dtor(this);
}
