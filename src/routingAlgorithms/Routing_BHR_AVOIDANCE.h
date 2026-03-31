#ifndef __ROUTING_BHR_AVOIDANCE_H__
#define __ROUTING_BHR_AVOIDANCE_H__

#include "RoutingAlgorithm.h"
#include "RoutingAlgorithms.h"
#include "../Router.h"

class Routing_BHR_AVOIDANCE : public RoutingAlgorithm {
    public:
	vector<int> route(Router * router, const RouteData & routeData);

	static Routing_BHR_AVOIDANCE * getInstance();

    private:
	Routing_BHR_AVOIDANCE(){};
	~Routing_BHR_AVOIDANCE(){};

	static Routing_BHR_AVOIDANCE * routing_BHR_AVOIDANCE;
	static RoutingAlgorithmsRegister routingAlgorithmsRegister;
};

#endif
