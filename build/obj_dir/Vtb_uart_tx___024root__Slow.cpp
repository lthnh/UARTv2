// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_uart_tx.h for the primary calling header

#include "Vtb_uart_tx__pch.h"

void Vtb_uart_tx___024root___ctor_var_reset(Vtb_uart_tx___024root* vlSelf);

void Vtb_uart_tx___024root__ctor(Vtb_uart_tx___024root* vlSelf, Vtb_uart_tx__Syms* symsp, const char* namep) {
    vlSelf->vlSymsp = symsp;
    vlSelf->vlNamep = strdup(namep);
    // Construct members
    VL_INPLACE_CONSTRUCT(vlSelf->__Vnontrivs.__VtrigSched_ha5f3047a__0);
    VL_INPLACE_CONSTRUCT(vlSelf->__Vnontrivs.__VtrigSched_h89380570__0);
    VL_INPLACE_CONSTRUCT(vlSelf->__Vnontrivs.__VdlySched, *vlSelf->vlSymsp->_vm_contextp__);
    VL_INPLACE_CONSTRUCT(vlSelf->__Vnontrivs.__VtrigSched_hdba341f3__0);
    VL_INPLACE_CONSTRUCT(vlSelf->__Vnontrivs.__VtrigSched_h657aa9dc__0);
    // Reset structure values
    Vtb_uart_tx___024root___ctor_var_reset(vlSelf);
}

Vtb_uart_tx___024root::Vtb_uart_tx___024root(Vtb_uart_tx__Syms* symsp, const char* namep) {
    Vtb_uart_tx___024root__ctor(this, symsp, namep);
}

void Vtb_uart_tx___024root__dtor(Vtb_uart_tx___024root* vlSelf) {
    // Destroy members
    VL_INPLACE_DESTRUCT(vlSelf->__Vnontrivs.__VtrigSched_h657aa9dc__0);
    VL_INPLACE_DESTRUCT(vlSelf->__Vnontrivs.__VtrigSched_hdba341f3__0);
    VL_INPLACE_DESTRUCT(vlSelf->__Vnontrivs.__VdlySched);
    VL_INPLACE_DESTRUCT(vlSelf->__Vnontrivs.__VtrigSched_h89380570__0);
    VL_INPLACE_DESTRUCT(vlSelf->__Vnontrivs.__VtrigSched_ha5f3047a__0);
    VL_DO_DANGLING(std::free(const_cast<char*>(vlSelf->vlNamep)), vlSelf->vlNamep);
}

Vtb_uart_tx___024root::~Vtb_uart_tx___024root() {
    Vtb_uart_tx___024root__dtor(this);
}
