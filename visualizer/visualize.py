import csv
import matplotlib.pyplot as plt
import networkx as nx

def read_result_file(filename):
    result = {}

    with open(filename, "r") as file:
        for line in file:
            key, value = line.strip().split("=")
            result[key] = value

    path = result["path"].split(",")
    cost = int(result["cost"])

    return path, cost

def read_benchmark_file(filename):
    input_sizes = []
    dijkstra_times = []
    floyd_times = []

    with open(filename, "r") as file:
        reader = csv.DictReader(file)

        for row in reader:
            input_sizes.append(int(row["vertices"]))
            dijkstra_times.append(float(row["dijkstra_time"]))
            floyd_times.append(float(row["floyd_warshall_time"]))

    return input_sizes, dijkstra_times, floyd_times

def show_evacuation_graph():
    graph_edges = [
        ("A", "B", 4),
        ("A", "C", 2),
        ("A", "F", 7),
        ("B", "C", 1),
        ("B", "D", 6),
        ("B", "E", 5),
        ("C", "D", 3),
        ("C", "G", 4),
        ("D", "G", 2),
        ("D", "S1", 4),
        ("D", "S2", 6),
        ("E", "S1", 2),
        ("F", "G", 3),
        ("G", "S2", 5)
    ]

    blocked_roads = [
        ("A", "F"),
        ("B", "D")
    ]

    shortest_path, total_cost = read_result_file("output/result.txt")

    affected_areas = ["A", "F"]
    shelters = ["S1", "S2"]

    positions = {
        "A": (0, 3),
        "B": (2, 4),
        "C": (2, 2.5),
        "D": (4, 2.5),
        "E": (4, 4),
        "F": (0, 1),
        "G": (2.5, 1),
        "S1": (6, 3),
        "S2": (6, 1)
    }

    G = nx.Graph()

    for u, v, weight in graph_edges:
        G.add_edge(u, v, weight=weight)

    plt.figure(figsize=(12, 7))
    plt.title("Flood Evacuation Route Planning", fontsize=18, fontweight="bold")

    normal_nodes = [
        node for node in G.nodes()
        if node not in affected_areas and node not in shelters
    ]

    nx.draw_networkx_nodes(
        G,
        positions,
        nodelist=normal_nodes,
        node_color="#8DB6E8",
        node_size=1300,
        edgecolors="black"
    )

    nx.draw_networkx_nodes(
        G,
        positions,
        nodelist=affected_areas,
        node_color="#FF9F1C",
        node_size=1500,
        edgecolors="black"
    )

    nx.draw_networkx_nodes(
        G,
        positions,
        nodelist=shelters,
        node_color="#2ECC71",
        node_size=1500,
        edgecolors="black"
    )

    accessible_edges = []
    blocked_edges = []

    for u, v, weight in graph_edges:
        if (u, v) in blocked_roads or (v, u) in blocked_roads:
            blocked_edges.append((u, v))
        else:
            accessible_edges.append((u, v))

    nx.draw_networkx_edges(
        G,
        positions,
        edgelist=accessible_edges,
        edge_color="black",
        width=2
    )

    nx.draw_networkx_edges(
        G,
        positions,
        edgelist=blocked_edges,
        edge_color="red",
        width=3,
        style="dashed"
    )

    path_edges = []

    for i in range(len(shortest_path) - 1):
        path_edges.append((shortest_path[i], shortest_path[i + 1]))

    nx.draw_networkx_edges(
        G,
        positions,
        edgelist=path_edges,
        edge_color="#00C853",
        width=7
    )

    nx.draw_networkx_labels(
        G,
        positions,
        font_size=13,
        font_weight="bold"
    )

    edge_labels = {}

    for u, v, weight in graph_edges:
        edge_labels[(u, v)] = weight

    nx.draw_networkx_edge_labels(
        G,
        positions,
        edge_labels=edge_labels,
        font_size=11,
        font_color="darkblue"
    )

    legend_text = (
        "Orange: Flood affected area\n"
        "Green: Shelter / safe zone\n"
        "Red dashed road: Blocked road\n"
        "Thick green road: Shortest evacuation path"
    )

    plt.text(
        -0.6,
        -0.1,
        legend_text,
        fontsize=11,
        bbox=dict(facecolor="white", edgecolor="black", boxstyle="round,pad=0.5")
    )

    result_text = f"Shortest Path: {' -> '.join(shortest_path)}\nTotal Cost: {total_cost}"

    plt.text(
        3.3,
        -0.1,
        result_text,
        fontsize=12,
        fontweight="bold",
        bbox=dict(facecolor="#E8F5E9", edgecolor="#00C853", boxstyle="round,pad=0.5")
    )

    plt.axis("off")
    plt.tight_layout()
    plt.show()

def show_benchmark_graph():
    input_sizes, dijkstra_times, floyd_times = read_benchmark_file("output/benchmark.csv")

    plt.figure(figsize=(10, 6))

    plt.plot(
        input_sizes,
        dijkstra_times,
        marker="o",
        linewidth=3,
        color="#00A86B",
        label="Dijkstra Algorithm"
    )

    plt.plot(
        input_sizes,
        floyd_times,
        marker="o",
        linewidth=3,
        color="#D62828",
        label="Floyd-Warshall Algorithm"
    )

    plt.title("Algorithm Performance Comparison", fontsize=16, fontweight="bold")
    plt.xlabel("Input Size - Number of Vertices")
    plt.ylabel("Execution Time - Seconds")

    plt.grid(True, linestyle="--", alpha=0.6)
    plt.legend()
    plt.tight_layout()
    plt.show()

show_evacuation_graph()
show_benchmark_graph()