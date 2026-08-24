from pydantic import BaseModel


class RouteRequest(BaseModel):

    source_lat: float
    source_lon: float

    destination_lat: float
    destination_lon: float

    route_type: str = "astar"