import {
  MapContainer,
  TileLayer,
  Polyline,
  Marker,
  useMap,
} from "react-leaflet";
import L from "leaflet";
import { useEffect } from "react";
import "leaflet/dist/leaflet.css";

const sourceIcon = L.divIcon({
  className: "custom-marker",
  html: `
    <div class="route-marker source-marker">
      <div class="marker-dot"></div>
    </div>
  `,
  iconSize: [24, 24],
  iconAnchor: [12, 12],
});

const destinationIcon = L.divIcon({
  className: "custom-marker",
  html: `
    <div class="route-marker destination-marker">
      <div class="marker-dot"></div>
    </div>
  `,
  iconSize: [24, 24],
  iconAnchor: [12, 12],
});

function RouteView({ route }) {
  const map = useMap();

  useEffect(() => {
    if (!route || route.length === 0) return;

    const bounds = route.map((point) => [
      point.lat,
      point.lon,
    ]);

    map.fitBounds(bounds, {
      padding: [80, 80],
      maxZoom: 15,
      animate: true,
    });
  }, [route, map]);

  return null;
}

function Map({ route }) {
  const source = route?.[0];
  const destination = route?.[route.length - 1];

  return (
    <MapContainer
      center={[26.1445, 91.7362]}
      zoom={13}
      zoomControl={false}
      className="map"
    >
      <TileLayer
        attribution="&copy; OpenStreetMap contributors"
        url="https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png"
      />

      {route && route.length > 0 && (
        <>
          <RouteView route={route} />

          <Polyline
            positions={route.map((point) => [
              point.lat,
              point.lon,
            ])}
            pathOptions={{
              color: "#60a5fa",
              weight: 6,
              opacity: 0.9,
            }}
          />

          {source && (
            <Marker
              position={[source.lat, source.lon]}
              icon={sourceIcon}
            />
          )}

          {destination && (
            <Marker
              position={[destination.lat, destination.lon]}
              icon={destinationIcon}
            />
          )}
        </>
      )}
    </MapContainer>
  );
}

export default Map;