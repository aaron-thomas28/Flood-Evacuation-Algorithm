import heapq

def dijkstra(graph, source, destination, blocked_roads):
    distances = {}
    previous = {}

    for node in graph:
        distances[node] = float("inf")
        previous[node] = None

    distances[source] = 0

    priority_queue = [(0, source)]
    visited = set()

    print("\nStarting Dijkstra's Algorithm")
    print("--------------------------------")
    print(f"Source: {source}")
    print(f"Destination: {destination}\n")

    while priority_queue:
        current_distance, current_node = heapq.heappop(priority_queue)

        if current_node in visited:
            continue

        visited.add(current_node)

        print(f"Visiting node: {current_node}")
        print(f"Current shortest distance: {current_distance}")

        if current_node == destination:
            print("\nDestination reached.")
            break

        for neighbor, weight in graph[current_node]:
            road = tuple(sorted((current_node, neighbor)))

            if road in blocked_roads:
                print(f"  Road {current_node} -> {neighbor} is blocked. Skipping.")
                continue

            new_distance = current_distance + weight

            print(f"  Checking road {current_node} -> {neighbor} with weight {weight}")

            if new_distance < distances[neighbor]:
                distances[neighbor] = new_distance
                previous[neighbor] = current_node
                heapq.heappush(priority_queue, (new_distance, neighbor))

                print(f"  Updated distance of {neighbor} to {new_distance}")
            else:
                print(f"  No update needed for {neighbor}")

        print()

    path = []
    current = destination

    while current is not None:
        path.append(current)
        current = previous[current]

    path.reverse()

    if distances[destination] == float("inf"):
        return None, float("inf")

    return path, distances[destination]


graph = {
    "A": [("B", 4), ("C", 2), ("F", 7)],
    "B": [("A", 4), ("C", 1), ("E", 5), ("D", 6)],
    "C": [("A", 2), ("B", 1), ("D", 3), ("G", 4)],
    "D": [("B", 6), ("C", 3), ("G", 2), ("S1", 4), ("S2", 6)],
    "E": [("B", 5), ("S1", 2)],
    "F": [("A", 7), ("G", 3)],
    "G": [("C", 4), ("D", 2), ("F", 3), ("S2", 5)],
    "S1": [("D", 4), ("E", 2)],
    "S2": [("D", 6), ("G", 5)]
}

blocked_roads = {
    tuple(sorted(("A", "F"))),
    tuple(sorted(("B", "D")))
}

source = "A"
destination = "S1"

path, cost = dijkstra(graph, source, destination, blocked_roads)

print("\nFinal Result")
print("--------------------------------")

if path is None:
    print("No available evacuation route found.")
else:
    print("Shortest evacuation path:", " -> ".join(path))
    print("Total evacuation cost:", cost)