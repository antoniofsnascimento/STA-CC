#include <queue>
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

int main()
{
    // DOD / SoA
    const std::vector<std::string> names  = {"Z", "G2", "A", "G3", "G1", "B", "C"};
    const std::vector<float> delays = {10.0f, 5.0f, 0.0f, 15.0f, 10.0f, 0.0f, 0.0f};

    const std::vector<std::vector<int>> adj = {
        {}, {0}, {4}, {0}, {1, 3}, {4}, {3},
    };

    std::vector<float> arrival_times (adj.size(), 0.0f);
    float max_time = 0.0f;
    std::vector<int> in_degree (adj.size(), 0);
    std::queue<int> working_order;
    std::vector<int> topological_order;

    // Kahn: in-degree O(V+E)
    for (const auto& u : adj){
        for (const int v : u){
            in_degree[v]++;
        }
    }

    // Kahn: fila inicial O(V)
    for (size_t i = 0; i < in_degree.size(); ++i){
        if (in_degree[i] == 0){
            working_order.push(static_cast<int>(i));
        }
    }

    // Kahn: BFS O(V+E)
    while (!working_order.empty())
    {
        int u = working_order.front();
        working_order.pop();
        topological_order.push_back(u);

        for (const int v : adj[u])
        {
            in_degree[v]--;
            if (in_degree[v] == 0){
                working_order.push(v);
            }
        }

    }

    if (topological_order.size() < adj.size())
    {
        std::cerr << "DAG Error";
        return 1;
    }

    // Propagação DAG O(V+E)
    for (const auto& u : topological_order){
        arrival_times[u] += delays[u];

        max_time = std::max(max_time, arrival_times[u]);

        for (const int v: adj[u]){
            arrival_times[v] = std::max(arrival_times[v], arrival_times[u]);
        }
    }

    std::cout << "Max Time: " << max_time << std::endl;
}