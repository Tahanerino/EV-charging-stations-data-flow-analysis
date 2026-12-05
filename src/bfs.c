
#include <stdio.h>
#include <stdbool.h>
#include "graph.h"
#include "queue.h"

bool bfs(Edge g[V][V], int startNode, int targetNode, unsigned int data_type)
{

    const unsigned int known_types =
        DATA_LOCATION | DATA_TIME | DATA_PAYMENT |
        DATA_ID | DATA_USAGE | DATA_MODEL;

    if (data_type == 0 ||
        (data_type & ~known_types) != 0 ||
        (data_type & (data_type - 1)) != 0)
    {
        printf("Invalid data type\n");
        return false;
    }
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

    printf("BFS traversal for data type %s:", get_data_type_name(data_type));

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
