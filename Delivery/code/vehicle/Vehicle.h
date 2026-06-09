#ifndef DELIVERY___VEHICLE_H
#define DELIVERY___VEHICLE_H

#include "../entity/Entity.h"
#include "../location/Path.h"
#include "../package/Package.h"
#include "../location/PathSolver.h"
#include <iostream>
#include <unordered_map>
#include <functional>

using namespace std;

class Vehicle : public Entity {
public:
    // dodate staticke konstante za tarife nakon sugestija kolega
    static const double BASE_PRICE_AIRPLANE;
    static const double BASE_PRICE_SHIP;
    static const double BASE_PRICE_TRUCK;
    static const double BASE_PRICE_VAN;
    static const double BASE_PRICE_TRAIN;
    
    static const double PATH_TYPE_AIR_MULTIPLIER;
    static const double PATH_TYPE_WATER_MULTIPLIER;
    
    static const double HEAVY_LOAD_MULTIPLIER;
    static const double HEAVY_LOAD_THRESHOLD;
    
    // konstante za tarife aviona
    static const double AIRPLANE_LONG_DISTANCE_MULTIPLIER;
    static const double AIRPLANE_LONG_DISTANCE_THRESHOLD;
    static const double AIRPLANE_SMALL_PACKAGE_MULTIPLIER;
    static const double AIRPLANE_SMALL_PACKAGE_THRESHOLD;
    
    // konstante za tarife broda
    static const double SHIP_BULK_DISCOUNT_MULTIPLIER;
    static const double SHIP_BULK_DISCOUNT_THRESHOLD;
    static const double SHIP_LONG_DISTANCE_MULTIPLIER;
    static const double SHIP_LONG_DISTANCE_THRESHOLD;
    
    // konstante za tarife kamiona
    static const double TRUCK_CITY_ZONE_MULTIPLIER;
    static const double TRUCK_CITY_ZONE_THRESHOLD;
    static const double TRUCK_FULL_CAPACITY_MULTIPLIER;
    static const double TRUCK_FULL_CAPACITY_THRESHOLD;
    
    // konstante za tarife kombija/van
    static const double VAN_SHORT_DISTANCE_MULTIPLIER;
    static const double VAN_SHORT_DISTANCE_THRESHOLD;
    static const double VAN_SMALL_PACKAGE_MULTIPLIER;
    static const double VAN_SMALL_PACKAGE_THRESHOLD;
    
    // Voz specifične konstante
    static const double TRAIN_MEDIUM_DISTANCE_MIN;
    static const double TRAIN_MEDIUM_DISTANCE_MAX;
    static const double TRAIN_MEDIUM_DISTANCE_MULTIPLIER;
    static const double TRAIN_BULK_DISCOUNT_MULTIPLIER;
    static const double TRAIN_BULK_DISCOUNT_THRESHOLD;

    virtual ~Vehicle() = default;
    const string getTypeName() const;
    const double getMaxWeight() const;
    const double getPricePerKM() const;
    const int getLocatedAt() const;
    const Path::Type getPathType() const;
    void getInfo() const override;
    
    virtual double calculatePrice(double distance, double weight, Path::Type pathType) const;
    
    static void deliverPackages(vector<Package *>, vector<Vehicle *>);
    
protected:
    Vehicle(const string, const string, const double, const double, const Path::Type, const int);
    void setLocatedAt(const int);
    
private:
    int locatedAt;
    const string typeName;
    const double basePricePerKM;
    const double maxWeight;
    const Path::Type pathType;

    static void startShipping(Package *, vector<Vehicle *>, const int, unordered_map<int, int>, unordered_map<int, int>, double *);
};

#endif