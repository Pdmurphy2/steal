#include <vector>
#include "Physics.hpp"
#include "RigidBody.hpp"

Physics::Physics() {}

Physics& Physics::GetInstance() {
    static Physics instance; 
    return instance;
}

void Physics::AddRigidBody(RigidBody* object) {
    Objects.push_back(object);
}

void Physics::AddMetalObject(RigidBody* object) {
    MetalObjects.push_back(object);
}

void Physics::AddHazardObject(RigidBody* object) {
    HazardObjects.push_back(object);
}

void Physics::Clear() {
    Objects.clear();
    MetalObjects.clear();
    HazardObjects.clear();
    frame = 0;
}

void Physics::Update(float delta) {
    frame++;
    for (RigidBody* rbp : Objects) {
        if (!rbp->Static) {
            rbp->Update(delta);
        }
    }
}
