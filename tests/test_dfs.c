#include <assert.h>
#include <stdio.h>
#include "../src/graph.h"

void dfs(Edge g[V][V], int startNode, int targetNode, unsigned int data_type);
bool has_cycle(Edge g[V][V]);

int main(void) {
    Edge g[V][V] = {0};
    init_graph(g);

    puts("[DFS_NORMAL]");
    dfs(g, 0, 7, DATA_LOCATION);
    assert(!has_cycle(g));

    puts("[DFS_ATTACK]");
    simulate_attack(g);
    dfs(g, 0, 7, DATA_LOCATION);
    assert(!has_cycle(g)); // unauthorized edge does not itself create a directed cycle

    puts("[DFS_CYCLE]");
    reset_graph(g);
    init_graph(g);
    add_edge(g, 4, 2, 3, DATA_USAGE, true);
    assert(has_cycle(g));

    puts("[DFS_SELF_LOOP]");
    reset_graph(g);
    add_edge(g, 6, 6, 0, DATA_USAGE, true);
    assert(has_cycle(g));

    puts("[DFS_DISCONNECTED_CYCLE]");
    reset_graph(g);
    add_edge(g, 5, 6, 1, DATA_USAGE, true);
    add_edge(g, 6, 5, 1, DATA_USAGE, true);
    assert(has_cycle(g)); // must check disconnected components, not only vertex 0

    puts("PASS dfs: normal, disclosure chain, cycles, self-loop, disconnected component");
    return 0;
}
