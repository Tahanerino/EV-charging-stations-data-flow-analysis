
#include <stdio.h>
#include <stdbool.h>
#include "graph.h"
#include "stack.h"

#define WHITE 0
#define GRAY 1
#define BLACK 2

void dfs(Edge g[V][V], int startNode, int targetNode, unsigned int data_type)
{

    const unsigned int known_types =
        DATA_LOCATION | DATA_TIME | DATA_PAYMENT |
        DATA_ID | DATA_USAGE | DATA_MODEL;

    if (data_type == 0 ||
        (data_type & ~known_types) != 0 ||
        (data_type & (data_type - 1)) != 0)
    {
        printf("Invalid data type\n");
        return;
    }
    if (startNode < 0 || startNode >= V)
    {
        printf("Invalid starting node\n");
        return;
    }

    if (targetNode < 0 || targetNode >= V)
    {
        printf("Invalid target node\n");
        return;
    }
    bool visited[V] = {false};

    // DFS Path Reconstruction using the parent array

    int parent[V];

    for (int i = 0; i < V; i++)
    {
        parent[i] = -1;
    }

    Stack s;
    initialize(&s);

    visited[startNode] = true;
    pushStack(&s, startNode);

    printf("DFS traversal for data type %s: ", get_data_type_name(data_type));

    while (!isStackEmpty(&s))
    {
        int cur = popStack(&s);

        printf("%d ", cur);

        for (int i = V - 1; i >= 0; i--)
        {
            if (g[cur][i].exists &&
                (g[cur][i].data_mask & data_type) &&
                !visited[i])
            {
                visited[i] = true;
                parent[i] = cur;
                pushStack(&s, i);
            }
        }
    }

    printf("\n");

    if (!visited[targetNode])
    {
        printf("No disclosure path found.\n");
        return;
    }

    int path[V];
    int count = 0;

    for (int at = targetNode; at != -1; at = parent[at])
    {
        path[count++] = at;
    }

    printf("Disclosure path: ");

    for (int i = count - 1; i >= 0; i--)
    {
        printf("%d", path[i]);

        if (i > 0)
        {
            printf(" -> ");
        }
    }

    printf("\n");
}

// Checking for cycles in the graph using recursive DFS

// Helper function for cycle detection
bool cycle_dfs(Edge g[V][V], int node, int color[V])
{
    color[node] = GRAY;

    for (int i = 0; i < V; i++)
    {
        if (!g[node][i].exists)
            continue;

        if (color[i] == GRAY)
        {
            printf("Cycle detected through edge %d -> %d\n",
                   node, i);
            return true;
        }

        if (color[i] == WHITE)
        {
            if (cycle_dfs(g, i, color))
                return true;
        }
    }

    color[node] = BLACK;
    return false;
}

// We check for cycles in the entire graph in case the components are disconnected ( a failure in the analytics services node for example)

bool has_cycle(Edge g[V][V])
{
    int color[V] = {WHITE};

    for (int i = 0; i < V; i++)
    {
        if (color[i] == WHITE)
        {
            if (cycle_dfs(g, i, color))
                return true;
        }
    }

    return false;
}
