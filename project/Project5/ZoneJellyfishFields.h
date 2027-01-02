#ifndef ZONE_JELLYFISH_FIELDS_H
#define ZONE_JELLYFISH_FIELDS_H

#include "SceneObject.h"
#include <vector>

struct Jellyfish {
    Vec3 basePos;
    float phase;
    float r, g, b;
    float scale;
};

class ZoneJellyfishFields : public SceneObject {
private:
    GLUquadric* quad;
    GLuint coralClusterList;
    float animTime;
    float wheelAngle;
    bool wheelRunning;

    std::vector<Jellyfish> jellies;

    void buildDisplayLists();
    void drawCoralArch();
    void drawFerrisWheel();
    void drawObservationPavilionOpaque();
    void drawObservationPavilionGlass();

public:
    ZoneJellyfishFields();
    virtual ~ZoneJellyfishFields();

    virtual void init();
    virtual void update(float dt);
    virtual void drawOpaque();
    virtual void drawTransparent();
    virtual void interact(const Vec3& playerPos);
};

#endif
