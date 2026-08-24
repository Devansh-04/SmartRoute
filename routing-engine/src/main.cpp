#include <iostream>
#include <chrono>
#include <iomanip>
#include <vector>

#include "Graph.h"
#include "Algorithms.h"

using namespace std;


// =====================================================
// Print route coordinates as JSON
// =====================================================

void printRouteCoordinates(
    const vector<Node>& coordinates
) {

    cout << "[";

    for (
        int i = 0;
        i < static_cast<int>(coordinates.size());
        i++
    ) {

        if (i > 0) {
            cout << ",";
        }

        cout << "{";

        cout << "\"lat\":"
             << coordinates[i].lat
             << ",";

        cout << "\"lon\":"
             << coordinates[i].lon;

        cout << "}";
    }

    cout << "]";
}


int main(int argc, char* argv[]) {

    // =====================================================
    // Command-line input
    // =====================================================

    if (argc != 5) {

        cerr << "Usage: smartroute.exe "
             << "<source_lat> <source_lon> "
             << "<destination_lat> <destination_lon>"
             << endl;

        return 1;
    }


    double sourceLat = stod(argv[1]);
    double sourceLon = stod(argv[2]);

    double destinationLat = stod(argv[3]);
    double destinationLon = stod(argv[4]);


    // =====================================================
    // Load graph
    // =====================================================

    Graph graph;

    if (!graph.loadNodes(
        "C:/Users/devan/Desktop/Devansh_S/Web_Development/SmartRoute/data/nodes.csv"
    )) {
        return 1;
    }

    if (!graph.loadEdges(
        "C:/Users/devan/Desktop/Devansh_S/Web_Development/SmartRoute/data/edges.csv"
    )) {
        return 1;
    }


    // =====================================================
    // Find nearest graph nodes
    // =====================================================

    int source =
        graph.findNearestNode(
            sourceLat,
            sourceLon
        );

    int destination =
        graph.findNearestNode(
            destinationLat,
            destinationLon
        );


    if (source == -1 || destination == -1) {

        cerr << "Failed to find nearest graph node."
             << endl;

        return 1;
    }


    // =====================================================
    // DIJKSTRA
    // =====================================================

    auto start =
        chrono::high_resolution_clock::now();

    RouteResult dijkstraResult =
        dijkstra(
            graph,
            source,
            destination
        );

    auto end =
        chrono::high_resolution_clock::now();

    double dijkstraTime =
        chrono::duration<double, milli>(
            end - start
        ).count();


    // =====================================================
    // A*
    // =====================================================

    start =
        chrono::high_resolution_clock::now();

    RouteResult aStarResult =
        aStar(
            graph,
            source,
            destination
        );

    end =
        chrono::high_resolution_clock::now();

    double aStarTime =
        chrono::duration<double, milli>(
            end - start
        ).count();


    // =====================================================
    // A* FASTEST
    // =====================================================

    start =
        chrono::high_resolution_clock::now();

    RouteResult aStarFastestResult =
        aStarFastest(
            graph,
            source,
            destination
        );

    end =
        chrono::high_resolution_clock::now();

    double aStarFastestTime =
        chrono::duration<double, milli>(
            end - start
        ).count();


    // =====================================================
    // BFS
    // =====================================================

    start =
        chrono::high_resolution_clock::now();

    RouteResult bfsResult =
        bfs(
            graph,
            source,
            destination
        );

    end =
        chrono::high_resolution_clock::now();

    double bfsTime =
        chrono::duration<double, milli>(
            end - start
        ).count();


    // =====================================================
    // JSON OUTPUT
    // =====================================================

    cout << fixed << setprecision(10);

    cout << "{";


    // =====================================================
    // Source
    // =====================================================

    cout << "\"source\":{";

    cout << "\"lat\":"
         << sourceLat
         << ",";

    cout << "\"lon\":"
         << sourceLon;

    cout << "},";


    // =====================================================
    // Destination
    // =====================================================

    cout << "\"destination\":{";

    cout << "\"lat\":"
         << destinationLat
         << ",";

    cout << "\"lon\":"
         << destinationLon;

    cout << "},";


    // =====================================================
    // Nearest nodes
    // =====================================================

    cout << "\"nearest_nodes\":{";

    cout << "\"source\":"
         << source
         << ",";

    cout << "\"destination\":"
         << destination;

    cout << "},";


    // =====================================================
    // Dijkstra
    // =====================================================

    cout << "\"dijkstra\":{";

    cout << "\"distance_m\":"
         << dijkstraResult.distance
         << ",";

    cout << "\"path_nodes\":"
         << dijkstraResult.path.size()
         << ",";

    cout << "\"time_ms\":"
         << dijkstraTime;

    cout << "},";


    // =====================================================
    // A*
    // =====================================================

    cout << "\"a_star\":{";

    cout << "\"distance_m\":"
         << aStarResult.distance
         << ",";

    cout << "\"path_nodes\":"
         << aStarResult.path.size()
         << ",";

    cout << "\"time_ms\":"
         << aStarTime;

    cout << "},";


    // =====================================================
    // A* Fastest
    // =====================================================

    cout << "\"a_star_fastest\":{";

    cout << "\"travel_time_seconds\":"
         << aStarFastestResult.travelTime
         << ",";

    cout << "\"travel_time_minutes\":"
         << aStarFastestResult.travelTime / 60.0
         << ",";

    cout << "\"path_nodes\":"
         << aStarFastestResult.path.size()
         << ",";

    cout << "\"time_ms\":"
         << aStarFastestTime;

    cout << "},";


    // =====================================================
    // BFS
    // =====================================================

    cout << "\"bfs\":{";

    cout << "\"distance_m\":"
         << bfsResult.distance
         << ",";

    cout << "\"path_nodes\":"
         << bfsResult.path.size()
         << ",";

    cout << "\"time_ms\":"
         << bfsTime;

    cout << "},";


    // =====================================================
    // Dijkstra route
    // =====================================================

    cout << "\"dijkstra_route\":";

    printRouteCoordinates(
        dijkstraResult.coordinates
    );

    cout << ",";


    // =====================================================
    // A* route
    // =====================================================

    cout << "\"a_star_route\":";

    printRouteCoordinates(
        aStarResult.coordinates
    );

    cout << ",";


    // =====================================================
    // A* Fastest route
    // =====================================================

    cout << "\"a_star_fastest_route\":";

    printRouteCoordinates(
        aStarFastestResult.coordinates
    );

    cout << ",";


    // =====================================================
    // BFS route
    // =====================================================

    cout << "\"bfs_route\":";

    printRouteCoordinates(
        bfsResult.coordinates
    );


    // =====================================================
    // End JSON
    // =====================================================

    cout << "}";

    return 0;
}