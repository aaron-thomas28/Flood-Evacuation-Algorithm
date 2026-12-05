#include <stdio.h>

#define MAX 10
#define INF 99999

void dijkstra(int graph[MAX][MAX], int n, int source, int destination, char *locations[]);
void floydWarshall(int graph[MAX][MAX], int n);

int main() {
    int n = 9;

    char *locations[MAX] = {"A", "B", "C", "D", "E", "F", "G", "S1", "S2"};

    int graph[MAX][MAX] = {
        {0,   4,   2,   INF, INF, INF, INF, INF, INF},
        {4,   0,   1,   INF, 5,   INF, INF, INF, INF},
        {2,   1,   0,   3,   INF, INF, 4,   INF, INF},
        {INF, INF, 3,   0,   INF, INF, 2,   4,   6},
        {INF, 5,   INF, INF, 0,   INF, INF, 2,   INF},
        {INF, INF, INF, INF, INF, 0,   3,   INF, INF},
        {INF, INF, 4,   2,   INF, 3,   0,   INF, 5},
        {INF, INF, INF, 4,   2,   INF, INF, 0,   INF},
        {INF, INF, INF, 6,   INF, INF, 5,   INF, 0}
    };

    int choice;
    int source, destination;

    printf("Flood Evacuation Route Planning System\n");
    printf("--------------------------------------\n");

    printf("\nLocations:\n");
    for (int i = 0; i < n; i++) {
        printf("%d. %s\n", i, locations[i]);
    }

    printf("\nMenu:\n");
    printf("1. Run Dijkstra Algorithm\n");
    printf("2. Run Floyd-Warshall Algorithm\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("\nEnter source index: ");
        scanf("%d", &source);

        printf("Enter destination index: ");
        scanf("%d", &destination);

        printf("\nRunning Dijkstra from %s to %s...\n",
               locations[source], locations[destination]);

        dijkstra(graph, n, source, destination, locations);
    } else if (choice == 2) {
        printf("\nRunning Floyd-Warshall Algorithm...\n");
        floydWarshall(graph, n);
    } else {
        printf("Invalid choice.\n");
    }

    return 0;
}