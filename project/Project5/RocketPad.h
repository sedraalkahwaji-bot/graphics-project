#ifndef ROCKET_PAD_H
#define ROCKET_PAD_H

#include "SceneObject.h"
#include <vector>

struct ExhaustPuff {
    Vec3 pos;
    float life;
    float radius;
};

class RocketPad : public SceneObject {
private:
    GLUquadric* quad;
    bool launched;
    float flightTime;

    Vec3 rocketPos;
    float tiltAngleDeg;
    float sineAmplitude;
    float sineOmega;
    float climbSpeed;

    std::vector<ExhaustPuff> trail;
    float trailTimer;

    void drawPadStructure();
    void drawRocketBody();

public:
    RocketPad();
    virtual ~RocketPad();

    virtual void init();
    virtual void update(float dt);
    virtual void drawOpaque();
    virtual void drawTransparent();

    void launch();
    void reset();
    bool isLaunched() const { return launched; }
    void configurePadLight() const;
};

#endif
