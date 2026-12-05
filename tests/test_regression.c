#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include "../src/algorithms.h"
#include "../src/privacy.h"

int main(void) {
    Edge g[V][V] = {0};
    init_graph(g);
    assert(!bfs(g, 0, 0, 0));
    assert(!bfs(g, 0, 0, 64));
    assert(!bfs(g, 0, 0, DATA_LOCATION | DATA_TIME));
    dfs(g, 0, V, DATA_LOCATION); // rejects invalid target, no OOB
    dfs(g, 0, 7, 0); // rejects missing category
    dfs(g, 0, 7, DATA_LOCATION | DATA_TIME); // rejects combined categories
    int one_vertex[] = {-1};
    assert(check_path_privacy(g, one_vertex, 1, DATA_LOCATION) == INVALID_PATH);
    assert(check_path_privacy(g, NULL, 2, DATA_LOCATION) == INVALID_PATH);
    assert(check_path_privacy(g, (int[]){0,1}, 2, 64) == INVALID_PATH);
    assert(check_path_privacy(g, (int[]){6,7}, 2, DATA_USAGE) == AUTHORIZED_PATH);
    add_edge(g, 0, 7, 1, 0, true);
    assert(!g[0][7].exists);
    add_edge(g, 0, 7, 1, 64, true);
    assert(!g[0][7].exists);
    puts("[DIJKSTRA_INT_MAX]");
    reset_graph(g);
    add_edge(g, 0, 1, INT_MAX - 1, DATA_USAGE, true);
    dijkstra(g, 0, 1); // must report INT_MAX, not 'unreachable'
    puts("PASS regression: invalid categories, DFS bounds, invalid privacy paths, masks, max cost");
    return 0;
}
