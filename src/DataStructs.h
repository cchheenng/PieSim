/*
    PipeSim - A Pipeline simulator for ISP & NPU
*/

#ifndef DATASTRUCTS_H
#define DATASTRUCTS_H


#include <systemc.h>
#include <iostream>


struct PipePacket {
    int data;
    int sequence_num;
    sc_time timestamp;

    PipePacket() : data(0), sequence_num(0), timestamp(sc_time(0, SC_NS)) {}
    inline bool operator ==(const PipePacket & pp) const {
        return (data == pp.data && sequence_num == pp.sequence_num && timestamp == pp.timestamp);
    }
};

// Add stream output operator for PipePacket
inline std::ostream& operator<<(std::ostream& os, const PipePacket& packet) {
    os << "PipePacket{data=" << packet.data 
       << ", seq=" << packet.sequence_num 
       << ", time=" << packet.timestamp << "}";
    return os;
}

// Add sc_trace support for PipePacket
inline void sc_trace(sc_trace_file* tf, const PipePacket& packet, const std::string& name) {
    sc_trace(tf, packet.data, name + ".data");
    sc_trace(tf, packet.sequence_num, name + ".seq");
    // Convert sc_time to double for tracing (time in nanoseconds)
    double time_ns = packet.timestamp.value() / 1000.0; // Convert to nanoseconds
    sc_trace(tf, time_ns, name + ".time_ns");
}


struct DmaPacket {
    int data;
    int sequence_num;
    sc_time timestamp;

    DmaPacket() : data(0), sequence_num(0), timestamp(sc_time(0, SC_NS)) {}
    inline bool operator ==(const DmaPacket & dp) const {
        return (data == dp.data && sequence_num == dp.sequence_num && timestamp == dp.timestamp);
    }
};

// Add stream output operator for DmaPacket
inline std::ostream& operator<<(std::ostream& os, const DmaPacket& packet) {
    os << "DmaPacket{data=" << packet.data 
       << ", seq=" << packet.sequence_num 
       << ", time=" << packet.timestamp << "}";
    return os;
}

// Add sc_trace support for DmaPacket
inline void sc_trace(sc_trace_file* tf, const DmaPacket& packet, const std::string& name) {
    sc_trace(tf, packet.data, name + ".data");
    sc_trace(tf, packet.sequence_num, name + ".seq");
    // Convert sc_time to double for tracing (time in nanoseconds)
    double time_ns = packet.timestamp.value() / 1000.0; // Convert to nanoseconds
    sc_trace(tf, time_ns, name + ".time_ns");
}




#endif // DATASTRUCTS_H




#endif // DATASTRUCTS_H