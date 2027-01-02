#ifndef SCENE_OBJECT_H
#define SCENE_OBJECT_H

#include "MathUtils.h"
#include "GLHelpers.h"

class SceneObject {
protected:
    Vec3 position;
    float rotationY;

public:
    SceneObject() : position(0.0f, 0.0f, 0.0f), rotationY(0.0f) {}
    SceneObject(const Vec3& pos, float rotY = 0.0f) : position(pos), rotationY(rotY) {}
    virtual ~SceneObject() {}

    virtual void init() = 0;
    virtual void update(float dt) = 0;
    virtual void drawOpaque() = 0;
    virtual void drawTransparent() {}
    virtual void interact(const Vec3& playerPos) { (void)playerPos; }

    Vec3 getPosition() const { return position; }
};

inline void drawTexturedBox(float w, float h, float d, float repX = 1.0f, float repY = 1.0f) {
    float hx = w * 0.5f;
    float hy = h * 0.5f;
    float hz = d * 0.5f;

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-hx, -hy, hz);
    glTexCoord2f(repX, 0.0f); glVertex3f( hx, -hy, hz);
    glTexCoord2f(repX, repY); glVertex3f( hx,  hy, hz);
    glTexCoord2f(0.0f, repY); glVertex3f(-hx,  hy, hz);

    glNormal3f(0.0f, 0.0f, -1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f( hx, -hy, -hz);
    glTexCoord2f(repX, 0.0f); glVertex3f(-hx, -hy, -hz);
    glTexCoord2f(repX, repY); glVertex3f(-hx,  hy, -hz);
    glTexCoord2f(0.0f, repY); glVertex3f( hx,  hy, -hz);

    glNormal3f(-1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-hx, -hy, -hz);
    glTexCoord2f(repX, 0.0f); glVertex3f(-hx, -hy,  hz);
    glTexCoord2f(repX, repY); glVertex3f(-hx,  hy,  hz);
    glTexCoord2f(0.0f, repY); glVertex3f(-hx,  hy, -hz);

    glNormal3f(1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f( hx, -hy,  hz);
    glTexCoord2f(repX, 0.0f); glVertex3f( hx, -hy, -hz);
    glTexCoord2f(repX, repY); glVertex3f( hx,  hy, -hz);
    glTexCoord2f(0.0f, repY); glVertex3f( hx,  hy,  hz);

    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-hx,  hy,  hz);
    glTexCoord2f(repX, 0.0f); glVertex3f( hx,  hy,  hz);
    glTexCoord2f(repX, repY); glVertex3f( hx,  hy, -hz);
    glTexCoord2f(0.0f, repY); glVertex3f(-hx,  hy, -hz);

    glNormal3f(0.0f, -1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-hx, -hy, -hz);
    glTexCoord2f(repX, 0.0f); glVertex3f( hx, -hy, -hz);
    glTexCoord2f(repX, repY); glVertex3f( hx, -hy,  hz);
    glTexCoord2f(0.0f, repY); glVertex3f(-hx, -hy,  hz);
    glEnd();
}

#endif
