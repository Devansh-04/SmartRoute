#include "Algorithms.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <queue>
#include <unordered_map>

using namespace std;

const double PI = 3.14159265358979323846;

static double haversine(
    double lat1,
    double lon1,
    double lat2,
    double lon2
) {

    constexpr double R = 6371000.0;

    double phi1 = lat1 * PI / 180.0;
    double phi2 = lat2 * PI / 180.0;
    double dPhi =
    (lat2 - lat1) * PI / 180.0;
    double dLambda =
    (lon2 - lon1) * PI / 180.0;

    double a =
        sin(dPhi / 2) * sin(dPhi / 2) +
        cos(phi1) *
        cos(phi2) *
        sin(dLambda / 2) *
        sin(dLambda / 2);

    return 2 * R *
        atan2(sqrt(a), sqrt(1 - a));
}


static vector<int> reconstructPath(
    const vector<int>& parent,
    int source,
    int destination
) {

    vector<int> path;

    int current = destination;

    while (current != -1) {

        path.push_back(current);

        if (current == source)
            break;

        current = parent[current];
    }

    if (path.back() != source)
        return {};

    reverse(path.begin(), path.end());

    return path;
}
vector<Node> getRouteCoordinates(
    const Graph& graph,
    const vector<int>& path
) {

    vector<Node> coordinates;

    for (int nodeId : path) {
        coordinates.push_back(
            graph.getNode(nodeId)
        );
    }

    return coordinates;
}


// ---------------------------------------------------------
// BFS
// ---------------------------------------------------------

RouteResult bfs(
    const Graph& graph,
    int source,
    int destination
) {

    int n = graph.nodeCount();

    vector<bool> visited(n, false);
    vector<int> parent(n, -1);

    queue<int> q;

    q.push(source);
    visited[source] = true;

    while (!q.empty()) {

        int current = q.front();
        q.pop();

        if (current == destination)
            break;

        for (const Edge& edge :
             graph.getNeighbors(current)) {

            int next = edge.to;

            if (!visited[next]) {

                visited[next] = true;

                parent[next] = current;

                q.push(next);
            }
        }
    }

    vector<int> path =
        reconstructPath(
            parent,
            source,
            destination
        );

    double distance = 0.0;

    for (size_t i = 0; i + 1 < path.size(); i++) {

        int u = path[i];
        int v = path[i + 1];

        for (const Edge& edge :
             graph.getNeighbors(u)) {

            if (edge.to == v) {

                distance += edge.distance;
                break;
            }
        }
    }

    return {
    distance,
    0.0,
    path,
    getRouteCoordinates(graph, path)
};
}


// ---------------------------------------------------------
// DIJKSTRA
// ---------------------------------------------------------

RouteResult dijkstra(
    const Graph& graph,
    int source,
    int destination
) {

    int n = graph.nodeCount();

    const double INF =
        numeric_limits<double>::infinity();

    vector<double> dist(n, INF);
    vector<int> parent(n, -1);

    priority_queue<
        pair<double, int>,
        vector<pair<double, int>>,
        greater<pair<double, int>>
    > pq;

    dist[source] = 0.0;

    pq.push({0.0, source});

    while (!pq.empty()) {

        auto [currentDistance, current] =
            pq.top();

        pq.pop();

        if (currentDistance > dist[current])
            continue;

        if (current == destination)
            break;

        for (const Edge& edge :
             graph.getNeighbors(current)) {

            int next = edge.to;

            double newDistance =
                currentDistance + edge.distance;

            if (newDistance < dist[next]) {

                dist[next] = newDistance;

                parent[next] = current;

                pq.push({
                    newDistance,
                    next
                });
            }
        }
    }

    vector<int> path =
        reconstructPath(
            parent,
            source,
            destination
        );

    return {
    dist[destination],
    0.0,
    path,
    getRouteCoordinates(graph, path)
};
}


// ---------------------------------------------------------
// A*
// ---------------------------------------------------------

RouteResult aStar(
    const Graph& graph,
    int source,
    int destination
) {

    int n = graph.nodeCount();

    const double INF =
        numeric_limits<double>::infinity();

    vector<double> gScore(n, INF);

    vector<int> parent(n, -1);

    priority_queue<
        pair<double, int>,
        vector<pair<double, int>>,
        greater<pair<double, int>>
    > pq;

    const Node& target =
        graph.getNode(destination);

    gScore[source] = 0.0;

    double heuristic =
        haversine(
            graph.getNode(source).lat,
            graph.getNode(source).lon,
            target.lat,
            target.lon
        );

    pq.push({
        heuristic,
        source
    });

    while (!pq.empty()) {

        auto [fScore, current] =
            pq.top();

        pq.pop();

        if (current == destination)
            break;

        for (const Edge& edge :
             graph.getNeighbors(current)) {

            int next = edge.to;

            double tentativeG =
                gScore[current] +
                edge.distance;

            if (tentativeG < gScore[next]) {

                gScore[next] =
                    tentativeG;

                parent[next] =
                    current;

                double h =
                    haversine(
                        graph.getNode(next).lat,
                        graph.getNode(next).lon,
                        target.lat,
                        target.lon
                    );

                double f =
                    tentativeG + h;

                pq.push({
                    f,
                    next
                });
            }
        }
    }

    vector<int> path =
        reconstructPath(
            parent,
            source,
            destination
        );

    return {
    gScore[destination],
    0.0,
    path,
    getRouteCoordinates(graph, path)
};
}

// ---------------------------------------------------------
// A* Fastest
// ---------------------------------------------------------

RouteResult aStarFastest(
    const Graph& graph,
    int source,
    int destination
) {

    const double INF =
        numeric_limits<double>::infinity();

    int n = graph.nodeCount();

    vector<double> gScore(n, INF);

    vector<int> parent(n, -1);

    priority_queue<
        pair<double, int>,
        vector<pair<double, int>>,
        greater<pair<double, int>>
    > openSet;

    gScore[source] = 0.0;

    auto heuristic =
        [&](int node) {

            const Node& current =
                graph.getNode(node);

            const Node& goal =
                graph.getNode(destination);

            double distance =
                graph.calculateDistance(
                    current.lat,
                    current.lon,
                    goal.lat,
                    goal.lon
                );

            const double maxSpeed = 80.0;

            return
                (distance / 1000.0)
                / maxSpeed
                * 3600.0;
        };

    openSet.push({
        heuristic(source),
        source
    });

    while (!openSet.empty()) {

        auto [currentEstimate, current] =
            openSet.top();

        openSet.pop();

        if (current == destination)
            break;

        for (const Edge& edge :
             graph.getNeighbors(current)) {

            double newTime =
                gScore[current]
                + edge.travelTime;

            if (newTime < gScore[edge.to]) {

                gScore[edge.to] = newTime;

                parent[edge.to] = current;

                double fScore =
                    newTime
                    + heuristic(edge.to);

                openSet.push({
                    fScore,
                    edge.to
                });
            }
        }
    }

    if (gScore[destination] == INF) {

        return {
            INF,
            {},
            {}
        };
    }

    vector<int> path;

    int current = destination;

    while (current != -1) {

        path.push_back(current);

        current = parent[current];
    }

    reverse(
        path.begin(),
        path.end()
    );

    vector<Node> coordinates =
        getRouteCoordinates(
            graph,
            path
        );

    return {
        0.0,
        gScore[destination],
        path,
        coordinates
    };
}