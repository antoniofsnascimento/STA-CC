#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdint>


// DOD / SoA
enum class GateType : uint8_t{
    Input,
    Output,
    And,
    Not,
    Or
};

struct Circuit{
    std::vector<std::string> names;
    std::vector<float> delays;
    std::vector<GateType> gate_types;
};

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

    const std::vector<std::vector<uint32_t>> adj = {
        {}, {0}, {4}, {0}, {1, 3}, {4}, {3}
    };

    const uint32_t num_nodes = static_cast<uint32_t>(circuit.names.size());

    std::vector<float> arrival_times (num_nodes, 0.0f);
    std::vector<uint32_t> in_degree (num_nodes, 0);
    std::vector<uint32_t> topological_order;
    topological_order.reserve(num_nodes);
    float max_time = 0.0f;

    // Kahn O(V+E)
    for (const auto& u : adj){
        for (const uint32_t v : u){
            in_degree[v]++;
        }
    }

    // Kahn O(V)
    for (uint32_t i = 0; i < num_nodes; ++i){
        if (in_degree[i] == 0){
            topological_order.push_back(i);
        }
    }

    // Kahn BFS O(V+E)
    uint32_t head = 0;
    while (head < topological_order.size())
    {
        const uint32_t u = topological_order[head++];

        for (const uint32_t v : adj[u])
        {
            in_degree[v]--;
            if (in_degree[v] == 0){
                topological_order.push_back(v);
            }
        }

    }

    if (topological_order.size() < num_nodes){
        std::cerr << "DAG Error";
        return 1;
    }

    for (const uint32_t u : topological_order){
        arrival_times[u] += circuit.delays[u];

        max_time = std::max(max_time, arrival_times[u]);

        for (const uint32_t v: adj[u]){
            arrival_times[v] = std::max(arrival_times[v], arrival_times[u]);
        }
    }

    std::cout << "Max Time: " << max_time << std::endl;
}