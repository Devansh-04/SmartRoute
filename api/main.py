from fastapi import FastAPI
from .schemas import RouteRequest
from .database import get_connection
from fastapi.middleware.cors import CORSMiddleware
from pathlib import Path
import subprocess
import json
from math import radians, sin, cos, sqrt, atan2


app = FastAPI(
    title="SmartRoute API",
    description="Guwahati SmartRoute navigation backend",
    version="1.0.0"
)


app.add_middleware(
    CORSMiddleware,
    allow_origins=[
        "http://localhost:5173",
        "http://127.0.0.1:5173",
        "https://frontend-liard-xi-59.vercel.app",
        "https://frontend-git-main-devansh-04s-projects.vercel.app",
    ],
    allow_origin_regex=r"https://frontend-[a-z0-9]+-devansh-04s-projects\.vercel\.app",
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)


# =====================================================
# PROJECT PATHS
# =====================================================

BASE_DIR = Path(__file__).resolve().parent.parent

ENGINE_NAME = "smartroute.exe" if __import__("platform").system() == "Windows" else "smartroute"

ENGINE_PATH = (
    BASE_DIR
    / "routing-engine"
    / "build"
    / ENGINE_NAME
)

DATA_PATH = BASE_DIR / "data"


# =====================================================
# ROOT
# =====================================================

@app.get("/")
def root():
    return {
        "message": "SmartRoute API is running"
    }


# =====================================================
# DATABASE TEST
# =====================================================

@app.get("/db-test")
def db_test():

    conn = get_connection()
    cursor = conn.cursor()

    cursor.execute("SELECT current_database();")

    database_name = cursor.fetchone()[0]

    cursor.close()
    conn.close()

    return {
        "status": "connected",
        "database": database_name
    }


# =====================================================
# ROUTE DISTANCE
# =====================================================

def calculate_route_distance(route):
    """
    Calculate total route distance from a list of
    {lat, lon} coordinates using the Haversine formula.
    """

    if not route or len(route) < 2:
        return 0.0

    R = 6371000
    total_distance = 0.0

    for i in range(len(route) - 1):

        lat1 = radians(route[i]["lat"])
        lon1 = radians(route[i]["lon"])

        lat2 = radians(route[i + 1]["lat"])
        lon2 = radians(route[i + 1]["lon"])

        dlat = lat2 - lat1
        dlon = lon2 - lon1

        a = (
            sin(dlat / 2) ** 2
            + cos(lat1)
            * cos(lat2)
            * sin(dlon / 2) ** 2
        )

        c = 2 * atan2(sqrt(a), sqrt(1 - a))

        total_distance += R * c

    return total_distance


# =====================================================
# ROUTING
# =====================================================

@app.post("/route")
def calculate_route(request: RouteRequest):

    try:

        route_type = request.route_type.lower()

        allowed_routes = {
            "astar",
            "dijkstra",
            "fastest",
            "bfs"
        }

        if route_type not in allowed_routes:
            return {
                "status": "error",
                "message": "Invalid route_type",
                "allowed_values": [
                    "astar",
                    "dijkstra",
                    "fastest",
                    "bfs"
                ]
            }


        # =================================================
        # RUN C++ ROUTING ENGINE
        # =================================================

        result = subprocess.run(
            [
                str(ENGINE_PATH),
                str(request.source_lat),
                str(request.source_lon),
                str(request.destination_lat),
                str(request.destination_lon),
                str(DATA_PATH)
            ],
            capture_output=True,
            text=True,
            timeout=30
        )


        # =================================================
        # CHECK ENGINE STATUS
        # =================================================

        if result.returncode != 0:

            return {
                "status": "error",
                "message": "Routing engine failed",
                "error": result.stderr
            }

        # =================================================
        # PARSE C++ JSON
        # =================================================

        routing_result = json.loads(result.stdout)
        if routing_result.get("error") == "no_route":
            return {
                "status": "error",
                "message": "No drivable route present between these locations."
            }


        # =================================================
        # SELECT ROUTE
        # =================================================

        if route_type == "astar":

            selected_result = routing_result["a_star"]
            route_coordinates = routing_result["a_star_route"]


        elif route_type == "dijkstra":

            selected_result = routing_result["dijkstra"]
            route_coordinates = routing_result["dijkstra_route"]


        elif route_type == "fastest":

            selected_result = routing_result["a_star_fastest"]
            route_coordinates = routing_result["a_star_fastest_route"]

            selected_result["distance_m"] = (
                calculate_route_distance(route_coordinates)
            )


        else:

            selected_result = routing_result["bfs"]
            route_coordinates = routing_result["bfs_route"]


        # =================================================
        # API RESPONSE
        # =================================================

        response = {

            "status": "success",

            "route_type": route_type,

            "source": routing_result["source"],

            "destination": routing_result["destination"],

            "nearest_nodes": routing_result["nearest_nodes"],

            "routing": selected_result,

            "route": route_coordinates
        }


        return response


    except json.JSONDecodeError:

        return {
            "status": "error",
            "message": "Routing engine returned invalid JSON",
            "raw_output": result.stdout
        }


    except subprocess.TimeoutExpired:

        return {
            "status": "error",
            "message": "Routing engine timed out"
        }


    except Exception as e:

        return {
            "status": "error",
            "message": str(e)
        }


# =====================================================
# NEAREST NODE
# =====================================================

@app.get("/nearest-node")
def nearest_node(lat: float, lon: float):

    conn = get_connection()
    cursor = conn.cursor()

    query = """
        SELECT
            id,
            ST_X(geom) AS lon,
            ST_Y(geom) AS lat,

            ST_Distance(
                geom::geography,
                ST_SetSRID(
                    ST_MakePoint(%s, %s),
                    4326
                )::geography
            ) AS distance_m

        FROM nodes

        ORDER BY geom <-> ST_SetSRID(
            ST_MakePoint(%s, %s),
            4326
        )

        LIMIT 1;
    """

    cursor.execute(
        query,
        (lon, lat, lon, lat)
    )

    result = cursor.fetchone()

    cursor.close()
    conn.close()


    if result is None:

        return {
            "error": "No nodes found"
        }


    node_id, node_lon, node_lat, distance_m = result

    return {
        "node_id": node_id,
        "node_lat": node_lat,
        "node_lon": node_lon,
        "distance_m": distance_m
    }