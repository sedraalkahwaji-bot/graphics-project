#include "ZoneHarbor.h"
#include "TextureManager.h"
#include "CollisionManager.h"
#include <cmath>

ZoneHarbor::ZoneHarbor()
    : SceneObject(Vec3(22.0f, 0.0f, 24.0f)),
      quad(NULL),
      animTime(0.0f),
      subAngle(0.0f),
      boatAngle(2.2f),
      propAngle(0.0f),
      lighthouseYaw(0.0f),
      cabinDoorOpen(false),
      cabinDoorAngle(0.0f),
      cabinDoorColliderIdx(-1),
      subPos(28.0f, -1.2f, 36.0f),
      subForward(1.0f, 0.0f, 0.0f),
      subHeadingDeg(0.0f) {}

ZoneHarbor::~ZoneHarbor() {
    if (quad) gluDeleteQuadric(quad);
}

void ZoneHarbor::init() {
    quad = gluNewQuadric();
    gluQuadricTexture(quad, GL_TRUE);
    gluQuadricNormals(quad, GLU_SMOOTH);

    gCollisionMgr.addBox(10.3f, 0.0f, 12.3f, 10.9f, 5.0f, 18.7f); // Back wall (-X)
    gCollisionMgr.addBox(10.3f, 0.0f, 12.3f, 16.7f, 5.0f, 12.9f); // North wall (-Z)
    gCollisionMgr.addBox(10.3f, 0.0f, 18.1f, 16.7f, 5.0f, 18.7f); // South wall (+Z)
    gCollisionMgr.addBox(16.1f, 0.0f, 12.3f, 16.7f, 5.0f, 14.5f); // Front-North
    gCollisionMgr.addBox(16.1f, 0.0f, 16.5f, 16.7f, 5.0f, 18.7f); // Front-South

    cabinDoorColliderIdx = gCollisionMgr.addBox(16.1f, 0.0f, 14.5f, 16.7f, 3.8f, 16.5f, true);

    gCollisionMgr.addBox(31.8f, 0.0f, 14.8f, 36.2f, 14.0f, 19.2f);
}

void ZoneHarbor::interact(const Vec3& playerPos) {
    Vec3 doorPos(16.5f, 1.5f, 15.5f);
    if (Vec3::distance(playerPos, doorPos) < 5.5f) {
        cabinDoorOpen = !cabinDoorOpen;
        gCollisionMgr.setBoxActive(cabinDoorColliderIdx, !cabinDoorOpen);
        
    }
}

void ZoneHarbor::update(float dt) {
    animTime += dt;
    subAngle += 0.35f * dt;
    boatAngle -= 0.45f * dt;
    propAngle += 420.0f * dt;
    lighthouseYaw += 55.0f * dt;

    float cx = 29.0f, cz = 41.0f;
    float rx = 14.5f, rz = 6.2f;
    subPos.x = cx + cosf(subAngle) * rx;
    subPos.z = cz + sinf(subAngle) * rz;
    subPos.y = -1.1f + sinf(animTime * 1.6f) * 0.45f;

    float dx = -sinf(subAngle) * rx;
    float dz =  cosf(subAngle) * rz;
    subForward = Vec3(dx, 0.0f, dz).normalized();
    subHeadingDeg = (float)(atan2f(subForward.x, subForward.z) * RAD2DEG);

    float target = cabinDoorOpen ? 95.0f : 0.0f;
    if (cabinDoorAngle < target) {
        cabinDoorAngle += 140.0f * dt;
        if (cabinDoorAngle > target) cabinDoorAngle = target;
    } else if (cabinDoorAngle > target) {
        cabinDoorAngle -= 140.0f * dt;
        if (cabinDoorAngle < target) cabinDoorAngle = target;
    }
}

Vec3 ZoneHarbor::getSubDriverPos() const {
    return subPos + Vec3(0.0f, 2.2f, 0.0f) + subForward * 1.1f;
}

Vec3 ZoneHarbor::getSubDriverLookAt() const {
    return getSubDriverPos() + subForward * 12.0f + Vec3(0.0f, 0.2f, 0.0f);
}

void ZoneHarbor::configureSubSpotlight() const {
    glEnable(GL_LIGHT3);
    Vec3 nose = subPos + subForward * 3.1f + Vec3(0.0f, 0.2f, 0.0f);
    float pos[]  = { nose.x, nose.y, nose.z, 1.0f };
    float dir[]  = { subForward.x, -0.15f, subForward.z };
    float diff[] = { 1.0f, 0.96f, 0.72f, 1.0f };

    glLightfv(GL_LIGHT3, GL_POSITION, pos);
    glLightfv(GL_LIGHT3, GL_SPOT_DIRECTION, dir);
    glLightfv(GL_LIGHT3, GL_DIFFUSE, diff);
    glLightf(GL_LIGHT3, GL_SPOT_CUTOFF, 28.0f);
    glLightf(GL_LIGHT3, GL_SPOT_EXPONENT, 12.0f);
    glLightf(GL_LIGHT3, GL_LINEAR_ATTENUATION, 0.03f);
}

void ZoneHarbor::drawPier() {
    glEnable(GL_TEXTURE_2D);
    gTexMgr.bind(TEX_WOOD);
    glColor3f(0.88f, 0.76f, 0.60f);

    glPushMatrix();
    glTranslatef(22.0f, 0.35f, 24.0f);
    drawTexturedBox(6.2f, 0.3f, 20.4f, 2.0f, 7.0f);
    glPopMatrix();

    gTexMgr.bind(TEX_DARK_WOOD);
    glColor3f(0.75f, 0.60f, 0.45f);
    for (int i = 0; i < 6; ++i) {
        float pz = 15.0f + i * 3.7f;
        for (int side = -1; side <= 1; side += 2) {
            float px = 22.0f + side * 2.85f;
            glPushMatrix();
            glTranslatef(px, -6.0f, pz);
            glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
            gluCylinder(quad, 0.28, 0.24, 7.4, 10, 1);
            glPopMatrix();
        }
    }
    glDisable(GL_TEXTURE_2D);
}

void ZoneHarbor::drawHarborCabinOpaque() {
    glPushMatrix();
    glTranslatef(13.5f, 0.0f, 15.5f);

    glEnable(GL_TEXTURE_2D);
    gTexMgr.bind(TEX_WOOD);
    glColor3f(0.90f, 0.80f, 0.66f);

    glPushMatrix(); glTranslatef(0.0f, 0.08f, 0.0f); drawTexturedBox(6.0f, 0.16f, 6.0f, 2.0f, 2.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(-2.9f, 2.1f, 0.0f); drawTexturedBox(0.25f, 4.0f, 6.0f, 2.0f, 1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(0.0f, 2.1f, -2.9f); drawTexturedBox(6.0f, 4.0f, 0.25f, 2.0f, 1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(0.0f, 0.7f,  2.9f); drawTexturedBox(6.0f, 1.2f, 0.25f, 2.0f, 1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(0.0f, 3.65f, 2.9f); drawTexturedBox(6.0f, 0.9f, 0.25f, 2.0f, 1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(2.9f, 2.1f, -2.0f); drawTexturedBox(0.25f, 4.0f, 2.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(2.9f, 2.1f,  2.0f); drawTexturedBox(0.25f, 4.0f, 2.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(2.9f, 3.65f, 0.0f); drawTexturedBox(0.25f, 0.9f, 2.0f); glPopMatrix();

    gTexMgr.bind(TEX_DARK_WOOD);
    glPushMatrix();
    glTranslatef(2.9f, 1.65f, -1.0f);
    glRotatef(-cabinDoorAngle, 0.0f, 1.0f, 0.0f);
    glTranslatef(0.0f, 0.0f, 1.0f);
    drawTexturedBox(0.18f, 3.1f, 1.95f);
    glPopMatrix();

    gTexMgr.bind(TEX_STRIPES);
    glColor3f(1.0f, 1.0f, 1.0f);
    glPushMatrix();
    glTranslatef(0.0f, 4.25f, 0.0f);
    drawTexturedBox(6.8f, 0.35f, 6.8f, 2.0f, 2.0f);
    glPopMatrix();

    gTexMgr.bind(TEX_DARK_WOOD);
    glColor3f(0.85f, 0.68f, 0.48f);
    glPushMatrix(); glTranslatef(-1.4f, 0.65f, 0.0f); drawTexturedBox(1.4f, 1.1f, 3.2f); glPopMatrix();
    glDisable(GL_TEXTURE_2D);

    glColor3f(0.88f, 0.72f, 0.22f);
    glPushMatrix();
    glTranslatef(-2.72f, 2.4f, 0.0f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    drawSolidTorus(0.08, 0.65, 8, 16);
    glPopMatrix();

    float emit[] = { 0.95f, 0.80f, 0.35f, 1.0f };
    float zero[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT, GL_EMISSION, emit);
    glColor3f(1.0f, 0.92f, 0.55f);
    glPushMatrix(); glTranslatef(-1.2f, 1.45f, -0.8f); drawSolidSphere(0.24, 10, 8); glPopMatrix();
    glMaterialfv(GL_FRONT, GL_EMISSION, zero);

    glPopMatrix();
}

void ZoneHarbor::drawHarborCabinGlass() {
    glPushMatrix();
    glTranslatef(13.5f, 0.0f, 15.5f);
    glColor4f(0.55f, 0.88f, 0.98f, 0.38f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-2.8f, 1.3f, 2.9f);
    glVertex3f( 2.8f, 1.3f, 2.9f);
    glVertex3f( 2.8f, 3.2f, 2.9f);
    glVertex3f(-2.8f, 3.2f, 2.9f);
    glEnd();
    glPopMatrix();
}

void ZoneHarbor::drawLighthouse() {
    glPushMatrix();
    glTranslatef(34.0f, 0.0f, 17.0f);

    glEnable(GL_TEXTURE_2D);
    gTexMgr.bind(TEX_STRIPES);
    glColor3f(1.0f, 1.0f, 1.0f);
    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quad, 2.0, 1.3, 11.5, 16, 4);
    glPopMatrix();
    glDisable(GL_TEXTURE_2D);

    glColor3f(0.28f, 0.32f, 0.38f);
    glPushMatrix();
    glTranslatef(0.0f, 11.5f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quad, 1.7, 1.7, 0.45, 16, 1);
    glPopMatrix();

    float emit[] = { 1.0f, 0.95f, 0.45f, 1.0f };
    float zero[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT, GL_EMISSION, emit);
    glColor3f(1.0f, 0.98f, 0.65f);
    glPushMatrix();
    glTranslatef(0.0f, 12.6f, 0.0f);
    glRotatef(lighthouseYaw, 0.0f, 1.0f, 0.0f);
    drawSolidSphere(0.95, 12, 10);
    glPopMatrix();
    glMaterialfv(GL_FRONT, GL_EMISSION, zero);

    glColor3f(0.85f, 0.22f, 0.22f);
    glPushMatrix();
    glTranslatef(0.0f, 13.5f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quad, 1.5, 0.05, 1.6, 14, 1);
    glPopMatrix();

    glPopMatrix();
}

void ZoneHarbor::drawSubmarineOpaque() {
    glPushMatrix();
    glTranslatef(subPos.x, subPos.y, subPos.z);
    glRotatef(subHeadingDeg, 0.0f, 1.0f, 0.0f);

    glEnable(GL_TEXTURE_2D);
    gTexMgr.bind(TEX_METAL);
    glColor3f(0.98f, 0.82f, 0.14f);
    glPushMatrix();
    glScalef(1.0f, 0.95f, 2.3f);
    gluSphere(quad, 1.55, 18, 14);
    glPopMatrix();

    glColor3f(0.92f, 0.65f, 0.12f);
    glPushMatrix();
    glTranslatef(0.0f, 1.25f, -0.3f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quad, 0.72, 0.62, 1.2, 12, 1);
    glPopMatrix();

    glColor3f(0.85f, 0.35f, 0.15f);
    glPushMatrix(); glTranslatef(0.0f, 0.0f, 0.4f); drawTexturedBox(4.2f, 0.18f, 0.85f); glPopMatrix();
    glDisable(GL_TEXTURE_2D);

    float emit[] = { 1.0f, 0.95f, 0.65f, 1.0f };
    float zero[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT, GL_EMISSION, emit);
    glColor3f(1.0f, 0.98f, 0.8f);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 3.55f);
    drawSolidSphere(0.32, 10, 8);
    glPopMatrix();
    glMaterialfv(GL_FRONT, GL_EMISSION, zero);

    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -3.65f);
    glRotatef(propAngle, 0.0f, 0.0f, 1.0f);
    glColor3f(0.75f, 0.78f, 0.82f);
    drawTexturedBox(1.8f, 0.25f, 0.12f);
    drawTexturedBox(0.25f, 1.8f, 0.12f);
    glPopMatrix();

    glPopMatrix();
}

void ZoneHarbor::drawSubmarineGlass() {
    glPushMatrix();
    glTranslatef(subPos.x, subPos.y, subPos.z);
    glRotatef(subHeadingDeg, 0.0f, 1.0f, 0.0f);
    glColor4f(0.55f, 0.92f, 1.0f, 0.45f);
    glTranslatef(0.0f, 1.05f, 1.2f);
    drawSolidSphere(0.95, 14, 12);
    glPopMatrix();
}

void ZoneHarbor::drawShellBoat() {
    float bx = 11.0f + cosf(boatAngle) * 5.5f;
    float bz = 34.0f + sinf(boatAngle) * 5.5f;
    float by = -0.8f + sinf(animTime * 2.2f) * 0.35f;
    float heading = (float)(atan2f(sinf(boatAngle), -cosf(boatAngle)) * RAD2DEG);

    glPushMatrix();
    glTranslatef(bx, by, bz);
    glRotatef(heading, 0.0f, 1.0f, 0.0f);

    glEnable(GL_TEXTURE_2D);
    gTexMgr.bind(TEX_WOOD);
    glColor3f(0.88f, 0.55f, 0.35f);
    glPushMatrix();
    glScalef(1.1f, 0.7f, 1.8f);
    gluSphere(quad, 1.25, 14, 12);
    glPopMatrix();
    glDisable(GL_TEXTURE_2D);

    glColor3f(0.95f, 0.92f, 0.85f);
    glBegin(GL_TRIANGLES);
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 0.8f,  0.8f);
    glVertex3f(0.0f, 0.8f, -0.8f);
    glVertex3f(0.0f, 3.6f,  0.0f);
    glEnd();

    glPopMatrix();
}

void ZoneHarbor::drawOpaque() {
    drawPier();
    drawHarborCabinOpaque();
    drawLighthouse();
    drawSubmarineOpaque();
    drawShellBoat();
}

void ZoneHarbor::drawTransparent() {
    drawHarborCabinGlass();
    drawSubmarineGlass();
}
