#include <vector>
#include "RigidBody.hpp"
#include "Utilities.hpp"
#include "Constants.hpp"

using namespace std;

struct World {

    vector<RigidBody> bodies;
    Vec3 gravity;

    World() : gravity(Vec3(0.0f,-9.81f,0.0f)) {}

    void addBody(const RigidBody& body) {
        bodies.push_back(body);
    }

    void update(float dt) {
        const float circlePixelRadius = 20.0f;                 
        const float radiusMeters = circlePixelRadius / PIXELS_PER_METER;
        const float EPS = 1e-6f;

        for (RigidBody& body : bodies) {
            body.clearForces();
            body.addForce(gravity * body.mass);

            float y0 = body.position.y;
            float v0 = body.velocity.y;
            float acc = body.forceAccum.y / body.mass;

            float tContact = -1.0f;

            if (y0 - radiusMeters >= 0.0f) {
                float A = 0.5f * acc;
                float B = v0;
                float C = (y0 - radiusMeters);
                float disc = B*B - 4.0f*A*C;

                if (fabsf(A) < EPS) {
                    if (fabsf(B) > EPS) {
                        float t = -C / B;
                        if (t >= 0.0f && t <= dt) tContact = t;
                    }
                } else if (disc >= 0.0f) {
                    float s = sqrtf(disc);
                    float t1 = (-B - s) / (2.0f * A);
                    float t2 = (-B + s) / (2.0f * A);
                    if (t1 >= 0.0f && t1 <= dt) tContact = t1;
                    else if (t2 >= 0.0f && t2 <= dt) tContact = t2;
                }
            }

            if (tContact >= 0.0f) {
                float vContact = v0 + acc * tContact;

                float vPost = -vContact * body.restitution;

                float rem = dt - tContact;
                body.position.y = radiusMeters + vPost * rem + 0.5f * acc * rem * rem;
                body.velocity.y = vPost + acc * rem;
            } else {
                integrate(body, dt);
            }

            if (body.position.y - radiusMeters < 0.0f) {
                body.position.y = radiusMeters;
                if (body.velocity.y < 0.0f)
                    body.velocity.y = -body.velocity.y * body.restitution;
            }

            body.position.x += body.velocity.x * dt;
        }
    }

};