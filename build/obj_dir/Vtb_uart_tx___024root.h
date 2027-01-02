// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_uart_tx.h for the primary calling header

#ifndef VERILATED_VTB_UART_TX___024ROOT_H_
#define VERILATED_VTB_UART_TX___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_uart_tx__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_uart_tx___024root final {
  public:

    // TRIVIALLY CONSTRUCTIBLE STATE
    // Anonymous structures to workaround compiler member-count bugs
    struct {
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg11__DOT__fail;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg11__DOT__tx_clk;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg11__DOT__rst_n;
        ::CData/*7:0*/ tb_uart_tx__DOT__cfg11__DOT__tx_data;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg11__DOT__tx_valid;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s2;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s4;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s6;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s8;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s10;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s12;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s14;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s16;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s18;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg11__DOT___Vpast_1_1;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_ready;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx;
        ::CData/*7:0*/ tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_reg;
        ::CData/*2:0*/ tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_cnt;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg10__DOT__fail;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg10__DOT__tx_clk;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg10__DOT__rst_n;
        ::CData/*7:0*/ tb_uart_tx__DOT__cfg10__DOT__tx_data;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg10__DOT__tx_valid;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s2;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s4;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s6;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s8;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s10;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s12;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s14;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s16;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s18;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg10__DOT___Vpast_1_1;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_ready;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx;
        ::CData/*7:0*/ tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_reg;
        ::CData/*2:0*/ tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_cnt;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg00__DOT__fail;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg00__DOT__tx_clk;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg00__DOT__rst_n;
        ::CData/*7:0*/ tb_uart_tx__DOT__cfg00__DOT__tx_data;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg00__DOT__tx_valid;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s2;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s4;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s6;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s8;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s10;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s12;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s14;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s16;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s18;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg00__DOT___Vpast_1_1;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_ready;
        ::CData/*0:0*/ tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx;
        ::CData/*7:0*/ tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_reg;
        ::CData/*2:0*/ tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_cnt;
        ::CData/*0:0*/ __Vsampled_tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_0;
        ::CData/*7:0*/ __Vsampled_tb_uart_tx__DOT__cfg11__DOT__tx_data_1;
        ::CData/*0:0*/ __Vsampled_tb_uart_tx__DOT__cfg11__DOT__tx_valid_2;
        ::CData/*0:0*/ __Vsampled_tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_3;
        ::CData/*7:0*/ __Vsampled_tb_uart_tx__DOT__cfg10__DOT__tx_data_4;
        ::CData/*0:0*/ __Vsampled_tb_uart_tx__DOT__cfg10__DOT__tx_valid_5;
        ::CData/*0:0*/ __Vsampled_tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_6;
    };
    struct {
        ::CData/*7:0*/ __Vsampled_tb_uart_tx__DOT__cfg00__DOT__tx_data_7;
        ::CData/*0:0*/ __Vsampled_tb_uart_tx__DOT__cfg00__DOT__tx_valid_8;
        ::CData/*0:0*/ __Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg11__DOT__rst_n__0;
        ::CData/*0:0*/ __Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg11__DOT__tx_clk__0;
        ::CData/*0:0*/ __Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg10__DOT__rst_n__0;
        ::CData/*0:0*/ __Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg10__DOT__tx_clk__0;
        ::CData/*0:0*/ __Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg00__DOT__rst_n__0;
        ::CData/*0:0*/ __Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg00__DOT__tx_clk__0;
        ::CData/*0:0*/ __Vtrigprevexpr_he2efe451__1;
        ::IData/*31:0*/ tb_uart_tx__DOT__cfg11__DOT__tx_testcnt;
        ::IData/*31:0*/ tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__kill;
        ::IData/*31:0*/ tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state;
        ::IData/*31:0*/ tb_uart_tx__DOT__cfg10__DOT__tx_testcnt;
        ::IData/*31:0*/ tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__kill;
        ::IData/*31:0*/ tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state;
        ::IData/*31:0*/ tb_uart_tx__DOT__cfg00__DOT__tx_testcnt;
        ::IData/*31:0*/ tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__kill;
        ::IData/*31:0*/ tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state;
        ::IData/*31:0*/ __Vi;
        ::VlUnpacked<::CData/*7:0*/, 256> tb_uart_tx__DOT__cfg11__DOT__tx_testvec;
        ::VlUnpacked<::CData/*7:0*/, 256> tb_uart_tx__DOT__cfg10__DOT__tx_testvec;
        ::VlUnpacked<::CData/*7:0*/, 256> tb_uart_tx__DOT__cfg00__DOT__tx_testvec;
        ::VlUnpacked<::QData/*63:0*/, 1> __VstlTriggered;
        ::VlUnpacked<::QData/*63:0*/, 1> __VicoTriggered;
        ::VlUnpacked<::QData/*63:0*/, 1> __VactTriggered;
        ::VlUnpacked<::QData/*63:0*/, 1> __VactTriggeredAcc;
        ::VlUnpacked<::QData/*63:0*/, 1> __VnbaTriggered;
        ::VlUnpacked<::CData/*0:0*/, 4> __VtraceActivity;
    };

    // NOT TRIVIALLY CONSTRUCTIBLE STATE
    union {
        struct {
            ::VlTriggerScheduler __VtrigSched_ha5f3047a__0;
            ::VlTriggerScheduler __VtrigSched_h89380570__0;
            ::VlDelayScheduler __VdlySched;
            ::VlTriggerScheduler __VtrigSched_hdba341f3__0;
            ::VlTriggerScheduler __VtrigSched_h657aa9dc__0;
        } __Vnontrivs;
    };

    // INTERNAL VARIABLES
    Vtb_uart_tx__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vtb_uart_tx___024root(Vtb_uart_tx__Syms* symsp, const char* namep);
    ~Vtb_uart_tx___024root();
    VL_UNCOPYABLE(Vtb_uart_tx___024root);
    VL_UNMOVABLE(Vtb_uart_tx___024root);

    // INTERNAL METHODS
};


#endif  // guard
