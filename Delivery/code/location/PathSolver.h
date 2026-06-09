#ifndef DELIVERY___PATHSOLVER_H
#define DELIVERY___PATHSOLVER_H

#define INFINITE -1
#define UNDEFINED -2

#include "../exception/UnexpectedBehaviour.h"
#include "City.h"
#include <iostream>
#include <unordered_map>
#include <unordered_set>

using namespace std;

class PathSolver {
public:
    PathSolver(const int, const unordered_set<Path::Type>);

    void getPathTo(const int);
    const bool isCityReachable(const int);
    const unordered_map<int, int>& getPreviousCity() const;
    const unordered_map<int, int>& getPathToPreviousCity() const;
    const unordered_map<int, double>& getDistances() const;
private:
    const int startingCity;
    const unordered_set<Path::Type> includedPathTypes;

    unordered_map<int, bool> visitedCity;
    unordered_map<int, double> distances;
    unordered_map<int, int> previousCity;
    unordered_map<int, int> pathToPreviousCity;

    const int findMinimum();
    const bool isSmaller(const double, const double);
    const int findAdequatePath(City*, const int);
    void reconstructPath(const int);
};

#endif