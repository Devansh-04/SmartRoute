#include "Graph.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <cmath>
#include <limits>

using namespace std;

const double PI = 3.14159265358979323846;

double getDefaultSpeed(const string& roadType) {

    if (roadType == "motorway")
        return 80.0;

    if (roadType == "trunk")
        return 60.0;

    if (roadType == "primary")
        return 50.0;

    if (roadType == "secondary")
        return 40.0;

    if (roadType == "tertiary")
        return 35.0;

    if (roadType == "residential")
        return 25.0;

    if (roadType == "living_street")
        return 15.0;

    if (roadType == "service")
        return 15.0;

    if (roadType == "unclassified")
        return 25.0;

    return 20.0;
}


// =========================================================
// Haversine distance
// =========================================================

double Graph::calculateDistance(
    double lat1,
    double lon1,
    double lat2,
    double lon2
) const {

    const double R = 6371000.0;

    double phi1 = lat1 * PI / 180.0;
    double phi2 = lat2 * PI / 180.0;

    double dPhi =
        (lat2 - lat1) * PI / 180.0;

    double dLambda =
        (lon2 - lon1) * PI / 180.0;

    double a =
        sin(dPhi / 2.0) *
        sin(dPhi / 2.0) +

        cos(phi1) *
        cos(phi2) *
        sin(dLambda / 2.0) *
        sin(dLambda / 2.0);

    return 2.0 * R *
        atan2(
            sqrt(a),
            sqrt(1.0 - a)
        );
}


// =========================================================
// Load Nodes
// =========================================================

bool Graph::loadNodes(const string& filename) {

    ifstream file(filename);

    if (!file.is_open()) {

        cerr << "Failed to open nodes file: "
             << filename
             << endl;

        return false;
    }

    string line;

    // Skip header
    getline(file, line);

    while (getline(file, line)) {

        if (line.empty())
            continue;

        stringstream ss(line);

        string idStr;
        string latStr;
        string lonStr;

        getline(ss, idStr, ',');
        getline(ss, latStr, ',');
        getline(ss, lonStr, ',');

        Node node;

        node.id = stoi(idStr);
        node.lat = stod(latStr);
        node.lon = stod(lonStr);

        nodes.push_back(node);
    }

    adjacency.resize(nodes.size());

    cerr << "Loaded "
         << nodes.size()
         << " nodes."
         << endl;

    return true;
}


// =========================================================
// Load Edges
// =========================================================

bool Graph::loadEdges(const string& filename) {

    ifstream file(filename);

    if (!file.is_open()) {

        cerr << "Failed to open edges file: "
             << filename
             << endl;

        return false;
    }

    string line;

    // Skip header
    getline(file, line);

    while (getline(file, line)) {

        if (line.empty())
            continue;

        stringstream ss(line);

        string fromStr;
        string toStr;
        string distanceStr;
        string roadType;
        string name;

        getline(ss, fromStr, ',');
        getline(ss, toStr, ',');
        getline(ss, distanceStr, ',');
        getline(ss, roadType, ',');
        getline(ss, name);

        Edge edge;

        edge.to = stoi(toStr);
        edge.distance = stod(distanceStr);

        edge.roadType = roadType;
        edge.name = name;

        edge.speed = getDefaultSpeed(
            roadType
        );

        edge.travelTime =
            (edge.distance / 1000.0)
            / edge.speed
            * 3600.0;

    int from = stoi(fromStr);

        if (
            from >= 0 &&
            from < static_cast<int>(adjacency.size())
        ) {

            adjacency[from].push_back(edge);
        }
    }

    cerr << "Loaded edges."
         << endl;

    return true;
}


// =========================================================
// Get Node
// =========================================================

const Node& Graph::getNode(int id) const {

    return nodes[id];
}


// =========================================================
// Get Neighbors
// =========================================================

const vector<Edge>& Graph::getNeighbors(int id) const {

    return adjacency[id];
}


// =========================================================
// Node Count
// =========================================================

int Graph::nodeCount() const {

    return static_cast<int>(nodes.size());
}


// =========================================================
// Find Nearest Node
// =========================================================

int Graph::findNearestNode(
    double lat,
    double lon
) const {

    double bestDistance =
        numeric_limits<double>::infinity();

    int bestNode = -1;

    for (const Node& node : nodes) {

        double distance =
            calculateDistance(
                lat,
                lon,
                node.lat,
                node.lon
            );

        if (distance < bestDistance) {

            bestDistance = distance;
            bestNode = node.id;
        }
    }

    return bestNode;
}