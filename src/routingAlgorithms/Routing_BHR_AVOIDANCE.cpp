#include "Routing_BHR_AVOIDANCE.h"

RoutingAlgorithmsRegister Routing_BHR_AVOIDANCE::routingAlgorithmsRegister("BHR_AVOIDANCE", getInstance());

Routing_BHR_AVOIDANCE * Routing_BHR_AVOIDANCE::routing_BHR_AVOIDANCE = 0;

Routing_BHR_AVOIDANCE * Routing_BHR_AVOIDANCE::getInstance() {
    if (routing_BHR_AVOIDANCE == 0) routing_BHR_AVOIDANCE = new Routing_BHR_AVOIDANCE();
    return routing_BHR_AVOIDANCE;
}

bool crosses_node_xy(Coord src, Coord dst, Coord avoid) {
    if (dst.x > src.x) {
        if (src.y == avoid.y && avoid.x > src.x && avoid.x <= dst.x) return true;
    } else if (dst.x < src.x) {
        if (src.y == avoid.y && avoid.x < src.x && avoid.x >= dst.x) return true;
    }
    
    if (dst.y > src.y) {
        if (dst.x == avoid.x && avoid.y > src.y && avoid.y <= dst.y) return true;
    } else if (dst.y < src.y) {
        if (dst.x == avoid.x && avoid.y < src.y && avoid.y >= dst.y) return true;
    }
    return false;
}

vector<int> Routing_BHR_AVOIDANCE::route(Router * router, const RouteData & routeData)
{
    Coord current = id2Coord(routeData.current_id);
    Coord destination = id2Coord(routeData.dst_id);
    vector<int> directions;
    
    if (destination.x == current.x && destination.y == current.y) {
        directions.push_back(DIRECTION_LOCAL);
        return directions;
    }
    
    Flit& head_flit = router->getBufferFrontRef(routeData.dir_in, routeData.vc_id);
    Coord node_5 = id2Coord(5);

    if (GlobalParams::threat_detected && head_flit.phase == 0) {
        if (crosses_node_xy(current, destination, node_5)) {
            head_flit.phase = 1;
            
            int bypass_node = -1;
            int max_attempts = 100;
            while (bypass_node == -1 && max_attempts-- > 0) {
                int r = rand() % (GlobalParams::mesh_dim_x * GlobalParams::mesh_dim_y);
                if (r == 5) continue;
                Coord r_c = id2Coord(r);
                if (!crosses_node_xy(current, r_c, node_5) && !crosses_node_xy(r_c, destination, node_5)) {
                    bypass_node = r;
                }
            }
            if (bypass_node == -1) bypass_node = 0; // Fallback
            head_flit.bypass_route = bypass_node;
        }
    }

    if (head_flit.phase == 1 && routeData.current_id == head_flit.bypass_route) {
        head_flit.phase = 2;
    }

    Coord current_dest = destination;
    if (head_flit.phase == 1) {
        current_dest = id2Coord(head_flit.bypass_route);
    }

    if (current_dest.x > current.x) directions.push_back(DIRECTION_EAST);
    else if (current_dest.x < current.x) directions.push_back(DIRECTION_WEST);
    else if (current_dest.y > current.y) directions.push_back(DIRECTION_SOUTH);
    else if (current_dest.y < current.y) directions.push_back(DIRECTION_NORTH);

    return directions;
}
