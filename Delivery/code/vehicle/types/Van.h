#ifndef DELIVERY___VAN_H
#define DELIVERY___VAN_H

#include "../Vehicle.h"

class Van : public Vehicle {
public:
    Van(const string name, const double maxWeight, const double pricePerKM, const int locatedAt)
        :Vehicle(name, "Van", maxWeight, pricePerKM, Path::Type::ROAD, locatedAt) {

    }
    
    double calculatePrice(double distance, double weight, Path::Type pathType) const override {
        double basePrice = Vehicle::calculatePrice(distance, weight, pathType);
        
        if (distance < Vehicle::VAN_SHORT_DISTANCE_THRESHOLD)
            basePrice *= Vehicle::VAN_SHORT_DISTANCE_MULTIPLIER;
        
        if (weight < Vehicle::VAN_SMALL_PACKAGE_THRESHOLD)
            basePrice *= Vehicle::VAN_SMALL_PACKAGE_MULTIPLIER;
        
        return basePrice;
    }
};

#endif