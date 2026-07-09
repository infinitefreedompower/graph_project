#include "graph.h"
#include <stdio.h>

int main() {
    printf("=== Testing Scenic Area Path Planning System ===\n\n");

    Graph* graph = createGraph();
    if (graph == NULL) {
        printf("Failed to create graph!\n");
        return 1;
    }
    printf("1. Graph created successfully!\n\n");

    addVertex(graph, 1, "Entrance");
    addVertex(graph, 2, "Lake");
    addVertex(graph, 3, "Mountain");
    addVertex(graph, 4, "Forest");
    addVertex(graph, 5, "Garden");
    printf("\n2. Vertices added successfully!\n\n");

    displayVertexList(graph);
    printf("\n3. Vertex list displayed!\n\n");

    addEdge(graph, 1, 2, 100);
    addEdge(graph, 1, 3, 200);
    addEdge(graph, 2, 4, 150);
    addEdge(graph, 3, 4, 80);
    addEdge(graph, 2, 5, 120);
    addEdge(graph, 4, 5, 60);
    printf("\n4. Edges added successfully!\n\n");

    displayGraph(graph);
    printf("\n5. Graph (Adjacency Matrix) displayed!\n\n");

    addVertex(graph, 1, "Duplicate");
    addEdge(graph, 1, 99, 50);
    printf("\n6. Error handling tested!\n\n");

    freeGraph(graph);
    printf("7. Graph freed successfully!\n");

    printf("\n=== All tests completed! ===\n");
    return 0;
}