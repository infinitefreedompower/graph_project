#ifndef GRAPH_ADJLIST_H
#define GRAPH_ADJLIST_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTEX_NAME 20
#define MAX_VERTEX_NUM 100

typedef struct EdgeNode {
    int adjvex;
    int weight;
    struct EdgeNode *nextedge;
} EdgeNode;

typedef struct VertexNode {
    char data[MAX_VERTEX_NAME];
    EdgeNode *firstedge;
} VertexNode;

typedef struct {
    VertexNode adjlist[MAX_VERTEX_NUM];
    int vertex_num;
    int edge_num;
} GraphAdjList;

void InitGraph(GraphAdjList *G);
int AddVertex(GraphAdjList *G, const char *name);
int AddEdge(GraphAdjList *G, const char *v1, const char *v2, int weight);
int DeleteEdge(GraphAdjList *G, const char *v1, const char *v2);
int LocateVertex(GraphAdjList *G, const char *name);
void PrintGraph(GraphAdjList *G);
void DFS(GraphAdjList *G, int start);
void BFS(GraphAdjList *G, int start);
void DestroyGraph(GraphAdjList *G);

#endif