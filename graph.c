#include "graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Graph* createGraph() {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    if (graph == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    graph->vertexCount = 0;
    graph->edgeCount = 0;
    for (int i = 0; i < MAX_VERTEX; i++) {
        for (int j = 0; j < MAX_VERTEX; j++) {
            graph->matrix[i][j] = INF;
        }
        graph->matrix[i][i] = 0;
    }
    return graph;
}

void addVertex(Graph* graph, int id, const char* name) {
    if (graph == NULL) {
        printf("Graph is NULL!\n");
        return;
    }
    if (graph->vertexCount >= MAX_VERTEX) {
        printf("Graph is full, cannot add more vertices!\n");
        return;
    }
    for (int i = 0; i < graph->vertexCount; i++) {
        if (graph->vertices[i].id == id) {
            printf("Vertex with id %d already exists!\n", id);
            return;
        }
    }
    graph->vertices[graph->vertexCount].id = id;
    strncpy(graph->vertices[graph->vertexCount].name, name, MAX_NAME_LENGTH - 1);
    graph->vertices[graph->vertexCount].name[MAX_NAME_LENGTH - 1] = '\0';
    graph->vertexCount++;
    printf("Vertex added: id=%d, name=%s\n", id, name);
}

void addEdge(Graph* graph, int fromId, int toId, int weight) {
    if (graph == NULL) {
        printf("Graph is NULL!\n");
        return;
    }
    int fromIndex = -1, toIndex = -1;
    for (int i = 0; i < graph->vertexCount; i++) {
        if (graph->vertices[i].id == fromId) fromIndex = i;
        if (graph->vertices[i].id == toId) toIndex = i;
    }
    if (fromIndex == -1) {
        printf("Vertex with id %d does not exist!\n", fromId);
        return;
    }
    if (toIndex == -1) {
        printf("Vertex with id %d does not exist!\n", toId);
        return;
    }
    graph->matrix[fromIndex][toIndex] = weight;
    graph->matrix[toIndex][fromIndex] = weight;
    graph->edgeCount++;
    printf("Edge added: %d -> %d, weight=%d\n", fromId, toId, weight);
}

void displayGraph(Graph* graph) {
    if (graph == NULL) {
        printf("Graph is NULL!\n");
        return;
    }
    printf("\n=== Adjacency Matrix ===\n");
    printf("      ");
    for (int i = 0; i < graph->vertexCount; i++) {
        printf("%-6d", graph->vertices[i].id);
    }
    printf("\n");
    for (int i = 0; i < graph->vertexCount; i++) {
        printf("%-6d", graph->vertices[i].id);
        for (int j = 0; j < graph->vertexCount; j++) {
            if (graph->matrix[i][j] == INF) {
                printf("%-6s", "INF");
            } else {
                printf("%-6d", graph->matrix[i][j]);
            }
        }
        printf("\n");
    }
}

void displayVertexList(Graph* graph) {
    if (graph == NULL) {
        printf("Graph is NULL!\n");
        return;
    }
    printf("\n=== Vertex List ===\n");
    printf("ID\tName\n");
    printf("-------------------\n");
    for (int i = 0; i < graph->vertexCount; i++) {
        printf("%d\t%s\n", graph->vertices[i].id, graph->vertices[i].name);
    }
}

void freeGraph(Graph* graph) {
    if (graph != NULL) {
        free(graph);
    }
}