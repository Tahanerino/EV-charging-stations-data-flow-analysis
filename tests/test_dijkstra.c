#include <stdio.h>
#include "../src/graph.h"
void dijkstra(Edge g[V][V], int startNode, int targetNode);

int main(void) {
    Edge g[V][V] = {0};
    init_graph(g);

    puts("[DIJKSTRA_BASELINE]");
    dijkstra(g, 0, 5);

    puts("[DIJKSTRA_UNREACHABLE]");
    g[2][5].exists = false;
    dijkstra(g, 0, 5);

    puts("[DIJKSTRA_ALTERNATIVE]");
    reset_graph(g);
    init_graph(g);
    add_edge(g, 4, 5, 2, DATA_USAGE, true);
    dijkstra(g, 0, 5);

    puts("[DIJKSTRA_ZERO_COST]");
    reset_graph(g);
    init_graph(g);
    add_edge(g, 0, 5, 0, DATA_USAGE, true);
    dijkstra(g, 0, 5);

    puts("[DIJKSTRA_SOURCE_EQUALS_TARGET]");
    reset_graph(g);
    init_graph(g);
    dijkstra(g, 0, 0);

    puts("[DIJKSTRA_INVALID_NODE]");
    dijkstra(g, 0, V);
    return 0;
}
