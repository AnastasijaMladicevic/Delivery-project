#ifndef DELIVERY___TRAIN_H
#define DELIVERY___TRAIN_H

#include "../Vehicle.h"

class Train : public Vehicle {
public:
    Train(const string name, const double maxWeight, const double pricePerKM, const int locatedAt)
        :Vehicle(name, "Train", maxWeight, pricePerKM, Path::Type::RAIL, locatedAt) {

    }
    
    double calculatePrice(double distance, double weight, Path::Type pathType) const override {
        double basePrice = Vehicle::calculatePrice(distance, weight, pathType);
        
        double capacityPercentage = weight / getMaxWeight();
        
        if (distance > Vehicle::TRAIN_MEDIUM_DISTANCE_MIN && distance < Vehicle::TRAIN_MEDIUM_DISTANCE_MAX)
            basePrice *= Vehicle::TRAIN_MEDIUM_DISTANCE_MULTIPLIER;
        
        if (capacityPercentage > Vehicle::TRAIN_BULK_DISCOUNT_THRESHOLD) 
            basePrice *= Vehicle::TRAIN_BULK_DISCOUNT_MULTIPLIER;

        return basePrice;
    }
};

#endif