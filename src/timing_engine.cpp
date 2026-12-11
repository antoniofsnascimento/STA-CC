#include "stacc/timing_engine.h"
#include <algorithm>

std::optional<TimingResult> analyse_timing(const Circuit& circuit)
{
    const uint32_t num_nodes = static_cast<uint32_t>(circuit.names.size());

    std::vector<float> arrival_times (num_nodes, 0.0f);
    std::vector<uint32_t> in_degree (num_nodes, 0);
    std::vector<uint32_t> topological_order;
    topological_order.reserve(num_nodes);
    float max_time = 0.0f;

    for (const auto u : circuit.fanout_targets){
        in_degree[u]++;
    }

    for (uint32_t i = 0; i < num_nodes; ++i){
        if (in_degree[i] == 0){
            topological_order.push_back(i);
        }
    }

    uint32_t head = 0;
    while (head < topological_order.size())
    {
        const uint32_t u = topological_order[head++];

        for (uint32_t edge = circuit.fanout_offsets[u]; edge < circuit.fanout_offsets[u+1]; edge++)
        {
            const uint32_t v = circuit.fanout_targets[edge];
            in_degree[v]--;
            if (in_degree[v] == 0){
                topological_order.push_back(v);
            }
        }

    }

    if (topological_order.size() < num_nodes){
        return std::nullopt;
    }

    for (const uint32_t u : topological_order){
        arrival_times[u] += circuit.delays[u];

        max_time = std::max(max_time, arrival_times[u]);

        for (uint32_t edge = circuit.fanout_offsets[u]; edge < circuit.fanout_offsets[u+1]; edge++)
        {
            const uint32_t v = circuit.fanout_targets[edge];
            arrival_times[v] = std::max(arrival_times[v], arrival_times[u]);
        }
    }

    return TimingResult {
        max_time,
        std::move(arrival_times),
        std::move(topological_order)
    };
}
