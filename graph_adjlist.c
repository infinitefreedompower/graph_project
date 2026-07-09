#include "graph_adjlist.h"

void InitGraph(GraphAdjList *G) {
    G->vertex_num = 0;
    G->edge_num = 0;
    for (int i = 0; i < MAX_VERTEX_NUM; i++) {
        G->adjlist[i].firstedge = NULL;
        memset(G->adjlist[i].data, 0, sizeof(G->adjlist[i].data));
    }
}

int LocateVertex(GraphAdjList *G, const char *name) {
    for (int i = 0; i < G->vertex_num; i++) {
        if (strcmp(G->adjlist[i].data, name) == 0) {
            return i;
        }
    }
    return -1;
}

int AddVertex(GraphAdjList *G, const char *name) {
    if (G->vertex_num >= MAX_VERTEX_NUM) {
        printf("Error: Vertex number exceeds maximum!\n");
        return -1;
    }
    if (LocateVertex(G, name) != -1) {
        printf("Error: Vertex '%s' already exists!\n", name);
        return -1;
    }
    strncpy(G->adjlist[G->vertex_num].data, name, MAX_VERTEX_NAME - 1);
    G->adjlist[G->vertex_num].firstedge = NULL;
    G->vertex_num++;
    return G->vertex_num - 1;
}

int AddEdge(GraphAdjList *G, const char *v1, const char *v2, int weight) {
    int i = LocateVertex(G, v1);
    int j = LocateVertex(G, v2);
    if (i == -1 || j == -1) {
        printf("Error: Vertex not found!\n");
        return -1;
    }
    
    EdgeNode *p = G->adjlist[i].firstedge;
    while (p != NULL) {
        if (p->adjvex == j) {
            printf("Error: Edge already exists!\n");
            return -1;
        }
        p = p->nextedge;
    }
    
    EdgeNode *new_edge = (EdgeNode *)malloc(sizeof(EdgeNode));
    if (new_edge == NULL) {
        printf("Error: Memory allocation failed!\n");
        return -1;
    }
    new_edge->adjvex = j;
    new_edge->weight = weight;
    new_edge->nextedge = G->adjlist[i].firstedge;
    G->adjlist[i].firstedge = new_edge;
    
    EdgeNode *new_edge2 = (EdgeNode *)malloc(sizeof(EdgeNode));
    if (new_edge2 == NULL) {
        printf("Error: Memory allocation failed!\n");
        free(new_edge);
        return -1;
    }
    new_edge2->adjvex = i;
    new_edge2->weight = weight;
    new_edge2->nextedge = G->adjlist[j].firstedge;
    G->adjlist[j].firstedge = new_edge2;
    
    G->edge_num++;
    return 0;
}

int DeleteEdge(GraphAdjList *G, const char *v1, const char *v2) {
    int i = LocateVertex(G, v1);
    int j = LocateVertex(G, v2);
    if (i == -1 || j == -1) {
        printf("Error: Vertex not found!\n");
        return -1;
    }
    
    EdgeNode *p = G->adjlist[i].firstedge;
    EdgeNode *pre = NULL;
    while (p != NULL && p->adjvex != j) {
        pre = p;
        p = p->nextedge;
    }
    if (p == NULL) {
        printf("Error: Edge not found!\n");
        return -1;
    }
    
    if (pre == NULL) {
        G->adjlist[i].firstedge = p->nextedge;
    } else {
        pre->nextedge = p->nextedge;
    }
    free(p);
    
    EdgeNode *q = G->adjlist[j].firstedge;
    EdgeNode *pre_q = NULL;
    while (q != NULL && q->adjvex != i) {
        pre_q = q;
        q = q->nextedge;
    }
    if (pre_q == NULL) {
        G->adjlist[j].firstedge = q->nextedge;
    } else {
        pre_q->nextedge = q->nextedge;
    }
    free(q);
    
    G->edge_num--;
    return 0;
}

void PrintGraph(GraphAdjList *G) {
    printf("\nGraph Adjacency List:\n");
    printf("Number of vertices: %d\n", G->vertex_num);
    printf("Number of edges: %d\n", G->edge_num);
    printf("------------------------\n");
    
    for (int i = 0; i < G->vertex_num; i++) {
        printf("%s -> ", G->adjlist[i].data);
        EdgeNode *p = G->adjlist[i].firstedge;
        while (p != NULL) {
            printf("%s(%d) ", G->adjlist[p->adjvex].data, p->weight);
            p = p->nextedge;
        }
        printf("\n");
    }
}

static void DFS_visit(GraphAdjList *G, int v, int visited[]) {
    visited[v] = 1;
    printf("%s ", G->adjlist[v].data);
    
    EdgeNode *p = G->adjlist[v].firstedge;
    while (p != NULL) {
        if (!visited[p->adjvex]) {
            DFS_visit(G, p->adjvex, visited);
        }
        p = p->nextedge;
    }
}

void DFS(GraphAdjList *G, int start) {
    if (start < 0 || start >= G->vertex_num) {
        printf("Error: Invalid start vertex!\n");
        return;
    }
    
    int visited[MAX_VERTEX_NUM] = {0};
    printf("\nDFS traversal starting from %s: ", G->adjlist[start].data);
    DFS_visit(G, start, visited);
    printf("\n");
}

void BFS(GraphAdjList *G, int start) {
    if (start < 0 || start >= G->vertex_num) {
        printf("Error: Invalid start vertex!\n");
        return;
    }
    
    int visited[MAX_VERTEX_NUM] = {0};
    int queue[MAX_VERTEX_NUM];
    int front = 0, rear = 0;
    
    visited[start] = 1;
    queue[rear++] = start;
    
    printf("\nBFS traversal starting from %s: ", G->adjlist[start].data);
    
    while (front < rear) {
        int v = queue[front++];
        printf("%s ", G->adjlist[v].data);
        
        EdgeNode *p = G->adjlist[v].firstedge;
        while (p != NULL) {
            if (!visited[p->adjvex]) {
                visited[p->adjvex] = 1;
                queue[rear++] = p->adjvex;
            }
            p = p->nextedge;
        }
    }
    printf("\n");
}

void DestroyGraph(GraphAdjList *G) {
    for (int i = 0; i < G->vertex_num; i++) {
        EdgeNode *p = G->adjlist[i].firstedge;
        while (p != NULL) {
            EdgeNode *temp = p;
            p = p->nextedge;
            free(temp);
        }
        G->adjlist[i].firstedge = NULL;
    }
    G->vertex_num = 0;
    G->edge_num = 0;
}