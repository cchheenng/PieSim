/*
    PipeSim - A Pipeline simulator for ISP & NPU
*/

#include "IPCore.h"

using namespace std;

IPCore::IPCore(sc_module_name name, int pipe_stage_num, int dma_req_len, int dma_fifo_depth, int dma_rd_en) : 
    sc_module(name), 
    pipe_stage("pipe_stage", pipe_stage_num), 
    dma_req_len(dma_req_len),
    dma_fifo("dma_fifo", dma_fifo_depth),
    dma_rd_en(dma_rd_en)
{
    dma_fifo.clk(clk);
    dma_fifo.reset(reset);
    dma_fifo.in_rdy(dma_rd_data_rdy);
    dma_fifo.in_data(dma_rd_data);
    dma_fifo.in_vld(dma_rd_data_vld);
    dma_fifo.out_rdy(dma_fifo_out_rdy);
    dma_fifo.out_data(dma_fifo_out_data);
    dma_fifo.out_vld(dma_fifo_out_vld);
  

    pipe_stage.clk(clk);
    pipe_stage.reset(reset);
    pipe_stage.in_rdy(pipe_stage_in_rdy);
    pipe_stage.in_vld(pipe_stage_in_vld);
    pipe_stage.in_data(pipe_stage_in_data);


    pipe_stage.out_rdy(pipe_out_rdy);
    pipe_stage.out_data(pipe_out_data);
    pipe_stage.out_vld(pipe_out_vld);


    dma_req_cnt = 0;


    SC_METHOD(rxProcess);
    sensitive << clk.pos();
    sensitive << reset;

    SC_METHOD(dmaReqProcess);
    sensitive << clk.pos();
    sensitive << reset;


    SC_METHOD(rxDataAck);
    sensitive << pipe_stage.in_rdy;
    sensitive << pipe_in_vld;
    sensitive << dma_fifo.out_vld;
    sensitive << reset;


};


void IPCore::dmaReqProcess() {

    if(reset.read()) {
        dma_rd_req_vld.write(false);
        dma_req_cnt = 0;
    } else {
        if(dma_rd_req_vld.read() && dma_rd_req_rdy.read()) {
            dma_req_cnt++;
        }

        if(dma_rd_en && dma_req_cnt < dma_req_len) {
            dma_rd_req_vld.write(true);
        }else {
            dma_rd_req_vld.write(false);
        }
    }

}



void IPCore::rxProcess() {
    if(reset.read()) {
        pipe_stage_in_vld.write(false);
    }else {
        if(pipe_in_vld.read() && pipe_in_rdy.read() && dma_fifo_out_vld.read() && dma_fifo_out_rdy.read()) {
            pipe_stage_in_vld.write(true);

            PipePacket data;
            data.data = dma_fifo_out_data.read().data;
            data.sequence_num = dma_fifo_out_data.read().sequence_num;
            data.timestamp = dma_fifo_out_data.read().timestamp;

            pipe_stage_in_data.write(data);
            cout << sc_time_stamp() << " :  pipe data : " << pipe_in_data.read() << endl;
            cout << sc_time_stamp() << " :  dma data : " << dma_fifo_out_data.read() << endl;
        }else {
            pipe_stage_in_vld.write(false);
        }
    }


}

void IPCore::rxDataAck() {
    if(reset.read()) {
        pipe_in_rdy.write(true);
        dma_fifo_out_rdy.write(false);
    }else {
        pipe_in_rdy.write(pipe_stage_in_rdy.read() && dma_fifo_out_vld.read());
        dma_fifo_out_rdy.write(pipe_stage_in_rdy.read() && pipe_in_vld.read());
    }
}





