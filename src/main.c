#include <stdio.h>
#include "graph.h"

bool bfs(Edge g[V][V], int startNode, int targetNode, unsigned int data_type);
void dfs(Edge g[V][V], int startNode, int targetNode, unsigned int data_type);
bool has_cycle(Edge g[V][V]);
void dijkstra(Edge g[V][V], int startNode, int targetNode);
bool check_path_privacy(Edge g[V][V], int path[], int length, unsigned int data_type);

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
    dfs(graph, 0, 7, DATA_LOCATION);

    printf("\n=== DFS: COMPROMISED NETWORK ===\n");
    simulate_attack(graph);
    dfs(graph, 0, 7, DATA_LOCATION);

    reset_graph(graph);
    init_graph(graph);

    printf("\n=== CYCLE DETECTION: NORMAL ===\n");

    printf("Contains cycle: %s\n",
           has_cycle(graph) ? "YES" : "NO");

    // Operator -> Gateway ( we introduced a cycle)
    add_edge(graph, 4, 2, 3, DATA_USAGE, true);

    printf("\n=== CYCLE DETECTION: MODIFIED GRAPH ===\n");

    printf("Contains cycle: %s\n",
           has_cycle(graph) ? "YES" : "NO");

    reset_graph(graph);
    init_graph(graph);

    printf("\n=== DIJKSTRA: EV TO BILLING ===\n");
    dijkstra(graph, 0, 5);

    reset_graph(graph);
    init_graph(graph);

    int normal_path[] = {0, 1, 2};
    int payment_path[] = {0, 1, 2, 5};
    int identifier_path[] = {0, 1, 2, 5};
    int attack_path[] = {0, 1, 2, 7};

    printf("\n=== TEST 1: NORMAL LOCATION FLOW ===\n");
    check_path_privacy(graph, normal_path, 3, DATA_LOCATION);

    printf("\n=== TEST 2: INVALID PAYMENT FLOW ===\n");
    check_path_privacy(graph, payment_path, 4, DATA_PAYMENT);

    printf("\n=== TEST 3: AUTHORIZED IDENTIFIER FLOW ===\n");
    check_path_privacy(graph, identifier_path, 4, DATA_ID);

    simulate_attack(graph);

    printf("\n=== TEST 4: COMPROMISED LOCATION FLOW ===\n");
    check_path_privacy(graph, attack_path, 4, DATA_LOCATION);
    return 0;
}