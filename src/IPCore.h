/*
    PipeSim - A Pipeline simulator for ISP & NPU
*/

#ifndef IPCORE_H
#define IPCORE_H

#include <systemc.h>
#include "DataStructs.h"
#include "Stage.h"
#include "Fifo.h"


SC_MODULE(IPCore) {
    sc_in_clk clk;
    sc_in<bool> reset;

    sc_in<bool> pipe_in_vld;
    sc_out<bool> pipe_in_rdy;
    sc_in<PipePacket> pipe_in_data;

    sc_out<bool> pipe_out_vld;
    sc_in<bool> pipe_out_rdy;
    sc_out<PipePacket> pipe_out_data;

    sc_out<bool>  dma_rd_req_vld;
    sc_in<bool>   dma_rd_req_rdy;

    sc_in<bool>   dma_rd_data_vld;
    sc_out<bool>  dma_rd_data_rdy;
    sc_in<DmaPacket> dma_rd_data;

    Stage<PipePacket> pipe_stage;
    Fifo<DmaPacket> dma_fifo;

    sc_signal<bool> pipe_stage_in_vld;
    sc_signal<bool> pipe_stage_in_rdy;
    sc_signal<PipePacket> pipe_stage_in_data;
    sc_signal<bool> pipe_stage_out_vld;
    sc_signal<bool> pipe_stage_out_rdy;
    sc_signal<PipePacket> pipe_stage_out_data;

    sc_signal<bool> dma_fifo_in_vld;
    sc_signal<bool> dma_fifo_in_rdy;
    sc_signal<bool> dma_fifo_out_vld;
    sc_signal<bool> dma_fifo_out_rdy;
    sc_signal<DmaPacket> dma_fifo_in_data;
    sc_signal<DmaPacket> dma_fifo_out_data;

    void rxProcess();
    void dmaReqProcess();

    void rxDataAck();


    IPCore(sc_module_name name, int pipe_stage_num, int dma_req_len, int dma_fifo_depth, int dma_rd_en);
    SC_HAS_PROCESS(IPCore);


    int dma_req_len;
    int dma_req_cnt;
    bool dma_rd_en;



};
















#endif // IPCORE_H
