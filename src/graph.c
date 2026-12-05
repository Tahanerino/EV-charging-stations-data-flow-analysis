#include <stdio.h>
#include <stdbool.h>
#include "graph.h"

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
    
    //Validate data mask
    const unsigned int known_types =
        DATA_LOCATION | DATA_TIME |
        DATA_PAYMENT | DATA_ID |
        DATA_USAGE | DATA_MODEL;

    if (data_mask == 0 || (data_mask & ~known_types) != 0)
    {
        printf("Invalid data mask\n");
        return;
    }
    g[src][dest].exists = true;
    g[src][dest].weight = weight;
    g[src][dest].authorized = authorized;
    g[src][dest].data_mask = data_mask;
}

// Adding edge following the established convention in the report
void init_graph(Edge g[V][V])
{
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
                       g[i][j].weight,
                       g[i][j].data_mask,
                       g[i][j].authorized ? "Yes" : "No");
            }
        }
    }
}

void simulate_attack(Edge g[V][V])
{
    // Compromised Gateway -> Unauthorized Observer
    add_edge(g, 2, 7, 7,
             DATA_LOCATION | DATA_TIME, false);
}

// Helper function to get the data type
const char *get_data_type_name(unsigned int data_type)
{
    switch (data_type)
    {
    case DATA_LOCATION:
        return "LOCATION";
    case DATA_TIME:
        return "TIME";
    case DATA_PAYMENT:
        return "PAYMENT";
    case DATA_ID:
        return "ID";
    case DATA_USAGE:
        return "USAGE";
    case DATA_MODEL:
        return "MODEL";
    default:
        return "UNKNOWN";
    }
}

unsigned int allowed_data_for_vertex(int vertex)
{
    switch (vertex)
    {
    case 0: // EV
        return DATA_LOCATION | DATA_TIME |
               DATA_ID | DATA_USAGE;

    case 1: // Charger
    case 2: // Gateway
        return DATA_LOCATION | DATA_TIME |
               DATA_PAYMENT | DATA_ID |
               DATA_USAGE | DATA_MODEL;

    case 3: // FL Server
        return DATA_MODEL;

    case 4: // Operator
        return DATA_USAGE | DATA_MODEL;

    case 5: // Billing
        return DATA_PAYMENT | DATA_ID;

    case 6: // Analytics
        return DATA_USAGE;

    case 7: // External observer
        return DATA_USAGE;

    default:
        return 0;
    }
}