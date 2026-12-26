# SmartRoute 

### A High-Performance Route Navigation System for Guwahati

SmartRoute is a full-stack route navigation system that combines a **C++ graph-based routing engine**, **FastAPI backend**, **PostgreSQL/PostGIS**, and a **React frontend** to calculate and visualize routes across the Guwahati road network.

The core routing engine implements and compares **Dijkstra's algorithm, A*, and BFS** on a large real-world road network extracted from OpenStreetMap data.

---

## Features

*  Interactive route search and map visualization
*  Location-based source and destination selection
*  High-performance C++ routing engine
*  Multiple graph traversal algorithms:

  * Dijkstra's Algorithm
  * A* Search
  * Breadth-First Search (BFS)
*  Shortest-path route calculation
* ⏱ Distance and estimated travel-time calculation
*  PostgreSQL/PostGIS integration
*  FastAPI REST API
*  React-based frontend
*  CMake-based C++ build system
*  Real-world OpenStreetMap road network

---

##  System Architecture

```text
                         ┌─────────────────────┐
                         │   React Frontend    │
                         │                     │
                         │ Location Search     │
                         │ Interactive Map     │       
                         └──────────┬──────────┘       
                                    │                  
                                    │ HTTP / REST
                                    ▼
                         ┌─────────────────────┐
                         │   FastAPI Backend   │
                         │                     │
                         │ Request Validation  │
                         │ Routing API         │
                         │ Database Access     │
                         └──────────┬──────────┘
                                    │
                    ┌───────────────┴───────────────┐
                    │                               │
                    ▼                               ▼
          ┌──────────────────┐            ┌──────────────────┐
          │ PostgreSQL /     │            │ C++ Routing      │
          │ PostGIS          │            │ Engine           │
          │                  │            │                  │
          │ Road Network     │            │ Dijkstra         │
          │ Nodes / Edges    │            │ A*               │
          │ Geospatial Data  │            │ BFS              │
          └──────────────────┘            └──────────────────┘
```

---

##  Routing Engine

The routing engine is implemented in **C++** and operates on a graph representation of the Guwahati road network.

Each road intersection/location is represented as a graph node, while roads connecting them are represented as weighted edges.

### Algorithms Implemented

#### Dijkstra's Algorithm

Dijkstra's algorithm is used to find the shortest path between a source and destination node using edge weights representing road distance.

It guarantees the shortest path for graphs with non-negative edge weights.

#### A* Search

A* improves upon Dijkstra's search by using a heuristic based on the geographic distance between the current node and destination.

This allows the algorithm to focus its search toward the destination and significantly reduce unnecessary exploration.

#### Breadth-First Search

BFS is implemented as a graph traversal baseline.

Because BFS does not consider edge weights, its resulting route is not necessarily the shortest by geographic distance. It is useful for demonstrating the difference between unweighted traversal and weighted shortest-path algorithms.

---

##  Road Network

The routing graph was generated from **OpenStreetMap (OSM)** road data covering the Guwahati region.

The preprocessing pipeline extracts relevant highway features and converts the geographic road network into graph-compatible node and edge datasets.

### Dataset Statistics

| Metric                  |                  Value |
| ----------------------- | ---------------------: |
| Road features processed |                 13,086 |
| Graph nodes             |                 94,092 |
| Graph edges             |                189,676 |
| Source format           |          OpenStreetMap |
| Geographic region       | Guwahati, Assam, India |

The graph contains approximately **94K nodes and 189K edges**, allowing the routing algorithms to be tested on a realistic road network rather than a small synthetic graph.

---

##  Data Processing Pipeline

```text
OpenStreetMap PBF
       │
       ▼
OSM Road Extraction
       │
       ▼
Highway Features
       │
       ▼
Graph Preprocessing
       │
       ├───────────────┐
       ▼               ▼
   nodes.csv        edges.csv
       │               │
       └───────┬───────┘
               ▼
       C++ Routing Graph
               │
               ▼
      Dijkstra / A* / BFS
```

The preprocessing script is located in:

```text
preprocessing/extract_graph.py
```

---

##  Technology Stack

### Frontend

* React.js
* JavaScript
* CSS
* Vite
* Framer Motion
* Interactive map visualization

### Backend

* Python
* FastAPI
* Uvicorn
* PostgreSQL
* PostGIS
* psycopg2

### Routing Engine

* C++
* STL
* CMake
* Graph data structures
* Dijkstra
* A*
* BFS

### Data

* OpenStreetMap
* Geographic road network
* PostgreSQL/PostGIS

---

##  Project Structure

```text
SmartRoute/
│
├── api/
│   ├── main.py
│   └── ...
│
├── frontend/
│   ├── public/
│   ├── src/
│   │   ├── components/
│   │   │   ├── LocationSearch.jsx
│   │   │   └── Map.jsx
│   │   ├── App.jsx
│   │   ├── App.css
│   │   ├── index.css
│   │   └── main.jsx
│   ├── package.json
│   └── package-lock.json
│
├── preprocessing/
│   └── extract_graph.py
│
├── routing-engine/
│   ├── src/
│   │   ├── algorithms.cpp
│   │   ├── algorithms.h
│   │   ├── graph.cpp
│   │   ├── graph.h
│   │   └── main.cpp
│   └── CMakeLists.txt
│
├── data/
│   └── ...
│
├── requirements.txt
├── .gitignore
└── README.md
```

Build artifacts, virtual environments, `node_modules`, raw OSM data, and generated graph datasets are intentionally excluded from version control.

---

##  Installation & Setup

### Prerequisites

Make sure the following are installed:

* Python 3.x
* Node.js and npm
* C++ compiler
* CMake
* PostgreSQL
* PostGIS

---

### 1. Clone the Repository

```bash
git clone <>
cd SmartRoute
```

---

### 2. Backend Setup

Create a Python virtual environment:

```bash
python -m venv .venv
```

Activate it on Windows:

```bash
.venv\Scripts\activate
```

Install dependencies:

```bash
pip install -r requirements.txt
```

---

### 3. Database Setup

Create a PostgreSQL database with the **PostGIS extension** enabled.

The backend uses PostgreSQL/PostGIS to store and query the geographic road network.

Configure your database connection through environment variables rather than committing credentials to GitHub.

Example:

```env
DB_HOST=localhost
DB_PORT=5432
DB_NAME=smartroute
DB_USER=your_username
DB_PASSWORD=your_password
```

Never commit your actual `.env` file.

---

### 4. Build the C++ Routing Engine

Navigate to the routing engine:

```bash
cd routing-engine
```

Create the build directory:

```bash
mkdir build
cd build
```

Generate the build files:

```bash
cmake ..
```

Build the project:

```bash
cmake --build .
```

The resulting executable will be generated inside the `build` directory.

---

### 5. Start the FastAPI Backend

From the project root:

```bash
uvicorn api.main:app --reload
```

The API will be available at:

```text
http://127.0.0.1:8000
```

FastAPI's interactive Swagger documentation is available at:

```text
http://127.0.0.1:8000/docs
```

---

### 6. Start the Frontend

Open another terminal:

```bash
cd frontend
npm install
npm run dev
```

Vite will provide the local development URL.

---

##  API

The backend exposes a routing endpoint that accepts geographic coordinates for the source and destination.

Example request:

```json
{
  "source_lat": 26.181,
  "source_lon": 91.6719,
  "destination_lat": 26.0907,
  "destination_lon": 91.612
}
```

The backend processes the coordinates, identifies the nearest graph nodes, invokes the routing engine, and returns route information to the frontend.

The API also exposes automatically generated Swagger documentation through FastAPI.

---

##  Routing Performance

The routing engine was tested on the generated Guwahati road graph containing approximately **94,092 nodes and 189,676 edges**.

Example benchmark:

| Algorithm |  Distance | Path Nodes | Execution Time |
| --------- | --------: | ---------: | -------------: |
| Dijkstra  | ~13.67 km |       ~316 |      ~10–13 ms |
| A*        | ~13.67 km |          — |     ~1.6–12 ms |
| BFS       | ~15.15 km |       ~306 |       ~8–17 ms |

### Observations

* Dijkstra consistently finds the shortest weighted route.
* A* produces the same shortest route while using a geographic heuristic to guide the search.
* BFS can produce a longer geographic route because it does not account for edge weights.
* Execution times demonstrate that the C++ implementation can process a large real-world graph efficiently.

*Benchmark times may vary depending on hardware and runtime conditions.*

---

##  Why This Project?

SmartRoute was built to explore how **graph algorithms and systems engineering can be applied to real-world geographic problems instead of just a bunch of test cases**.

Rather than implementing shortest-path algorithms on a small artificial graph, the project uses a large real-world road network and integrates the algorithms into a complete application consisting of:

* Data preprocessing
* Graph construction
* C++ algorithmic computation
* Database-backed geographic data
* REST APIs
* Interactive frontend visualization

---

##  Future Improvements

Potential extensions include:

* Redis-based route caching
* Traffic-aware routing
* Alternative route generation
* Turn-by-turn navigation
* More advanced routing heuristics
* Real-time traffic integration
* Improved road-weight modeling
* Route comparison and analytics
* Deployment of the complete application

---

##  Project Status

**Current status: Functional**

The complete routing pipeline is operational:

```text
User Input
    ↓
React Frontend
    ↓
FastAPI
    ↓
PostgreSQL/PostGIS
    ↓
C++ Routing Engine
    ↓
Dijkstra / A* / BFS
    ↓
Route Response
    ↓
Map Visualization
```

---

##  License

Released under the [MIT License](LICENSE).

---

##  Author

**Devansh Singh**

[![GitHub](https://img.shields.io/badge/GitHub-Devansh--04-181717?logo=github&logoColor=white)](https://github.com/Devansh-04)

---

