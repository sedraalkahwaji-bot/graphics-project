#ifndef ZONE_HARBOR_H
#define ZONE_HARBOR_H

#include "SceneObject.h"

class ZoneHarbor : public SceneObject {
private:
    GLUquadric* quad;
    float animTime;
    float subAngle;
    float boatAngle;
    float propAngle;
    float lighthouseYaw;

    bool cabinDoorOpen;
    float cabinDoorAngle;
    int cabinDoorColliderIdx;

    Vec3 subPos;
    Vec3 subForward;
    float subHeadingDeg;

    void drawPier();
    void drawHarborCabinOpaque();
    void drawHarborCabinGlass();
    void drawLighthouse();
    void drawSubmarineOpaque();
    void drawSubmarineGlass();
    void drawShellBoat();

public:
    ZoneHarbor();
    virtual ~ZoneHarbor();

    virtual void init();
    virtual void update(float dt);
    virtual void drawOpaque();
    virtual void drawTransparent();
    virtual void interact(const Vec3& playerPos);

    Vec3 getSubDriverPos() const;
    Vec3 getSubDriverLookAt() const;
    void configureSubSpotlight() const;
};

#endif
