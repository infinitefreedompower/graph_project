#ifndef GRAPH_H
#define GRAPH_H

#define MAX_VERTEX 50
#define MAX_NAME_LENGTH 50
#define INF 99999

typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
} Vertex;

typedef struct {
    Vertex vertices[MAX_VERTEX];
    int matrix[MAX_VERTEX][MAX_VERTEX];
    int vertexCount;
    int edgeCount;
} Graph;

Graph* createGraph();
void addVertex(Graph* graph, int id, const char* name);
void addEdge(Graph* graph, int fromId, int toId, int weight);
void displayGraph(Graph* graph);
void displayVertexList(Graph* graph);
void freeGraph(Graph* graph);

#endif