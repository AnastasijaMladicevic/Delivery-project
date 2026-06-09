#ifndef DELIVERY___AIRPLANE_H
#define DELIVERY___AIRPLANE_H

#include "../Vehicle.h"

class Airplane : public Vehicle {
public:
    Airplane(const string name, const double maxWeight, const double pricePerKM, const int locatedAt)
        :Vehicle(name, "Airplane", maxWeight, pricePerKM, Path::Type::AIR, locatedAt) {

    }
    
    double calculatePrice(double distance, double weight, Path::Type pathType) const override {
        double basePrice = Vehicle::calculatePrice(distance, weight, pathType);
        
        if (distance > Vehicle::AIRPLANE_LONG_DISTANCE_THRESHOLD) 
            basePrice *= Vehicle::AIRPLANE_LONG_DISTANCE_MULTIPLIER;
        
        if (weight < Vehicle::AIRPLANE_SMALL_PACKAGE_THRESHOLD)
            basePrice *= Vehicle::AIRPLANE_SMALL_PACKAGE_MULTIPLIER;
        
        return basePrice;
    }
};

#endif