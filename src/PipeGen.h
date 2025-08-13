/*
   PipeSim - A Pipeline simulator for ISP & NPU
*/

#ifndef __PIPEGEN_H__
#define __PIPEGEN_H__

#include "DataStructs.h"


SC_MODULE(PipeGen) {
    sc_in_clk clk;
    sc_in<bool> reset;

    sc_in<bool> gen_en;

    sc_out<bool> pipe_out_vld;
    sc_in<bool> pipe_out_rdy;
    sc_out<PipePacket> pipe_out_data;

    void pipe_gen();
    void cnt_incr();


    PipeGen(sc_module_name name, int packet_len);
    SC_HAS_PROCESS(PipeGen);


private:
    int packet_len;
    int packet_cnt;


};


PipeGen::PipeGen(sc_module_name name, int packet_len) : sc_module(name), packet_len(packet_len) {
    SC_METHOD(pipe_gen);
    sensitive << clk.pos();
    sensitive << reset;

    SC_METHOD(cnt_incr);
    sensitive << clk.pos();
    sensitive << reset;

    packet_cnt = 0;
}


void PipeGen::pipe_gen() {
    if (reset.read()) {
        pipe_out_vld.write(0);
        pipe_out_data.write(PipePacket());
    } else if(gen_en.read()) {
        PipePacket packet;
        packet.data = packet_cnt;
        packet.sequence_num = packet_cnt;
        packet.timestamp = sc_time_stamp();
        
        if(packet_cnt < packet_len) {
            pipe_out_vld.write(1);
            pipe_out_data.write(packet);
        } else {
            pipe_out_vld.write(0);
            pipe_out_data.write(PipePacket());
        }
    }

}


void PipeGen::cnt_incr() {
    if (reset.read()) {
        packet_cnt = 0;
    } else if(gen_en.read() && pipe_out_vld.read() && pipe_out_rdy.read()) {
        packet_cnt++;
        std::cout << "packet_cnt = "  << packet_cnt << std::endl;
    }
}











#endif