import { useEffect, useState } from "react";
import {
  Search,
  X,
  LoaderCircle,
  MapPin,
} from "lucide-react";

function LocationSearch({ label, value, onSelect }) {
  const [query, setQuery] = useState("");
  const [suggestions, setSuggestions] = useState([]);
  const [loading, setLoading] = useState(false);

  useEffect(() => {
    if (query.trim().length < 3) {
      return;
    }

    if (value?.name === query) {
      return;
    }

    const controller = new AbortController();

    const timeout = setTimeout(async () => {
      try {
        setLoading(true);

        const response = await fetch(
          `https://nominatim.openstreetmap.org/search?format=jsonv2&limit=5&countrycodes=in&q=${encodeURIComponent(
            query
          )}`,
          {
            signal: controller.signal,
            headers: {
              Accept: "application/json",
            },
          }
        );

        if (!response.ok) {
          throw new Error(
            "Location search failed"
          );
        }

        const data = await response.json();

        setSuggestions(data);
      } catch (error) {
        if (error.name !== "AbortError") {
          console.error(
            "Location search error:",
            error
          );

          setSuggestions([]);
        }
      } finally {
        setLoading(false);
      }
    }, 500);

    return () => {
      clearTimeout(timeout);
      controller.abort();
    };
  }, [query, value]);

  const handleChange = (event) => {
    const newQuery = event.target.value;

    setQuery(newQuery);

    if (value) {
      onSelect(null);
    }

    if (newQuery.trim().length < 3) {
      setSuggestions([]);
    }
  };

  const selectLocation = (location) => {
    const selected = {
      name: location.display_name
        .split(",")
        .slice(0, 2)
        .join(","),
      lat: Number(location.lat),
      lon: Number(location.lon),
    };

    setQuery(selected.name);
    setSuggestions([]);

    onSelect(selected);
  };

  const clearLocation = () => {
    setQuery("");
    setSuggestions([]);

    onSelect(null);
  };

  return (
    <div className="location-search">

      <span>{label}</span>

      <div className="search-input-wrapper">

        <Search size={14} />

        <input
          type="text"
          value={query}
          onChange={handleChange}
          placeholder="Search for a place..."
        />

        {loading && (
          <LoaderCircle
            size={14}
            className="search-spinner"
          />
        )}

        {!loading && query && (
          <button
            type="button"
            className="clear-search"
            onClick={clearLocation}
          >
            <X size={13} />
          </button>
        )}

      </div>

      {suggestions.length > 0 && (
        <div className="suggestions">

          {suggestions.map((location) => (

            <button
              type="button"
              className="suggestion"
              key={location.place_id}
              onClick={() =>
                selectLocation(location)
              }
            >

              <div className="suggestion-icon">
                <MapPin size={14} />
              </div>

              <div className="suggestion-content">

                <strong>
                  {
                    location.display_name
                      .split(",")[0]
                  }
                </strong>

                <span>
                  {
                    location.display_name
                      .split(",")
                      .slice(1, 3)
                      .join(",")
                  }
                </span>

              </div>

            </button>

          ))}

        </div>
      )}

    </div>
  );
}

export default LocationSearch;