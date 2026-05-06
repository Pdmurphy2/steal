#pragma once
#include <vector>
#include "RigidBody.hpp"

//Engine singleton
class Physics{
public:
    Physics();
    
    // Delete copy constructor and assignment operator to prevent duplication
    Physics(const Physics&) = delete;
    Physics& operator=(const Physics&) = delete;
    
    // Delete move constructor and move assignment operator
    Physics(Physics&&) = delete;
    Physics& operator=(Physics&&) = delete;

    static Physics& GetInstance();

    std::vector<RigidBody*> Objects;
    std::vector<RigidBody*> MetalObjects;
    std::vector<RigidBody*> HazardObjects;
    long int frame = 0;

    void AddRigidBody(RigidBody* object);
    void AddMetalObject(RigidBody* object);
    void AddHazardObject(RigidBody* object);
    void Clear();
    void Update(float delta);
};