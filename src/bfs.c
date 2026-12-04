
#include <stdio.h>
#include <stdbool.h>
#include "graph.h"
#include "queue.c"

bool bfs(Edge g[V][V], int startNode, int targetNode, unsigned int data_type)
{
    if (startNode < 0 || startNode >= V)
    {
        printf("Invalid starting node\n");
        return false;
    }

    if (targetNode < 0 || targetNode >= V)
    {
        printf("Invalid target node\n");
        return false;
    }

    bool visited[V] = {false};

    Queue q;
    initializeQueue(&q);

    visited[startNode] = true;
    enqueue(&q, startNode);

    printf("BFS traversal for data type %s:" , get_data_type_name(data_type));

    while (!isEmpty(&q))
    {
        int cur = peek(&q);
        dequeue(&q);

        printf("%d ", cur);

        for (int i = 0; i < V; i++)
        {
            if (g[cur][i].exists &&
                (g[cur][i].data_mask & data_type) &&
                !visited[i])
            {
                visited[i] = true;
                enqueue(&q, i);
            }
        }
    }
    printf("\n");
    return visited[targetNode];
}
