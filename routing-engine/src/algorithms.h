#pragma once

#include "Graph.h"
#include <vector>
using namespace std;

struct RouteResult {
    double distance;
    double travelTime;
    vector<int> path;
    vector<Node> coordinates;
};

RouteResult bfs(
    const Graph& graph,
    int source,
    int destination
);

RouteResult dijkstra(
    const Graph& graph,
    int source,
    int destination
);

RouteResult aStar(
    const Graph& graph,
    int source,
    int destination
);

RouteResult aStarFastest(
    const Graph& graph,
    int source,
    int destination
);