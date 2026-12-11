#include "stacc/circuit.h"
#include "stacc/timing_engine.h"

#include <iostream>

int main()
{
    Circuit circuit;
    circuit.names = {"Z", "G2", "A", "G3", "G1", "B", "C"};
    circuit.delays = {10.0f, 5.0f, 0.0f, 15.0f, 10.0f, 0.0f, 0.0f};
    circuit.gate_types = {
        GateType::Output,
        GateType::Not,
        GateType::Input,
        GateType::Or,
        GateType::And,
        GateType::Input,
        GateType::Input
    };

    circuit.fanout_targets = {0, 4, 0, 1, 3, 4, 3};
    circuit.fanout_offsets = {0, 0, 1, 2, 3, 5, 6, 7};

    const auto result = analyse_timing((circuit));

    if (!result){
        std::cerr << "DAG Error" << std::endl;
        return 1;
    }

    std::cout << "Max Time: " << result->max_time << std::endl;

    return 0;
}