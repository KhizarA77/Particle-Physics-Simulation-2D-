#pragma once
#include <cmath>
#include <iostream>
#include "Vec3.hpp"


struct RigidBody {

    Vec3 position;
    Vec3 velocity;
    float mass;
    Vec3 forceAccum;
    float restitution;

    RigidBody(const Vec3& pos, const Vec3& vel, float m, float rest, const Vec3& force = Vec3())
    : position(pos), velocity(vel), mass(m), forceAccum(force), restitution(rest) {}


    void clearForces() {
        forceAccum = Vec3();
    }

    void addForce(const Vec3& f) {
        forceAccum += f;
    }

};