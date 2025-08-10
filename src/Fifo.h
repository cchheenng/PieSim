/*
    PipeSim - A Pipeline simulator for ISP & NPU
*/

#ifndef FIFO_H
#define FIFO_H

#include <systemc.h>


template <typename T>
SC_MODULE(Fifo) {
    sc_in_clk clk;
    sc_in<bool> reset;

    sc_in<bool> in_vld;
    sc_out<bool> in_rdy;
    sc_in<T> in_data;

    sc_out<bool> out_vld;
    sc_in<bool> out_rdy;
    sc_out<T> out_data;

    sc_fifo<T> fifo;

    int depth;

    Fifo(sc_module_name name, int depth);

    SC_HAS_PROCESS(Fifo);


    void process();

};

template <typename T>
Fifo<T>::Fifo(sc_module_name name, int depth) : sc_module(name), fifo(depth), depth(depth) {
    SC_THREAD(process);
    sensitive << clk.pos();
    sensitive << reset;
}

template <typename T>
void Fifo<T>::process() {
    T current_output;
    bool output_valid = false;

    while(true) {
        if(reset.read()) {
            out_vld.write(false);
            in_rdy.write(true);
            out_data.write(T());
            output_valid = false;
            while(fifo.num_available() > 0) {
                fifo.read();
            }
            wait();
            continue;
        }

        if (out_rdy.read() && output_valid) {
            output_valid = false;
        }

        if (in_vld.read() && in_rdy.read()) {
            fifo.write(in_data.read());
        }

        if (!output_valid && fifo.num_available() > 0) {
            current_output = fifo.read();
            output_valid = true;
        }

        out_data.write(current_output);
        out_vld.write(output_valid);
        in_rdy.write(fifo.num_free() > 0);
        
        wait();
    }
}


#endif // FIFO_H