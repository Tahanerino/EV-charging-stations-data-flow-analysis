#ifndef EV_ALGORITHMS_H
#define EV_ALGORITHMS_H
#include "graph.h"
bool bfs(Edge g[V][V], int startNode, int targetNode, unsigned int data_type);
void dfs(Edge g[V][V], int startNode, int targetNode, unsigned int data_type);
bool has_cycle(Edge g[V][V]);
void dijkstra(Edge g[V][V], int startNode, int targetNode);
#endif
