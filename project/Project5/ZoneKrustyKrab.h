#ifndef ZONE_KRUSTY_KRAB_H
#define ZONE_KRUSTY_KRAB_H

#include "SceneObject.h"

class ZoneKrustyKrab : public SceneObject {
private:
    GLUquadric* quad;
    GLuint tableList;
    float doorAngle;
    bool doorOpen;
    int doorColliderIdx;
    float fanAngle;
    Vec3 cachedPlayerPos;

    void buildDisplayLists();
    void drawExteriorPlaza();
    void drawBuildingShell();
    void drawInteriorFurniture(bool reflectedPass);
    void drawMirrorWithStencil();

public:
    ZoneKrustyKrab();
    virtual ~ZoneKrustyKrab();

    virtual void init();
    virtual void update(float dt);
    virtual void drawOpaque();
    virtual void drawTransparent();
    virtual void interact(const Vec3& playerPos);

    void setPlayerPosForMirror(const Vec3& p) { cachedPlayerPos = p; }
    void configureInteriorLight() const;
};

#endif
