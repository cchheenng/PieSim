/*
    PipeSim - A Pipeline simulator for ISP & NPU
*/

#ifndef IPCORE_H
#define IPCORE_H

#include <systemc.h>
#include "DataStructs.h"


SC_MODULE(IPCore) {
    sc_in_clk clk;
    sc_in<bool> reset;

    sc_in<bool> pipe_in_vld;
    sc_in<bool> pipe_in_rdy;
    sc_in<PipePacket> pipe_in_data;

    sc_out<bool> pipe_out_vld;
    sc_out<bool> pipe_out_rdy;
    sc_out<PipePacket> pipe_out_data;

    sc_out<bool>  dma_rd_req_vld;
    sc_in<bool>   dma_rd_req_rdy;

    sc_in<bool>   dma_rd_data_vld;
    sc_out<bool>  dma_rd_data_rdy;
    sc_in<DmaPacket> dma_rd_data;

    Stage<PipePacket> pipe_stage;


    IPCore(sc_module_name name);
    SC_HAS_PROCESS(IPCore);

};

template <typename T>
IPCore<T>::IPCore(sc_module_name name) : sc_module(name), pipe_stage("pipe_stage") {



}







#endif // IPCORE_H
