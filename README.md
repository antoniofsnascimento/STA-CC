# STA-CC

**Static Timing Analysis (STA)** engine in C++ for combinational gate-level digital circuits, built around **Data-Oriented Design (SoA)** and **Flat CSR** graph representations.

## Overview

STA-CC models digital circuits as Directed Acyclic Graphs (DAGs) to evaluate worst-case signal propagation delays in $O(V + E)$ time without dynamic boolean simulation:

- **DAG Topological Ordering:** Uses Kahn's algorithm with a pre-allocated linear queue to resolve gate dependencies and detect illegal combinational feedback loops.
- **Cache-Conscious Memory Layout:** Replaces pointer-heavy adjacency lists with Structure of Arrays (SoA) gate attributes and a 2-array Compressed Sparse Row (`fanout_offsets`, `fanout_targets`) topology.
- **Forward Delay Propagation:** Computes Actual Arrival Times (AAT) across the network to determine the critical path delay and maximum clock boundary.

## Quick Start

Compile and run with AddressSanitizer and UndefinedBehaviorSanitizer enabled:

```bash
clang++ -std=c++23 -O3 -g -fsanitize=address,undefined -Wall -Wextra -Wconversion -Wsign-conversion main.cpp -o stacc
./stacc