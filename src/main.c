#include <stdio.h>
#include "graph.h"

bool bfs(Edge g[V][V], int startNode, int targetNode, unsigned int data_type);
void dfs(Edge g[V][V], int startNode, int targetNode, unsigned int data_type);

int main(void)
{
    Edge graph[V][V] = {0};
    init_graph(graph);

    // Normal network
    printf("=== NORMAL NETWORK ===\n");

    bool location = bfs(graph, 0, 7, DATA_LOCATION);
    bool timestamp = bfs(graph, 0, 7, DATA_TIME);

    printf("Potential linkability: %s\n",
           (location && timestamp) ? "YES" : "NO");

    // Compromised network
    simulate_attack(graph);

    printf("\n=== COMPROMISED NETWORK ===\n");

    location = bfs(graph, 0, 7, DATA_LOCATION);
    timestamp = bfs(graph, 0, 7, DATA_TIME);

    printf("Potential linkability: %s\n",
           (location && timestamp) ? "YES" : "NO");

    printf("\n=== DFS: NORMAL NETWORK ===\n");
    reset_graph(graph);
    init_graph(graph);
    dfs(graph, 0, 7 ,DATA_LOCATION);

    printf("\n=== DFS: COMPROMISED NETWORK ===\n");
    simulate_attack(graph);
    dfs(graph, 0, 7,DATA_LOCATION);

    return 0;
}