/*
    This test is to test the IPCore module.
*/

#include "IPCore.h"
#include <random>
#include "DataStructs.h"

SC_MODULE(IPCoreTest) {

    sc_in_clk clk;
    sc_out<bool> reset;
    sc_out<bool> pipe_in_vld;
    sc_in<bool> pipe_in_rdy;
    sc_out<PipePacket> pipe_in_data;

    sc_in<bool> pipe_out_vld;
    sc_out<bool> pipe_out_rdy;
    sc_in<PipePacket> pipe_out_data;

    sc_out<bool> dma_rd_req_vld;
    sc_in<bool> dma_rd_req_rdy;
    sc_out<DmaPacket> dma_rd_req_data;

    sc_in<bool> dma_rd_data_vld;
    sc_out<bool> dma_rd_data_rdy;
    sc_in<DmaPacket> dma_rd_data;


    int dma_req_cnt;

    void dmaReqProcess();
    void dmaDataProcess();
    void pipeProcess();

    
    IPCoreTest(sc_module_name name, int dma_req_num);
    SC_HAS_PROCESS(IPCoreTest);

    
}


IPCoreTest::IPCoreTest(sc_module_name name, int dma_req_num) : sc_module(name) {
    this->dma_req_cnt = 0;

    SC_METHOD(dmaReqProcess);
    sensitive << clk.pos();
    sensitive << reset;

    SC_METHOD(dmaDataProcess);
    sensitive << clk.pos();
    sensitive << reset;

    SC_METHOD(pipeProcess);
    sensitive << clk.pos();
    sensitive << reset;
}

void IPCoreTest::dmaReqProcess() {

    if(reset.read()) {
        dma_req_cnt = 0;
        dma_rd_req_rdy.write(false);
    }else {
        if(dma_req_cnt < dma_req_num) {
            if(dma_rd_req_vld.read() && dma_rd_req_rdy.read()) {
                dma_req_cnt++;
            }
            dma_rd_req_rdy.write(true);
        }else {
            dma_rd_req_rdy.write(false);
        }
    }
}

void IPCoreTest::dmaDataProcess() {

    if(reset.read()) {
        dma_rd_data_rdy.write(false);
    }else {
        if(dma_rd_data_vld.read() && dma_rd_data_rdy.read()) {
            dma_rd_data_rdy.write(true);
        }
    }
}


int main(int argc, char *argv[]) {
    
    sc_clock clk("clk", 10, SC_NS);
    sc_signal<bool> reset;
    sc_signal<bool> pipe_in_vld;
    sc_signal<bool> pipe_in_rdy;
    sc_signal<PipePacket> pipe_in_data;
    sc_signal<bool> pipe_out_vld;
    sc_signal<bool> pipe_out_rdy;
    sc_signal<PipePacket> pipe_out_data;
    sc_signal<bool> dma_rd_req_vld;
    sc_signal<bool> dma_rd_req_rdy;
    sc_signal<DmaPacket> dma_rd_req_data;
    sc_signal<bool> dma_rd_data_vld;
    sc_signal<bool> dma_rd_data_rdy;
    sc_signal<DmaPacket> dma_rd_data;


    IPCore ipcore("ipcore", 10, 10, 10, true);
    ipcore.clk(clk);
    ipcore.reset(reset);
    ipcore.pipe_in_vld(pipe_in_vld);
    ipcore.pipe_in_rdy(pipe_in_rdy);
    ipcore.pipe_in_data(pipe_in_data);
    ipcore.pipe_out_vld(pipe_out_vld);
    ipcore.pipe_out_rdy(pipe_out_rdy);
    ipcore.pipe_out_data(pipe_out_data);
    ipcore.dma_rd_req_vld(dma_rd_req_vld);
    ipcore.dma_rd_req_rdy(dma_rd_req_rdy);
    ipcore.dma_rd_req_data(dma_rd_req_data);
    ipcore.dma_rd_data_vld(dma_rd_data_vld);
    ipcore.dma_rd_data_rdy(dma_rd_data_rdy);
    ipcore.dma_rd_data(dma_rd_data);

    sc_start();
    

}