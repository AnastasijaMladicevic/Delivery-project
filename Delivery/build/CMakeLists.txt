cmake_minimum_required(VERSION 3.22.1)
project(Delivery)

set(CMAKE_CXX_STANDARD 14)

add_executable(Delivery
        ../code/Main.cpp
        ../code/location/City.cpp
        ../code/location/Country.cpp
        ../code/location/Path.cpp
        ../code/location/PathSolver.cpp
        ../code/entity/Entity.cpp
        ../code/package/Package.cpp
        ../code/vehicle/Vehicle.cpp
)