#include <stdio.h>
#include <stdbool.h>

#define DATA_LOCATION 1
#define DATA_TIME 2
#define DATA_PAYMENT 4
#define DATA_ID 8
#define DATA_USAGE 16
#define DATA_MODEL 32

#define V 8

typedef struct Edge
{
    bool exists;
    int weight;
    unsigned int data_mask;
    bool authorized;
} Edge;

// Initialize adjacecy matrix
Edge graph[V][V] = {0};

void add_edge(Edge g[V][V], int src, int dest, int weight, unsigned int data_mask, bool authorized)
{
    // Validate src and dest
    if (src < 0 || src >= V)
    {
        printf("Invalid source node\n");
        return;
    }
    if (dest < 0 || dest >= V)
    {
        printf("Invalid destination node\n");
        return;
    }
    // Validate that weight is nonnegative
    if (weight < 0)
    {
        printf("Weight should be nonnegative");
        return;
    }
    g[src][dest].exists = true;
    g[src][dest].weight = weight;
    g[src][dest].authorized = authorized;
    g[src][dest].data_mask = data_mask;
}

// Adding edge following the established convention in the report
void init_graph(Edge g[V][V]) {
    // EV -> Charger
    add_edge(g, 0, 1, 2,
             DATA_LOCATION | DATA_TIME | DATA_ID | DATA_USAGE, true);

    // Charger -> Gateway
    add_edge(g, 1, 2, 3,
             DATA_LOCATION | DATA_TIME | DATA_ID | DATA_USAGE, true);

    // Gateway -> FL Server
    add_edge(g, 2, 3, 5, DATA_MODEL, true);

    // FL Server -> Operator
    add_edge(g, 3, 4, 2, DATA_MODEL, true);

    // Gateway -> Billing
    add_edge(g, 2, 5, 4, DATA_PAYMENT | DATA_ID, true);

    // Billing -> Analytics
    add_edge(g, 5, 6, 3, DATA_USAGE, true);

    // Analytics -> Observer
    add_edge(g, 6, 7, 2, DATA_USAGE, true);

    // Operator -> Analytics
    add_edge(g, 4, 6, 4, DATA_USAGE, true);

    // Charger -> Operator
    add_edge(g, 1, 4, 3, DATA_USAGE, true);

    // Gateway -> Operator
    add_edge(g, 2, 4, 6, DATA_USAGE, true);
}

void reset_graph(Edge g[V][V])
{
    for (int i = 0; i < V; i++)
    {
        for (int j = 0; j < V; j++)
        {
            g[i][j].exists = false;
            g[i][j].weight = 0;
            g[i][j].data_mask = 0;
            g[i][j].authorized = false;
        }
    }
}

void print_graph(Edge g[V][V])
{
    for (int i = 0; i < V; i++)
    {
        for (int j = 0; j < V; j++)
        {
            if (g[i][j].exists)
            {
                printf("%d -> %d | Weight: %d | Data mask: %u | Authorized: %s\n",
                       i, j,
                       g[i][j].data_mask,
                       g[i][j].weight,
                       g[i][j].authorized ? "Yes" : "No");
            }
        }
    }
}

void simulate_attack(Edge g[V][V]) {
    // Compromised Gateway -> Unauthorized Observer
    add_edge(g, 2, 7, 7,
             DATA_LOCATION | DATA_TIME, false);
}

int main()
{
    init_graph(graph);

    printf("=== NORMAL NETWORK ===\n");
    print_graph(graph);

    reset_graph(graph);
    init_graph(graph);
    simulate_attack(graph);

    printf("\n=== COMPROMISED NETWORK ===\n");
    print_graph(graph);

    return 0;
}