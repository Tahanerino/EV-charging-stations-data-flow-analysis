#ifndef GRAPH_H
#define GRAPH_H

#include <stdbool.h>

#define V 8

#define DATA_LOCATION 1
#define DATA_TIME 2
#define DATA_PAYMENT 4
#define DATA_ID 8
#define DATA_USAGE 16
#define DATA_MODEL 32

typedef struct Edge {
    bool exists;
    int weight;
    unsigned int data_mask;
    bool authorized;
} Edge;

void add_edge(Edge g[V][V], int src, int dest,
              int weight, unsigned int data_mask,
              bool authorized);

void init_graph(Edge g[V][V]);
void reset_graph(Edge g[V][V]);
void print_graph(Edge g[V][V]);
void simulate_attack(Edge g[V][V]);
const char *get_data_type_name(unsigned int data_type);
unsigned int allowed_data_for_vertex(int vertex);

#endif