#pragma once
#include <vector>
#include "RigidBody.hpp"

class Physics;
class RigidBody;

//Engine singleton
class Physics{
public:
    Physics() {}

    // Delete copy constructor and assignment operator to prevent duplication
    Physics(const Physics&) = delete;
    Physics& operator=(const Physics&) = delete;
    
    // Delete move constructor and move assignment operator
    Physics(Physics&&) = delete;
    Physics& operator=(Physics&&) = delete;

    static Physics& GetInstance() {
        static Physics instance; 
        return instance;
    }

    void AddRigidBody(RigidBody* object) {
        Objects.push_back(object);
    }

    std::vector<RigidBody*> Objects;
};