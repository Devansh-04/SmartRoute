import json
import math
import csv
from collections import defaultdict

INPUT_FILE = "data/roads.geojson"
NODES_FILE = "data/nodes.csv"
EDGES_FILE = "data/edges.csv"


# Vehicle-accessible road types
ALLOWED_HIGHWAYS = {
    "motorway",
    "trunk",
    "primary",
    "secondary",
    "tertiary",
    "unclassified",
    "residential",
    "living_street",
    "service",
    "road",
    "motorway_link",
    "trunk_link",
    "primary_link",
    "secondary_link",
    "tertiary_link",
}


def haversine(lat1, lon1, lat2, lon2):
    """
    Calculate distance between two latitude/longitude points.
    Returns distance in meters.
    """

    R = 6371000

    phi1 = math.radians(lat1)
    phi2 = math.radians(lat2)

    dphi = math.radians(lat2 - lat1)
    dlambda = math.radians(lon2 - lon1)

    a = (
        math.sin(dphi / 2) ** 2
        + math.cos(phi1)
        * math.cos(phi2)
        * math.sin(dlambda / 2) ** 2
    )

    return 2 * R * math.atan2(math.sqrt(a), math.sqrt(1 - a))


def get_node_id(coord, node_map, nodes):
    """
    Convert a coordinate into a unique graph node.

    Coordinates are rounded slightly so that tiny floating-point
    differences don't create duplicate nodes.
    """

    lon, lat = coord

    key = (round(lat, 7), round(lon, 7))

    if key not in node_map:
        node_id = len(nodes)

        node_map[key] = node_id

        nodes.append({
            "id": node_id,
            "lat": lat,
            "lon": lon
        })

    return node_map[key]


print("Loading GeoJSON...")

with open(INPUT_FILE, "r", encoding="utf-8") as f:
    data = json.load(f)

print(f"Total features: {len(data['features'])}")

node_map = {}
nodes = []
edges = []

road_count = 0

for feature in data["features"]:

    geometry = feature.get("geometry")
    properties = feature.get("properties", {})

    if not geometry:
        continue

    if geometry["type"] != "LineString":
        continue

    highway = properties.get("highway")

    if highway not in ALLOWED_HIGHWAYS:
        continue

    coordinates = geometry["coordinates"]

    if len(coordinates) < 2:
        continue

    road_count += 1

    # Convert every coordinate into a graph node
    road_nodes = []

    for coord in coordinates:
        node_id = get_node_id(coord, node_map, nodes)
        road_nodes.append(node_id)

    # Connect consecutive nodes
    for i in range(len(road_nodes) - 1):

        u = road_nodes[i]
        v = road_nodes[i + 1]

        lat1 = nodes[u]["lat"]
        lon1 = nodes[u]["lon"]

        lat2 = nodes[v]["lat"]
        lon2 = nodes[v]["lon"]

        distance = haversine(
            lat1,
            lon1,
            lat2,
            lon2
        )

        if distance <= 0:
            continue

        # Determine one-way status
        oneway = str(properties.get("oneway", "")).lower()

        # Forward edge
        edges.append({
            "from": u,
            "to": v,
            "distance": distance,
            "road_type": highway,
            "name": properties.get("name", "")
        })

        # Reverse edge unless road is one-way
        if oneway not in {"yes", "1", "true"}:
            edges.append({
                "from": v,
                "to": u,
                "distance": distance,
                "road_type": highway,
                "name": properties.get("name", "")
            })


print()
print("Graph extraction complete")
print("-------------------------")
print(f"Roads processed : {road_count}")
print(f"Nodes           : {len(nodes)}")
print(f"Edges           : {len(edges)}")


# Write nodes
with open(NODES_FILE, "w", newline="", encoding="utf-8") as f:

    writer = csv.writer(f)

    writer.writerow([
        "id",
        "lat",
        "lon"
    ])

    for node in nodes:

        writer.writerow([
            node["id"],
            node["lat"],
            node["lon"]
        ])


# Write edges
with open(EDGES_FILE, "w", newline="", encoding="utf-8") as f:

    writer = csv.writer(f)

    writer.writerow([
        "from",
        "to",
        "distance",
        "road_type",
        "name"
    ])

    for edge in edges:

        writer.writerow([
            edge["from"],
            edge["to"],
            edge["distance"],
            edge["road_type"],
            edge["name"]
        ])


print()
print("Generated:")
print(f"  {NODES_FILE}")
print(f"  {EDGES_FILE}")