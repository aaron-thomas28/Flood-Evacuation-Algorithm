#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define INF 999999

typedef struct Edge {
    int vertex;
    int weight;
    struct Edge *next;
} Edge;

typedef struct {
    int vertex;
    int distance;
} HeapNode;

typedef struct {
    HeapNode *nodes;
    int size;
    int capacity;
} MinHeap;

Edge *createEdge(int vertex, int weight) {
    Edge *newEdge = (Edge *)malloc(sizeof(Edge));
    newEdge->vertex = vertex;
    newEdge->weight = weight;
    newEdge->next = NULL;
    return newEdge;
}

void addEdge(Edge **graph, int u, int v, int weight) {
    Edge *edge1 = createEdge(v, weight);
    edge1->next = graph[u];
    graph[u] = edge1;

    Edge *edge2 = createEdge(u, weight);
    edge2->next = graph[v];
    graph[v] = edge2;
}

MinHeap *createHeap(int capacity) {
    MinHeap *heap = (MinHeap *)malloc(sizeof(MinHeap));
    heap->nodes = (HeapNode *)malloc(capacity * sizeof(HeapNode));
    heap->size = 0;
    heap->capacity = capacity;
    return heap;
}

void swap(HeapNode *a, HeapNode *b) {
    HeapNode temp = *a;
    *a = *b;
    *b = temp;
}

void heapifyUp(MinHeap *heap, int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;

        if (heap->nodes[parent].distance <= heap->nodes[index].distance) {
            break;
        }

        swap(&heap->nodes[parent], &heap->nodes[index]);
        index = parent;
    }
}

void heapifyDown(MinHeap *heap, int index) {
    while (1) {
        int smallest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < heap->size &&
            heap->nodes[left].distance < heap->nodes[smallest].distance) {
            smallest = left;
        }

        if (right < heap->size &&
            heap->nodes[right].distance < heap->nodes[smallest].distance) {
            smallest = right;
        }

        if (smallest == index) {
            break;
        }

        swap(&heap->nodes[index], &heap->nodes[smallest]);
        index = smallest;
    }
}

void push(MinHeap *heap, int vertex, int distance) {
    heap->nodes[heap->size].vertex = vertex;
    heap->nodes[heap->size].distance = distance;
    heapifyUp(heap, heap->size);
    heap->size++;
}

HeapNode pop(MinHeap *heap) {
    HeapNode minNode = heap->nodes[0];
    heap->nodes[0] = heap->nodes[heap->size - 1];
    heap->size--;
    heapifyDown(heap, 0);
    return minNode;
}

void dijkstra(Edge **graph, int n, int source) {
    int *distance = (int *)malloc(n * sizeof(int));
    int *visited = (int *)malloc(n * sizeof(int));

    for (int i = 0; i < n; i++) {
        distance[i] = INF;
        visited[i] = 0;
    }

    distance[source] = 0;

    MinHeap *heap = createHeap(n * n);
    push(heap, source, 0);

    while (heap->size > 0) {
        HeapNode current = pop(heap);
        int u = current.vertex;

        if (visited[u]) {
            continue;
        }

        visited[u] = 1;

        Edge *temp = graph[u];

        while (temp != NULL) {
            int v = temp->vertex;
            int weight = temp->weight;

            if (!visited[v] && distance[u] + weight < distance[v]) {
                distance[v] = distance[u] + weight;
                push(heap, v, distance[v]);
            }

            temp = temp->next;
        }
    }

    free(distance);
    free(visited);
    free(heap->nodes);
    free(heap);
}

void floydWarshall(int **matrix, int n) {
    int **dist = (int **)malloc(n * sizeof(int *));

    for (int i = 0; i < n; i++) {
        dist[i] = (int *)malloc(n * sizeof(int));

        for (int j = 0; j < n; j++) {
            dist[i][j] = matrix[i][j];
        }
    }

    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (dist[i][k] != INF &&
                    dist[k][j] != INF &&
                    dist[i][k] + dist[k][j] < dist[i][j]) {

                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }

    for (int i = 0; i < n; i++) {
        free(dist[i]);
    }

    free(dist);
}

void generateGraph(Edge **listGraph, int **matrixGraph, int n) {
    int density = 30;

    for (int i = 0; i < n; i++) {
        listGraph[i] = NULL;

        for (int j = 0; j < n; j++) {
            if (i == j) {
                matrixGraph[i][j] = 0;
            } else {
                matrixGraph[i][j] = INF;
            }
        }
    }

    for (int i = 0; i < n - 1; i++) {
        int weight = (rand() % 20) + 1;

        addEdge(listGraph, i, i + 1, weight);
        matrixGraph[i][i + 1] = weight;
        matrixGraph[i + 1][i] = weight;
    }

    for (int i = 0; i < n; i++) {
        for (int j = i + 2; j < n; j++) {
            if ((rand() % 100) < density) {
                int weight = (rand() % 20) + 1;

                addEdge(listGraph, i, j, weight);
                matrixGraph[i][j] = weight;
                matrixGraph[j][i] = weight;
            }
        }
    }
}

void freeListGraph(Edge **graph, int n) {
    for (int i = 0; i < n; i++) {
        Edge *current = graph[i];

        while (current != NULL) {
            Edge *temp = current;
            current = current->next;
            free(temp);
        }
    }
}

int main() {
    int sizes[] = {10, 50, 100, 250, 500, 750, 1000};
    int numberOfSizes = 7;

    srand(42);

    FILE *file = fopen("output/benchmark.csv", "w");

    if (file == NULL) {
        printf("Could not create output/benchmark.csv\n");
        printf("Make sure the output folder exists.\n");
        return 1;
    }

    fprintf(file, "vertices,dijkstra_time,floyd_warshall_time\n");

    printf("Algorithm Performance Comparison\n");
    printf("--------------------------------\n");
    printf("Dijkstra implementation: Adjacency List + Min Heap\n");
    printf("Dijkstra Time Complexity: O((V + E) log V)\n");
    printf("Floyd-Warshall Time Complexity: O(V^3)\n\n");

    for (int s = 0; s < numberOfSizes; s++) {
        int n = sizes[s];

        Edge **listGraph = (Edge **)malloc(n * sizeof(Edge *));

        int **matrixGraph = (int **)malloc(n * sizeof(int *));
        for (int i = 0; i < n; i++) {
            matrixGraph[i] = (int *)malloc(n * sizeof(int));
        }

        generateGraph(listGraph, matrixGraph, n);

        clock_t start, end;

        start = clock();
        dijkstra(listGraph, n, 0);
        end = clock();

        double dijkstraTime = ((double)(end - start)) / CLOCKS_PER_SEC;

        start = clock();
        floydWarshall(matrixGraph, n);
        end = clock();

        double floydTime = ((double)(end - start)) / CLOCKS_PER_SEC;

        printf("Vertices: %d\n", n);
        printf("Dijkstra Time: %f seconds\n", dijkstraTime);
        printf("Floyd-Warshall Time: %f seconds\n\n", floydTime);

        fprintf(file, "%d,%f,%f\n", n, dijkstraTime, floydTime);

        freeListGraph(listGraph, n);
        free(listGraph);

        for (int i = 0; i < n; i++) {
            free(matrixGraph[i]);
        }

        free(matrixGraph);
    }

    fclose(file);

    printf("Benchmark saved to output/benchmark.csv\n");

    return 0;
}