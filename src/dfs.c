
#include <stdio.h>
#include <stdbool.h>
#include "graph.h"
#include "stack.c"

void dfs(Edge g[V][V], int startNode, unsigned int data_type)
{
    if (startNode < 0 || startNode >= V) {
        printf("Invalid starting node\n");
        return;
    }

    bool visited[V] = {false};

    Stack s;
    initialize(&s);

    push(&s, startNode);

    printf("DFS traversal: ");

    while (!isEmpty(&s))
    {
        int cur = pop(&s);

        if (!visited[cur])
        {
            visited[cur] = true;
            printf("%d ", cur);

            for (int i = V - 1; i >= 0; i--)
            {
                if (g[cur][i].exists &&
                    (g[cur][i].data_mask & data_type) &&
                    !visited[i])
                {
                    push(&s, i);
                }
            }
        }
    }

    printf("\n");
}
