#ifndef DELIVERY___SHIP_H
#define DELIVERY___SHIP_H

#include "../Vehicle.h"

class Ship : public Vehicle {
public:
    Ship(const string name, const double maxWeight, const double pricePerKM, const int locatedAt)
        :Vehicle(name, "Ship", maxWeight, pricePerKM, Path::Type::WATER, locatedAt) {

    }
    
    double calculatePrice(double distance, double weight, Path::Type pathType) const override {
        double basePrice = Vehicle::calculatePrice(distance, weight, pathType);
        
        double capacityPercentage = weight / getMaxWeight();
        
        if (capacityPercentage > Vehicle::SHIP_BULK_DISCOUNT_THRESHOLD)
            basePrice *= Vehicle::SHIP_BULK_DISCOUNT_MULTIPLIER;
        
        if (distance > Vehicle::SHIP_LONG_DISTANCE_THRESHOLD)
            basePrice *= Vehicle::SHIP_LONG_DISTANCE_MULTIPLIER;
        
        return basePrice;
    }
};

#endif