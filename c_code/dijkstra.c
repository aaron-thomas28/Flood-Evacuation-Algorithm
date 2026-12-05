#include <stdio.h>

#define MAX 10
#define INF 99999

int findMinDistance(int distance[], int visited[], int n) {
    int min = INF;
    int minIndex = -1;

    for (int i = 0; i < n; i++) {
        if (!visited[i] && distance[i] < min) {
            min = distance[i];
            minIndex = i;
        }
    }

    return minIndex;
}

void printPath(int previous[], int vertex, char *locations[]) {
    if (previous[vertex] == -1) {
        printf("%s", locations[vertex]);
        return;
    }

    printPath(previous, previous[vertex], locations);
    printf(" -> %s", locations[vertex]);
}

void savePathToFile(FILE *file, int previous[], int vertex, char *locations[]) {
    if (previous[vertex] == -1) {
        fprintf(file, "%s", locations[vertex]);
        return;
    }

    savePathToFile(file, previous, previous[vertex], locations);
    fprintf(file, ",%s", locations[vertex]);
}

void dijkstra(int graph[MAX][MAX], int n, int source, int destination, char *locations[]) {
    int distance[MAX];
    int visited[MAX];
    int previous[MAX];

    for (int i = 0; i < n; i++) {
        distance[i] = INF;
        visited[i] = 0;
        previous[i] = -1;
    }

    distance[source] = 0;

    for (int count = 0; count < n - 1; count++) {
        int current = findMinDistance(distance, visited, n);

        if (current == -1) {
            break;
        }

        visited[current] = 1;

        for (int neighbor = 0; neighbor < n; neighbor++) {
            if (!visited[neighbor] &&
                graph[current][neighbor] != INF &&
                graph[current][neighbor] != 0 &&
                distance[current] + graph[current][neighbor] < distance[neighbor]) {

                distance[neighbor] = distance[current] + graph[current][neighbor];
                previous[neighbor] = current;
            }
        }
    }

    if (distance[destination] == INF) {
        printf("\nNo evacuation path found.\n");
        return;
    }

    printf("\nShortest evacuation cost: %d\n", distance[destination]);
    printf("Shortest evacuation path: ");
    printPath(previous, destination, locations);
    printf("\n");

    FILE *file = fopen("output/result.txt", "w");

    if (file == NULL) {
        printf("\nCould not write to output/result.txt\n");
        printf("Make sure the output folder exists.\n");
        return;
    }

    fprintf(file, "algorithm=Dijkstra\n");
    fprintf(file, "source=%s\n", locations[source]);
    fprintf(file, "destination=%s\n", locations[destination]);
    fprintf(file, "cost=%d\n", distance[destination]);
    fprintf(file, "path=");

    savePathToFile(file, previous, destination, locations);

    fprintf(file, "\n");
    fclose(file);

    printf("\nResult saved to output/result.txt\n");
}   