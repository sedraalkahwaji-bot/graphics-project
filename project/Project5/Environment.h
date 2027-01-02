#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#include "SceneObject.h"
#include <vector>

struct Bubble {
    Vec3 pos;
    float speed;
    float radius;
    float phase;
};

class Environment : public SceneObject {
private:
    GLuint terrainList;
    GLuint rockList;
    GLuint kelpList;
    GLuint lampList;
    GLUquadric* quad;
    float animTime;

    std::vector<Bubble> bubbles;

    void buildDisplayLists();
    void drawSkybox() const;
    void drawRoads() const;

public:
    Environment();
    virtual ~Environment();

    virtual void init();
    virtual void update(float dt);
    virtual void drawOpaque();
    virtual void drawTransparent();
};

#endif
