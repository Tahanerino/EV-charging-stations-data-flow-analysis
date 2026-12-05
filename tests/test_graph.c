#include <assert.h>
#include <stdio.h>
#include "../src/graph.h"

static int edge_count(Edge g[V][V]) {
    int n = 0;
    for (int i = 0; i < V; ++i)
        for (int j = 0; j < V; ++j)
            if (g[i][j].exists) ++n;
    return n;
}

int main(void) {
    Edge g[V][V] = {0};
    init_graph(g);
    assert(edge_count(g) == 10);
    assert(g[0][1].exists && !g[1][0].exists); // directed
    assert(g[0][1].weight == 2);
    assert(g[0][1].data_mask == (DATA_LOCATION | DATA_TIME | DATA_ID | DATA_USAGE));
    assert(g[0][1].authorized);
    assert(!g[2][7].exists);

    simulate_attack(g);
    assert(edge_count(g) == 11);
    assert(g[2][7].exists && !g[2][7].authorized);
    assert(g[2][7].weight == 7);
    assert(g[2][7].data_mask == (DATA_LOCATION | DATA_TIME));

    add_edge(g, V, 1, 3, DATA_LOCATION, true);  // rejected
    add_edge(g, 1, -1, 3, DATA_LOCATION, true); // rejected
    add_edge(g, 0, 7, -1, DATA_LOCATION, true); // rejected
    assert(edge_count(g) == 11);
    assert(!g[0][7].exists);

    reset_graph(g);
    assert(edge_count(g) == 0);
    for (int i = 0; i < V; ++i)
        for (int j = 0; j < V; ++j)
            assert(g[i][j].weight == 0 && g[i][j].data_mask == 0 && !g[i][j].authorized);

    puts("PASS graph: initialization, direction, metadata, attack, validation, reset");
    return 0;
}
