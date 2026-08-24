SELECT
    id,
    ST_Y(geom) AS lat,
    ST_X(geom) AS lon,
    ST_Distance(
        geom::geography,
        ST_SetSRID(
            ST_MakePoint(91.6719, 26.181),
            4326
        )::geography
    ) AS distance_m
FROM nodes
ORDER BY geom <-> ST_SetSRID(
    ST_MakePoint(91.6719, 26.181),
    4326
)
LIMIT 1;