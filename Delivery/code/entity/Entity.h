#ifndef DELIVERY___ENTITY_H
#define DELIVERY___ENTITY_H

#include <iostream>

using namespace std;

class Entity {
public:
    Entity(const string name);
    virtual ~Entity() = default;

    const int getId() const;
    const string getName() const;
    virtual void getInfo() const = 0;
private:
    const int id;
    const string name;
    static int sid;
};



#endif


