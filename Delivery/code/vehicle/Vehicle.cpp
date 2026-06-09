#include "Vehicle.h"

const double Vehicle::BASE_PRICE_AIRPLANE = 1.0;
const double Vehicle::BASE_PRICE_SHIP = 0.3;
const double Vehicle::BASE_PRICE_TRUCK = 0.8;
const double Vehicle::BASE_PRICE_VAN = 0.5;
const double Vehicle::BASE_PRICE_TRAIN = 0.2;

// Multiplikatori tipa puta
const double Vehicle::PATH_TYPE_AIR_MULTIPLIER = 1.3;    // +30%
const double Vehicle::PATH_TYPE_WATER_MULTIPLIER = 0.9;  // -10%

// Teški tereti
const double Vehicle::HEAVY_LOAD_MULTIPLIER = 1.2;       // +20%
const double Vehicle::HEAVY_LOAD_THRESHOLD = 0.8;        // 80% kapaciteta

// Avion katakteristicne tarife
const double Vehicle::AIRPLANE_LONG_DISTANCE_MULTIPLIER = 0.95;   // -5%
const double Vehicle::AIRPLANE_LONG_DISTANCE_THRESHOLD = 1000.0;  // 1000km
const double Vehicle::AIRPLANE_SMALL_PACKAGE_MULTIPLIER = 1.1;    // +10%
const double Vehicle::AIRPLANE_SMALL_PACKAGE_THRESHOLD = 100.0;   // 100kg

// Brod katakteristicne tarife
const double Vehicle::SHIP_BULK_DISCOUNT_MULTIPLIER = 0.8;        // -20%
const double Vehicle::SHIP_BULK_DISCOUNT_THRESHOLD = 0.5;         // 50% kapaciteta
const double Vehicle::SHIP_LONG_DISTANCE_MULTIPLIER = 0.85;       // -15%
const double Vehicle::SHIP_LONG_DISTANCE_THRESHOLD = 2000.0;      // 2000km

// Kamion katakteristicne tarife
const double Vehicle::TRUCK_CITY_ZONE_MULTIPLIER = 1.15;          // +15%
const double Vehicle::TRUCK_CITY_ZONE_THRESHOLD = 50.0;           // 50km
const double Vehicle::TRUCK_FULL_CAPACITY_MULTIPLIER = 0.9;       // -10%
const double Vehicle::TRUCK_FULL_CAPACITY_THRESHOLD = 0.9;        // 90% kapaciteta

// Kombi katakteristicne tarife
const double Vehicle::VAN_SHORT_DISTANCE_MULTIPLIER = 0.9;        // -10%
const double Vehicle::VAN_SHORT_DISTANCE_THRESHOLD = 100.0;       // 100km
const double Vehicle::VAN_SMALL_PACKAGE_MULTIPLIER = 0.95;        // -5%
const double Vehicle::VAN_SMALL_PACKAGE_THRESHOLD = 500.0;        // 500kg

// Voz katakteristicne tarife
const double Vehicle::TRAIN_MEDIUM_DISTANCE_MIN = 500.0;
const double Vehicle::TRAIN_MEDIUM_DISTANCE_MAX = 1500.0;
const double Vehicle::TRAIN_MEDIUM_DISTANCE_MULTIPLIER = 0.85;    // -15%
const double Vehicle::TRAIN_BULK_DISCOUNT_MULTIPLIER = 0.75;      // -25%
const double Vehicle::TRAIN_BULK_DISCOUNT_THRESHOLD = 0.7;        // 70% kapaciteta

Vehicle::Vehicle(const string name, const string typeName, const double maxWeight, const double pricePerKM, const Path::Type pathType, const int locatedAt):Entity(name), typeName(typeName),
    maxWeight(maxWeight), pathType(pathType), basePricePerKM(pricePerKM), locatedAt(locatedAt) {

    if (!City::doesCityExist(locatedAt))
        throw UnexpectedBehavior("Greska pri kreiranju vozila " + name + " u gradu sa id-om: " + to_string(locatedAt) + ", grad ne postoji!");

    bool adequatePathType = false;

    for (auto &map : City::getCityById(locatedAt)->getConnections())
        for (auto &id : map.second)
            if (Path::getPathById(id)->getType() == pathType) {
                adequatePathType = true;
                break;
            }

    if (!adequatePathType)
        throw UnexpectedBehavior("Greska pri kreiranju vozila " + name + " u gradu sa id-om: " + to_string(locatedAt) + ", grad nema ni jedan put sa tipom " + Path::typeToString(pathType));
}

const string Vehicle::getTypeName() const {
    return typeName;
}

const double Vehicle::getMaxWeight() const {
    return maxWeight;
}

const Path::Type Vehicle::getPathType() const {
    return pathType;
}

void Vehicle::getInfo() const {
    cout << "Vozilo: "
        << "\n\t- Ime: " << getName()
        << "\n\t- Tip: " << getTypeName()
        << "\n\t- Tip puta: " << Path::typeToString(getPathType())
        << "\n\t- Trenutna lokacija: ";
    City::getCityById(locatedAt)->getInfo();
    cout << "\n\t- Maksimalni kapacitet: " << getMaxWeight() << " kg "
        << "\n\t- Bazna cena po kilometru: " << getPricePerKM() << " evra " 
        << "\n\t- Dinamička tarifa: DA" << endl;
}

const double Vehicle::getPricePerKM() const {
    return basePricePerKM;
}

double Vehicle::calculatePrice(double distance, double weight, Path::Type pathType) const {
    double price = basePricePerKM * distance;
    
    double capacityPercentage = weight / getMaxWeight();
    if (capacityPercentage > Vehicle::HEAVY_LOAD_THRESHOLD) {
        price *= Vehicle::HEAVY_LOAD_MULTIPLIER;
    }
    
    if (pathType == Path::Type::AIR) {
        price *= Vehicle::PATH_TYPE_AIR_MULTIPLIER;
    } else if (pathType == Path::Type::WATER) {
        price *= Vehicle::PATH_TYPE_WATER_MULTIPLIER;
    }
    
    return price;
}

void Vehicle::deliverPackages(vector<Package *> packages, vector<Vehicle *> vehicles) {
    cout << "\n\n--------------------------------------------" << endl;
    cout << "\t\tPocinjem isporuke..." << endl;
    cout << "--------------------------------------------" << endl;

    if (packages.empty())
        throw UnexpectedBehavior("Nema paketa za isporuku!");

    if (vehicles.empty())
        throw UnexpectedBehavior("Nema vozila dostupnih za isporuku!");

    cout << "- Trazim pakete..." << endl;

    for (auto *package : packages) {
        cout << "--------------------------------------------" << endl;
        cout << "- Nasao sam paket: " << endl;
        cout << "\t";
        package->getInfo();

        bool shouldSkip = false;

        while (true) {
            PathSolver pathSolver(package->getSource(), unordered_set<Path::Type> {});

            if (!pathSolver.isCityReachable(package->getDestination())) {
                cout << "- Nemoguce je isporuciti ovaj paket, "
                    << City::getCityById(package->getDestination())->getName()
                    << " nije dostizan iz grada "
                    << City::getCityById(package->getSource())->getName();
                cout << endl;

                shouldSkip = true;

                break;
            }

            cout << "- Nasao sam najoptimalniju putanju, proveravam da li imaju odgovarajuca vozila za ovu putanju..." << endl;

            unordered_map<int, int> previousCity = pathSolver.getPreviousCity();
            unordered_map<int, int> pathToCity = pathSolver.getPathToPreviousCity();

            int index = package->getDestination();
            bool restartProcess = false;

            while (previousCity[index] != UNDEFINED) {
                Path *path = Path::getPathById(pathToCity[index]);

                cout << "\t- Proveravam put '" << path->getName() << "' tipa " << Path::typeToString(path->getType()) << " izmedju grada ";
                City::getCityById(index)->getInfo();
                cout << endl;
                cout << " i grada ";
                City::getCityById(previousCity[index])->getInfo();
                cout << endl;

                bool pathIsGood = false;

                for (auto *vehicle : vehicles) {
                    if (vehicle->getPathType() == Path::getPathById(pathToCity[index])->getType()) {
                        PathSolver vehicleSolver(vehicle->getLocatedAt(), unordered_set<Path::Type> { vehicle->getPathType() });

                        if (vehicleSolver.isCityReachable(index)) {
                            cout << "\t\t- Nasao sam vozilo tipa "
                                << Path::typeToString(vehicle->getPathType()) << " koji je povezan sa ovim putem!" << endl;
                            pathIsGood = true;

                            break;
                        }
                    }
                }

                if (!pathIsGood) {
                    cout << "\t\t- Ne postoji vozilo koje je povezano sa ovim tipom puta!" << endl;
                    cout << "\t\t\t- Iskljucujem ovu stazu iz sledeceg trazenja najoptimalnijeg puta!" << endl;

                    Path::getPathById(pathToCity[index])->setPathDisabled(true);

                    restartProcess = true;

                    break;
                }

                index = previousCity[index];
            }

            if (restartProcess)
                continue;

            break;
        }

        if (shouldSkip) {
            cout << "- Donosim zakljucak da nije moguce isporuciti ovaj paket sa ovim izborom vozila!" << endl;

            continue;
        } else
            cout << "- Optimalni put je ok, pocinjem sa isporukom..." << endl;

        PathSolver finalPath(package->getSource(), unordered_set<Path::Type> {});
        unordered_map<int, int> previousCity = finalPath.getPreviousCity();
        unordered_map<int, int> pathToPreviousCity = finalPath.getPathToPreviousCity();
        unordered_map<int, double> distances = finalPath.getDistances();

        double totalPrice = 0;

        startShipping(package, vehicles, package->getDestination(), previousCity, pathToPreviousCity, &totalPrice);

        cout << "- Paket je stigao iz grada u svoje odrediste ";
        City::getCityById(package->getDestination())->getInfo();
        cout << endl;
        cout << "- Isporuka ovog paketa je zavrsena!" << endl;
        cout << "- Ukupno je predjeno " << distances[package->getDestination()] << " km" << endl;
        cout << "- Ukupno za naplatu je " << totalPrice << " evra" << endl;
        cout << "--------------------------------------------" << endl;
    }

    cout << "--------------------------------------------" << endl;
    cout << "\t\tZavrsene su sve isporuke..." << endl;
    cout << "--------------------------------------------\n\n" << endl;

    for (auto &it : Path::getPaths())
        it.second->setPathDisabled(false);
}

const int Vehicle::getLocatedAt() const {
    return locatedAt;
}

void Vehicle::setLocatedAt(const int city) {
    if (!City::doesCityExist(city))
        throw UnexpectedBehavior("Greska pri pomeranju vozila " + getName() + " u grad sa id-om: " + to_string(locatedAt) + ", grad ne postoji!");

    bool adequatePathType = false;

    for (auto &map : City::getCityById(locatedAt)->getConnections())
        for (auto &id : map.second)
            if (Path::getPathById(id)->getType() == pathType) {
                adequatePathType = true;
                break;
            }

    if (!adequatePathType)
        throw UnexpectedBehavior("Greska pri pomeranju vozila " + getName() + " u grad sa id-om: " + to_string(locatedAt) + ", grad nema ni jedan put sa tipom " + Path::typeToString(pathType));

    locatedAt = city;
}

void Vehicle::startShipping(Package *package, vector<Vehicle *> vehicles, const int curCity, 
                           unordered_map<int, int> previousCity, unordered_map<int, int> pathToPreviousCity, double *totalPrice) {
    int prevCity = previousCity[curCity];

    if (previousCity[prevCity] != UNDEFINED)
        startShipping(package, vehicles, prevCity, previousCity, pathToPreviousCity, totalPrice);

    Vehicle *suitableVehicle = nullptr;

    for (auto *vehicle : vehicles) {
        if (Path::getPathById(pathToPreviousCity[curCity])->getType() != vehicle->getPathType())
            continue;

        PathSolver pathSolver(vehicle->getLocatedAt(), unordered_set<Path::Type>{vehicle->getPathType()});

        if (!pathSolver.isCityReachable(prevCity))
            continue;

        if (suitableVehicle == nullptr || suitableVehicle->getMaxWeight() < vehicle->getMaxWeight()) {
            suitableVehicle = vehicle;
            if (suitableVehicle->getMaxWeight() >= package->getWeight())
                break;
        }
    }

    cout << "- Paket " << package->getName() << ", tezine " << package->getWeight() << " kg, se trenutno nalazi u gradu ";
    City::getCityById(prevCity)->getInfo();
    cout << endl;
    cout << "- Trenutna cena je: " << *totalPrice << " evra" << endl;
    cout << "- Sledeca destinacija paketa je grad ";
    City::getCityById(curCity)->getInfo();
    cout << endl;
    
    Path *currentPath = Path::getPathById(pathToPreviousCity[curCity]);
    double distance = currentPath->getDistance();
    
    double segmentPrice = suitableVehicle->calculatePrice(distance, package->getWeight(), currentPath->getType());
    
    cout << "- Razdaljina izmedju ova dva grada je " << distance
        << " km i tip veze je " << Path::typeToString(suitableVehicle->getPathType()) << endl;
    cout << "- Cena za ovaj segment: " << segmentPrice << " evra" << endl;  // ✅ DODATO
    cout << "- Saljem vozilo " << suitableVehicle->getName() << " iz grada ";
    City::getCityById(suitableVehicle->getLocatedAt())->getInfo();
    cout << " sa maksimalnim kapacitetom " << suitableVehicle->getMaxWeight()
        << " kg i baznom cenom " << suitableVehicle->getPricePerKM() << " evra po km u grad ";
    City::getCityById(prevCity)->getInfo();
    cout << endl;

    PathSolver pathSolver(prevCity, unordered_set<Path::Type>{});
    unordered_map<int, int> vehiclePreviousCity = pathSolver.getPreviousCity();
    int curLocation = suitableVehicle->getLocatedAt();

    if (curLocation == prevCity) {
        cout << "\t- Vozilo se vec nalazi u gradu ";
        City::getCityById(prevCity)->getInfo();
        cout << endl;
    } else {
        while (curLocation != prevCity) {
            cout << "\t- Pomeram se iz grada ";
            City::getCityById(curLocation)->getInfo();
            cout << " u grad ";
            City::getCityById(vehiclePreviousCity[curLocation])->getInfo();
            cout << endl;
            curLocation = vehiclePreviousCity[curLocation];
        }

        cout << "\t- Vozilo je stiglo u grad ";
        City::getCityById(prevCity)->getInfo();
        cout << endl;
    }

    double weight = package->getWeight();

    if (weight <= suitableVehicle->getMaxWeight()) {
        cout << "- Utovarujem ceo paket tezine " << weight << " kg u vozilo." << endl;
        cout << "\t- Pomeram paket u grad: ";
        City::getCityById(curCity)->getInfo();
        cout << endl;
        cout << "\t- Istovarujem paket u grad ";
        City::getCityById(curCity)->getInfo();
        cout << endl;
        
        cout << "\t- Povecavam ukupnu cenu " << *totalPrice << " evra za "
             << segmentPrice << " evra." << endl;

        *totalPrice += segmentPrice;
    } else {
        cout << "- Paket je tezak " << weight << " kg, a maksimalni kapacitet vozila je "  << suitableVehicle->getMaxWeight()
            << " kg. Paket mora da se preveze u nekoliko tura." << endl;

        while (weight > 0) {
            double toLoad = weight <= suitableVehicle->getMaxWeight() ? weight : suitableVehicle->getMaxWeight();
            weight = weight - toLoad;

            cout << "\t- Utovarujem " << toLoad << " kg paketa u vozilo." << endl;
            cout << "\t- Pomeram turu u grad ";
            City::getCityById(curCity)->getInfo();
            cout << endl;
            cout << "\t- Istovarujem turu u grad ";
            City::getCityById(curCity)->getInfo();
            cout << endl;

            double tourPrice = suitableVehicle->calculatePrice(distance, toLoad, currentPath->getType());
            
            cout << "\t- Povecavam ukupnu cenu " << *totalPrice << " evra za "
                 << tourPrice << " evra." << endl;

            *totalPrice += tourPrice;

            if (weight <= 0) {
                cout << "\t- Zavrsio sam sa svim turama." << endl;
            } else {
                cout << "\t- Ostalo je jos " << weight << " kg paketa da se preveze." << endl;
                cout << "\t- Pomeram se nazad u grad ";
                City::getCityById(prevCity)->getInfo();
                cout << endl;
            }
        }
    }

    suitableVehicle->setLocatedAt(curCity);
}