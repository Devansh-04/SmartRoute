import { useState } from "react";
import { motion } from "framer-motion";
import {
  Navigation,
  Search,
  LocateFixed,
  ChevronDown,
} from "lucide-react";

import "./App.css";
import Map from "./components/Map";
import LocationSearch from "./components/LocationSearch";

function App() {
  const [source, setSource] = useState(null);

  const [destination, setDestination] = useState(null);

  const [routeType, setRouteType] = useState("fastest");

  const [route, setRoute] = useState(null);

  const [loading, setLoading] = useState(false);

  const [error, setError] = useState("");

  const [showRouteOptions, setShowRouteOptions] = useState(false);

  const routeOptions = [
    {
      value: "fastest",
      title: "Fastest route",
      subtitle: "A* Fastest · Recommended",
    },
    {
      value: "astar",
      title: "Balanced route",
      subtitle: "A* shortest path",
    },
    {
      value: "dijkstra",
      title: "Shortest route",
      subtitle: "Dijkstra",
    },
  ];

  const selectedRoute =
    routeOptions.find(
      (option) => option.value === routeType
    ) || routeOptions[0];

  const calculateRoute = async () => {
    if (!source || !destination) {
      setError("Please select both locations.");
      return;
    }

    setLoading(true);
    setError("");
    setRoute(null);

    try {
      const response = await fetch(
        "http://127.0.0.1:8000/route",
        {
          method: "POST",
          headers: {
            "Content-Type": "application/json",
          },
          body: JSON.stringify({
            source_lat: source.lat,
            source_lon: source.lon,
            destination_lat: destination.lat,
            destination_lon: destination.lon,
            route_type: routeType,
          }),
        }
      );

      if (!response.ok) {
        const errorData = await response.json().catch(() => null);

        throw new Error(
          errorData?.detail || "Unable to calculate route"
        );
      }

      const data = await response.json();

console.log("========== ROUTE RESPONSE ==========");
console.log(JSON.stringify(data, null, 2));
console.log("====================================");

if (data.status === "error") {
  throw new Error(
    data.message || "Unable to calculate route"
  );
}

setRoute(data);
    } catch (error) {
      console.error(error);

      setError(
        error.message ||
          "Could not calculate route. Please try again."
      );
    } finally {
      setLoading(false);
    }
  };

  const swapLocations = () => {
    const oldSource = source;

    setSource(destination);
    setDestination(oldSource);

    setRoute(null);
    setError("");
  };

  return (
    <div className="app">

      {/* MAP */}
      <div className="map-background">
        <Map
          route={route?.route}
          source={source}
          destination={destination}
        />
      </div>

      {/* TOP BAR */}
      <header className="topbar">

        <div className="brand">
          <div className="brand-icon">
            <Navigation size={19} />
          </div>

          <div className="brand-text">
            <h1>SmartRoute</h1>
            <span>Guwahati Navigation</span>
            </div>
          </div>

        <button className="location-button">
          <LocateFixed size={18} />
        </button>

      </header>

      {/* ROUTE PANEL */}
      <motion.div
        className="route-panel"
        initial={{
          opacity: 0,
          y: 20,
        }}
        animate={{
          opacity: 1,
          y: 0,
        }}
        transition={{
          duration: 0.5,
        }}
      >

        {/* HEADER */}
        <div className="panel-heading">

          <span className="eyebrow">
            PLAN YOUR ROUTE
          </span>

          <h2>
            Where do you want to go?
          </h2>

        </div>

        {/* LOCATION SEARCH */}
        <div className="location-inputs">

          <div className="route-line">

            <div className="dot source-dot"></div>

            <div className="vertical-line"></div>

            <div className="dot destination-dot"></div>

          </div>

          <div className="inputs">

            <LocationSearch
              label="Starting point"
              value={source}
              onSelect={setSource}
            />

            <LocationSearch
              label="Destination"
              value={destination}
              onSelect={setDestination}
            />

          </div>

        </div>

        {/* ROUTE TYPE */}
        <div className="route-selector">

          <button
            type="button"
            className="route-option"
            onClick={() =>
              setShowRouteOptions(
                !showRouteOptions
              )
            }
          >

            <div className="option-left">

              <div className="option-icon">
                <Navigation size={17} />
              </div>

              <div>

                <span>
                  Route preference
                </span>

                <strong>
                  {selectedRoute.title}
                </strong>

              </div>

            </div>

            <ChevronDown
              size={18}
              className={
                showRouteOptions
                  ? "chevron-open"
                  : ""
              }
            />

          </button>

          {showRouteOptions && (

            <motion.div
              className="route-dropdown"
              initial={{
                opacity: 0,
                y: -5,
              }}
              animate={{
                opacity: 1,
                y: 0,
              }}
            >

              {routeOptions.map(
                (option) => (

                  <button
                    type="button"
                    key={option.value}
                    className={
                      `route-dropdown-option ${
                        option.value === routeType
                          ? "selected"
                          : ""
                      }`
                    }
                    onClick={() => {
                      setRouteType(
                        option.value
                      );

                      setShowRouteOptions(
                        false
                      );

                      setRoute(null);
                    }}
                  >

                    <div>

                      <strong>
                        {option.title}
                      </strong>

                      <span>
                        {option.subtitle}
                      </span>

                    </div>

                    {option.value ===
                      routeType && (
                      <span className="check">
                        ✓
                      </span>
                    )}

                  </button>

                )
              )}

            </motion.div>

          )}

        </div>

        {/* SWAP */}
        <button
          className="swap-button"
          onClick={swapLocations}
          disabled={
            !source && !destination
          }
        >
          Swap locations
        </button>

        {/* CALCULATE */}
        <button
          className="go-button"
          onClick={calculateRoute}
          disabled={loading}
        >

          <Search size={18} />

          {loading
            ? "Calculating..."
            : "Calculate Route"}

        </button>

        {/* ERROR */}
        {error && (

          <motion.div
            className="error-message"
            initial={{
              opacity: 0,
              y: -5,
            }}
            animate={{
              opacity: 1,
              y: 0,
            }}
          >
            {error}
          </motion.div>

        )}

        {/* RESULT */}
        {route?.routing && (

  <motion.div
    className="route-result"
    initial={{
      opacity: 0,
      y: 8,
    }}
    animate={{
      opacity: 1,
      y: 0,
    }}
  >

    <span>
      {selectedRoute.title.toUpperCase()}
    </span>

    <div className="result-values">

      {/* DISTANCE */}
      <div>
        <strong>
          {(route.routing.distance_m / 1000).toFixed(2)} km
        </strong>

        <small>
          Distance
        </small>
      </div>

      {/* TIME */}
      <div>
        <strong>
          {route.routing.travel_time_minutes
            ? `${route.routing.travel_time_minutes.toFixed(0)} min`
            : "—"}
        </strong>

        <small>
          Est. time
        </small>
      </div>

      {/* NODES */}
      <div>
        <strong>
          {route.routing.path_nodes}
        </strong>

        <small>
          Route nodes
        </small>
      </div>

    </div>

    <div className="engine-info">
      {route.route_type} · Engine {route.routing.time_ms.toFixed(2)} ms
    </div>

  </motion.div>

)}

      </motion.div>

      {/* STATUS */}
      <div className="status-pill">

        <span className="status-dot"></span>

        Routing engine online

      </div>

    </div>
  );
}

export default App;