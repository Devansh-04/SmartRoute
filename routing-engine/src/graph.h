#pragma once

#include <string>
#include <vector>

using namespace std;

struct Edge {
    int to;
    double distance;
    double speed;
    double travelTime;
    string roadType;
    string name;
};

struct Node {
    int id;
    double lat;
    double lon;
};

class Graph {
private:
    vector<Node> nodes;
    vector<vector<Edge>> adjacency;

public:
    bool loadNodes(const string& filename);
    bool loadEdges(const string& filename);

    const Node& getNode(int id) const;
    const vector<Edge>& getNeighbors(int id) const;

    int nodeCount() const;

    int findNearestNode(double lat, double lon) const;

    double calculateDistance(
    double lat1,
    double lon1,
    double lat2,
    double lon2
) const;
};

