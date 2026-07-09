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
}