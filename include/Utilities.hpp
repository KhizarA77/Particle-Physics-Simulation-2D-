#pragma once
#include "Vec3.hpp"
#include "RigidBody.hpp"


inline void integrateSemiImplicitEuler(Vec3& v_pos, Vec3& v_velocity, const Vec3& acceleration, float dt) {
    v_velocity += acceleration * dt;
    v_pos += v_velocity * dt;
}

inline void integrate(RigidBody& body, float dt) {
    if (body.mass <= 0) return;
    Vec3 a = body.forceAccum / body.mass;
    body.velocity += a * dt;
    body.position += body.velocity * dt;
    body.clearForces();
}