#ifndef ZONE_RESIDENTIAL_H
#define ZONE_RESIDENTIAL_H

#include "SceneObject.h"

class ZoneResidential : public SceneObject {
private:
    GLUquadric* quad;
    float doorAngle;
    bool doorOpen;
    int doorColliderIdx;
    bool interiorLightOn;
    float vaneAngle;

    void drawPineappleHouseOpaque();
    void drawPineappleHouseInterior();
    void drawPineappleHouseGlass();
    void drawPatricksRock();
    void drawSquidwardsHouse();

public:
    ZoneResidential();
    virtual ~ZoneResidential();

    virtual void init();
    virtual void update(float dt);
    virtual void drawOpaque();
    virtual void drawTransparent();
    virtual void interact(const Vec3& playerPos);

    void toggleInteriorLight();
    bool isInteriorLightOn() const { return interiorLightOn; }
    void configureInteriorLight() const;
};

#endif
