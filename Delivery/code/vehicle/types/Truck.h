#ifndef DELIVERY___TRUCK_H
#define DELIVERY___TRUCK_H

#include "../Vehicle.h"

class Truck : public Vehicle {
public:
    Truck(const string name, const double maxWeight, const double pricePerKM, const int locatedAt)
        :Vehicle(name, "Truck", maxWeight, pricePerKM, Path::Type::ROAD, locatedAt) {

    }
    
    double calculatePrice(double distance, double weight, Path::Type pathType) const override {
        double basePrice = Vehicle::calculatePrice(distance, weight, pathType);
        
        double capacityPercentage = weight / getMaxWeight();
        
        if (distance < Vehicle::TRUCK_CITY_ZONE_THRESHOLD)
            basePrice *= Vehicle::TRUCK_CITY_ZONE_MULTIPLIER;
        
        if (capacityPercentage >= Vehicle::TRUCK_FULL_CAPACITY_THRESHOLD)
            basePrice *= Vehicle::TRUCK_FULL_CAPACITY_MULTIPLIER;
        
        return basePrice;
    }
};

#endif