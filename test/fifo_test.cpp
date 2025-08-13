/*
    PipeSim - A Pipeline simulator for ISP & NPU
*/

#include <systemc.h>
#include "Fifo.h"
#include <random>

SC_MODULE(FifoTest) {
    sc_in_clk clk;
    sc_in<bool> reset;

    sc_out<bool> in_vld;
    sc_in<bool> in_rdy;
    sc_out<int> in_data;

    sc_in<bool> out_vld;
    sc_out<bool> out_rdy;
    sc_in<int> out_data;

    sc_port<sc_fifo_in_if<int>> fifo_data_in;
    sc_port<sc_fifo_in_if<int>> fifo_data_out;

    SC_CTOR(FifoTest) {
        SC_THREAD(process);
        sensitive << clk.pos();
    }

    void testRandom();

    void process();
};

void FifoTest::process() {

    wait(20, SC_NS); // Wait for reset to be applied
    testRandom();
    sc_stop();
}

void FifoTest::testRandom() {
    std::mt19937 rng(420);
    for(int i = 0; i < 200; i++) {
        in_vld.write(rng() % 2);
        out_rdy.write(rng() % 2); // Should be 0 or 1
        int tmp_data = rng() % 100;

        in_data.write(tmp_data);

        wait(10, SC_NS);
    }

    in_vld.write(false);
    out_rdy.write(true);

    for(int i = 0; i < 10; i++) {
        wait(10, SC_NS);
    }

    while(fifo_data_in->num_available() > 0 || fifo_data_out->num_available() > 0) {
        
        std::cout << "fifo_data_in->num_available() = " << fifo_data_in->num_available() << std::endl;
        std::cout << "fifo_data_out->num_available() = " << fifo_data_out->num_available() << std::endl;
        
        if (fifo_data_in->num_available() > 0 && fifo_data_out->num_available() > 0) {
            int in_data = fifo_data_in->read();
            int out_data = fifo_data_out->read();
            std::cout << sc_time_stamp() << " [FIFO TEST] in_data = " << in_data << " out_data = " << out_data << std::endl;
            sc_assert(in_data == out_data);
        } 


        wait(10, SC_NS);
    }

    std::cout << sc_time_stamp() << " [FIFO TEST] Test Random Passed" << std::endl;
}




SC_MODULE(Monitor) {
    sc_in_clk clk;
    sc_in<bool> reset;

    sc_in<bool> in_vld;
    sc_in<bool> in_rdy;
    sc_in<int> in_data;

    sc_in<bool> out_vld;
    sc_in<bool> out_rdy;
    sc_in<int> out_data;

    sc_port<sc_fifo_out_if<int>> fifo_data_in;
    sc_port<sc_fifo_out_if<int>> fifo_data_out;

    SC_CTOR(Monitor) {
        SC_THREAD(monitor);
        sensitive << clk.pos();
        sensitive << reset;
    }

    void monitor();

};


void Monitor::monitor() {
    while(true) {
        if(reset.read()) {
            wait();
            continue;
        }

        if(in_vld.read() && in_rdy.read()) {
            fifo_data_in->write(in_data.read());
        }

        if(out_vld.read() && out_rdy.read()) {
            fifo_data_out->write(out_data.read());
        }
        wait();
    }

}



int main(int argc, char *argv[]) {
    sc_clock clk("clk", 10, SC_NS);
    sc_signal<bool> reset;

    sc_signal<bool> in_vld;
    sc_signal<bool> in_rdy;
    sc_signal<int> in_data;

    sc_signal<bool> out_vld;
    sc_signal<bool> out_rdy;
    sc_signal<int> out_data;

    sc_fifo<int> fifo_in("fifo_in", 100);
    sc_fifo<int> fifo_out("fifo_out", 100);

    Fifo<int> fifo("fifo", 10);
    fifo.clk(clk);
    fifo.reset(reset);
    fifo.in_vld(in_vld);
    fifo.in_rdy(in_rdy);
    fifo.in_data(in_data);
    fifo.out_vld(out_vld);
    fifo.out_rdy(out_rdy);
    fifo.out_data(out_data);


    FifoTest fifoTest("fifoTest");
    fifoTest.clk(clk);
    fifoTest.reset(reset);
    fifoTest.in_vld(in_vld);
    fifoTest.in_rdy(in_rdy);
    fifoTest.in_data(in_data);
    fifoTest.out_vld(out_vld);  
    fifoTest.out_rdy(out_rdy);
    fifoTest.out_data(out_data);    
    fifoTest.fifo_data_in(fifo_in);
    fifoTest.fifo_data_out(fifo_out);

    Monitor monitor("monitor");
    monitor.clk(clk);
    monitor.reset(reset);
    monitor.in_vld(in_vld);
    monitor.in_rdy(in_rdy);
    monitor.in_data(in_data);
    monitor.out_vld(out_vld);
    monitor.out_rdy(out_rdy);
    monitor.out_data(out_data);
    monitor.fifo_data_in(fifo_in);
    monitor.fifo_data_out(fifo_out);

    
    sc_start(1, SC_NS);
    reset.write(true);
    sc_start(10, SC_NS);
    reset.write(false);

    sc_start();
    return 0;
}
