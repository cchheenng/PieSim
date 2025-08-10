/*
    PipeSim - A Pipeline simulator for ISP & NPU
*/

#ifndef DATASTRUCTS_H
#define DATASTRUCTS_H


#include <systemc.h>


struct PipePacket {
    int data;
    int sequence_num;
    double timestamp;
};


struct DmaPacket {
    int data;
    int sequence_num;
    double timestamp;
};





#endif // DATASTRUCTS_H