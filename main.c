HEAD
#include "graph_adjlist.h"

int main() {
    GraphAdjList G;
    InitGraph(&G);
    
    printf("=== Testing Graph Adjacency List ===\n\n");
    
    printf("1. Adding vertices...\n");
    AddVertex(&G, "A");
    AddVertex(&G, "B");
    AddVertex(&G, "C");
    AddVertex(&G, "D");
    AddVertex(&G, "E");
    printf("Vertices added: A, B, C, D, E\n");
    
    printf("\n2. Adding edges...\n");
    AddEdge(&G, "A", "B", 5);
    AddEdge(&G, "A", "C", 3);
    AddEdge(&G, "B", "D", 2);
    AddEdge(&G, "C", "D", 7);
    AddEdge(&G, "C", "E", 4);
    AddEdge(&G, "D", "E", 6);
    printf("Edges added: AB(5), AC(3), BD(2), CD(7), CE(4), DE(6)\n");
    
    printf("\n3. Printing graph...\n");
    PrintGraph(&G);
    
    printf("\n4. DFS traversal...\n");
    DFS(&G, 0);
    
    printf("\n5. BFS traversal...\n");
    BFS(&G, 0);
    
    printf("\n6. Deleting edge AC...\n");
    DeleteEdge(&G, "A", "C");
    PrintGraph(&G);
    
    printf("\n7. Testing duplicate vertex...\n");
    AddVertex(&G, "A");
    
    printf("\n8. Testing duplicate edge...\n");
    AddEdge(&G, "A", "B", 5);
    
    DestroyGraph(&G);
    printf("\nGraph destroyed successfully!\n");
    
    return 0;
#include "graph.h"
#include <stdio.h>
#include <stdlib.h>

void menu() {
    printf("\n=== Scenic Area Path Planning System ===\n");
    printf("1. Create Graph\n");
    printf("2. Add Vertex\n");
    printf("3. Add Edge\n");
    printf("4. Display Graph (Adjacency Matrix)\n");
    printf("5. Display Vertex List\n");
    printf("6. Exit\n");
    printf("Please enter your choice: ");
}

void clearInputBuffer() {
    while (getchar() != '\n')
        ;
}

int main() {
    Graph* graph = NULL;
    int choice;
    int id, fromId, toId, weight;
    char name[MAX_NAME_LENGTH];
    int ret;

    while (1) {
        menu();
        ret = scanf("%d", &choice);
        if (ret != 1) {
            clearInputBuffer();
            choice = 0;
        }

        switch (choice) {
            case 1:
                if (graph != NULL) {
                    freeGraph(graph);
                }
                graph = createGraph();
                if (graph != NULL) {
                    printf("Graph created successfully!\n");
                }
                break;

            case 2:
                if (graph == NULL) {
                    printf("Please create a graph first!\n");
                    break;
                }
                printf("Enter vertex id: ");
                ret = scanf("%d", &id);
                if (ret != 1) {
                    clearInputBuffer();
                    printf("Invalid input!\n");
                    break;
                }
                printf("Enter vertex name: ");
                scanf("%s", name);
                addVertex(graph, id, name);
                break;

            case 3:
                if (graph == NULL) {
                    printf("Please create a graph first!\n");
                    break;
                }
                printf("Enter start vertex id: ");
                ret = scanf("%d", &fromId);
                if (ret != 1) {
                    clearInputBuffer();
                    printf("Invalid input!\n");
                    break;
                }
                printf("Enter end vertex id: ");
                ret = scanf("%d", &toId);
                if (ret != 1) {
                    clearInputBuffer();
                    printf("Invalid input!\n");
                    break;
                }
                printf("Enter path weight (distance): ");
                ret = scanf("%d", &weight);
                if (ret != 1) {
                    clearInputBuffer();
                    printf("Invalid input!\n");
                    break;
                }
                addEdge(graph, fromId, toId, weight);
                break;

            case 4:
                if (graph == NULL) {
                    printf("Please create a graph first!\n");
                    break;
                }
                displayGraph(graph);
                break;

            case 5:
                if (graph == NULL) {
                    printf("Please create a graph first!\n");
                    break;
                }
                displayVertexList(graph);
                break;

            case 6:
                if (graph != NULL) {
                    freeGraph(graph);
                }
                printf("Exiting...\n");
                return 0;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
feature/adjmatrix
}