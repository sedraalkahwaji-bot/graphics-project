#include "RocketPad.h"
#include "TextureManager.h"
#include "CollisionManager.h"
#include <cmath>

RocketPad::RocketPad()
    : SceneObject(Vec3(6.0f, 0.0f, 2.0f)),
      quad(NULL),
      launched(false),
      flightTime(0.0f),
      rocketPos(6.0f, 1.3f, 2.0f),
      tiltAngleDeg(0.0f),
      sineAmplitude(4.2f),
      sineOmega(2.2f),
      climbSpeed(6.5f),
      trailTimer(0.0f) {}

RocketPad::~RocketPad() {
    if (quad) gluDeleteQuadric(quad);
}

void RocketPad::init() {
    quad = gluNewQuadric();
    gluQuadricTexture(quad, GL_TRUE);
    gluQuadricNormals(quad, GLU_SMOOTH);

    gCollisionMgr.addBox(2.8f, 0.0f, -1.2f, 9.2f, 1.6f, 5.2f);
}

void RocketPad::launch() {
    if (!launched) {
        launched = true;
        flightTime = 0.0f;
        trail.clear();
     
    }
}

void RocketPad::reset() {
    launched = false;
    flightTime = 0.0f;
    rocketPos = Vec3(position.x, 1.3f, position.z);
    tiltAngleDeg = 0.0f;
    trail.clear();
}

void RocketPad::configurePadLight() const {
    glEnable(GL_LIGHT4);
    float pos[]  = { position.x - 4.0f, 6.5f, position.z - 4.0f, 1.0f };
    float dir[]  = { rocketPos.x - pos[0], rocketPos.y - pos[1], rocketPos.z - pos[2] };
    float diff[] = { 1.0f, launched ? 0.55f : 0.85f, launched ? 0.25f : 0.95f, 1.0f };

    glLightfv(GL_LIGHT4, GL_POSITION, pos);
    glLightfv(GL_LIGHT4, GL_SPOT_DIRECTION, dir);
    glLightfv(GL_LIGHT4, GL_DIFFUSE, diff);
    glLightf(GL_LIGHT4, GL_SPOT_CUTOFF, 32.0f);
    glLightf(GL_LIGHT4, GL_SPOT_EXPONENT, 8.0f);
}

void RocketPad::update(float dt) {
    if (launched) {
        flightTime += dt;

        rocketPos.y = 1.3f + climbSpeed * flightTime;
        rocketPos.x = position.x + sineAmplitude * sinf(sineOmega * flightTime);
        rocketPos.z = position.z;

        float dxDt = sineAmplitude * sineOmega * cosf(sineOmega * flightTime);
        tiltAngleDeg = (float)(-atan2f(dxDt, climbSpeed) * RAD2DEG);

        trailTimer += dt;
        if (trailTimer >= 0.06f) {
            trailTimer = 0.0f;
            ExhaustPuff p;
            p.pos = rocketPos + Vec3(0.0f, -0.4f, 0.0f);
            p.life = 1.0f;
            p.radius = 0.45f;
            trail.push_back(p);
        }

        if (rocketPos.y > 60.0f) {
            reset();
        }
    }

    for (size_t i = 0; i < trail.size(); ) {
        trail[i].life -= dt * 0.45f;
        trail[i].radius += dt * 0.65f;
        if (trail[i].life <= 0.0f) {
            trail.erase(trail.begin() + i);
        } else {
            ++i;
        }
    }
}

void RocketPad::drawPadStructure() {
    glPushMatrix();
    glTranslatef(position.x, position.y, position.z);

    glEnable(GL_TEXTURE_2D);
    gTexMgr.bind(TEX_METAL);
    glColor3f(0.75f, 0.78f, 0.82f);
    glPushMatrix();
    glTranslatef(0.0f, 0.6f, 0.0f);
    drawTexturedBox(6.2f, 1.2f, 6.2f, 2.0f, 1.0f);
    glPopMatrix();

    glColor3f(0.88f, 0.32f, 0.22f);
    glPushMatrix();
    glTranslatef(-2.4f, 4.2f, -2.0f);
    drawTexturedBox(0.65f, 7.6f, 0.65f);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(-1.4f, 5.8f, -1.2f);
    drawTexturedBox(2.2f, 0.35f, 0.45f);
    glPopMatrix();
    glDisable(GL_TEXTURE_2D);

    glColor3f(0.96f, 0.80f, 0.12f);
    glPushMatrix();
    glTranslatef(0.0f, 1.24f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    drawSolidTorus(0.14, 1.8, 8, 20);
    glPopMatrix();

    glPopMatrix();
}

void RocketPad::drawRocketBody() {
    glPushMatrix();
    glTranslatef(rocketPos.x, rocketPos.y, rocketPos.z);
    glRotatef(tiltAngleDeg, 0.0f, 0.0f, 1.0f);

    glEnable(GL_TEXTURE_2D);
    gTexMgr.bind(TEX_METAL);
    glColor3f(0.95f, 0.96f, 0.98f);
    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quad, 0.95, 0.92, 4.8, 18, 4);
    glPopMatrix();
    glDisable(GL_TEXTURE_2D);

    glColor3f(0.92f, 0.22f, 0.20f);
    glPushMatrix();
    glTranslatef(0.0f, 4.8f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quad, 0.92, 0.02, 2.2, 18, 2);
    glPopMatrix();

    for (int f = 0; f < 3; ++f) {
        glPushMatrix();
        glRotatef(f * 120.0f, 0.0f, 1.0f, 0.0f);
        glBegin(GL_TRIANGLES);
        glNormal3f(0.0f, 0.0f, 1.0f);
        glVertex3f(0.90f, 0.2f, 0.0f);
        glVertex3f(2.15f, -0.3f, 0.0f);
        glVertex3f(0.90f, 2.1f, 0.0f);
        glEnd();
        glPopMatrix();
    }

    glColor3f(0.32f, 0.35f, 0.40f);
    glPushMatrix();
    glTranslatef(0.0f, -0.45f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quad, 0.65, 0.42, 0.5, 12, 1);
    glPopMatrix();

    glColor3f(0.30f, 0.78f, 0.96f);
    glPushMatrix();
    glTranslatef(0.0f, 3.2f, 0.93f);
    drawSolidSphere(0.35, 12, 10);
    glPopMatrix();

    if (launched) {
        float flameEmit[] = { 1.0f, 0.55f, 0.10f, 1.0f };
        float zero[]      = { 0.0f, 0.0f, 0.0f, 1.0f };
        glMaterialfv(GL_FRONT, GL_EMISSION, flameEmit);
        glColor3f(1.0f, 0.72f, 0.15f);
        glPushMatrix();
        glTranslatef(0.0f, -0.45f, 0.0f);
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        float flicker = 1.8f + 0.5f * sinf(flightTime * 35.0f);
        gluCylinder(quad, 0.55, 0.02, flicker, 12, 1);
        glPopMatrix();
        glMaterialfv(GL_FRONT, GL_EMISSION, zero);
    }

    glPopMatrix();
}

void RocketPad::drawOpaque() {
    drawPadStructure();
    drawRocketBody();
}

void RocketPad::drawTransparent() {
    for (size_t i = 0; i < trail.size(); ++i) {
        glColor4f(0.95f, 0.96f, 1.0f, trail[i].life * 0.52f);
        glPushMatrix();
        glTranslatef(trail[i].pos.x, trail[i].pos.y, trail[i].pos.z);
        drawSolidSphere(trail[i].radius, 8, 8);
        glPopMatrix();
    }
}
