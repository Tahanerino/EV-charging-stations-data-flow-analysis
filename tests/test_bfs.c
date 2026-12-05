#include <assert.h>
#include <stdio.h>
#include "../src/graph.h"

bool bfs(Edge g[V][V], int startNode, int targetNode, unsigned int data_type);

int main(void) {
    Edge g[V][V] = {0};
    init_graph(g);

    puts("[BFS_NORMAL]");
    assert(bfs(g, 0, 2, DATA_LOCATION));
    assert(!bfs(g, 0, 7, DATA_LOCATION));
    assert(!bfs(g, 0, 7, DATA_TIME));
    assert(bfs(g, 0, 7, DATA_USAGE)); // legitimate usage-data route 0->1->4->6->7
    assert(!bfs(g, 0, 7, DATA_PAYMENT));
    assert(!bfs(g, 0, 3, DATA_LOCATION)); // model-update edge blocks location

    puts("[BFS_ATTACK]");
    simulate_attack(g);
    assert(bfs(g, 0, 7, DATA_LOCATION));
    assert(bfs(g, 0, 7, DATA_TIME));

    puts("[BFS_DISCONNECTED]");
    reset_graph(g);
    init_graph(g);
    g[1][2].exists = false;
    assert(!bfs(g, 0, 2, DATA_LOCATION));

    // Invalid indices must return false; do not read outside arrays.
    assert(!bfs(g, -1, 7, DATA_LOCATION));
    assert(!bfs(g, 0, V, DATA_LOCATION));
    puts("PASS bfs: categories, compromised link, disconnected, input validation");
    return 0;
}
