#include "ZoneResidential.h"
#include "TextureManager.h"
#include "CollisionManager.h"
#include <cmath>

ZoneResidential::ZoneResidential()
    : SceneObject(Vec3(-28.0f, 0.0f, -25.0f)),
      quad(NULL),
      doorAngle(0.0f),
      doorOpen(false),
      doorColliderIdx(-1),
      interiorLightOn(true),
      vaneAngle(0.0f) {}

ZoneResidential::~ZoneResidential() {
    if (quad) gluDeleteQuadric(quad);
}

void ZoneResidential::init() {
    quad = gluNewQuadric();
    gluQuadricTexture(quad, GL_TRUE);
    gluQuadricNormals(quad, GLU_SMOOTH);

    gCollisionMgr.addBox(-33.5f, 0.0f, -30.5f, -22.5f, 12.0f, -29.6f); // Back
    gCollisionMgr.addBox(-33.5f, 0.0f, -30.5f, -32.6f, 12.0f, -19.5f); // Left
    gCollisionMgr.addBox(-23.4f, 0.0f, -30.5f, -22.5f, 12.0f, -19.5f); // Right
    gCollisionMgr.addBox(-33.5f, 0.0f, -20.4f, -29.4f, 12.0f, -19.5f); // Front-Left
    gCollisionMgr.addBox(-26.6f, 0.0f, -20.4f, -22.5f, 12.0f, -19.5f); // Front-Right

    doorColliderIdx = gCollisionMgr.addBox(-29.4f, 0.0f, -20.4f, -26.6f, 4.2f, -19.5f, true);

    gCollisionMgr.addBox(-46.2f, 0.0f, -29.2f, -37.8f, 5.0f, -20.8f);

    gCollisionMgr.addBox(-17.8f, 0.0f, -28.8f, -10.2f, 12.0f, -21.2f);
}

void ZoneResidential::toggleInteriorLight() {
    interiorLightOn = !interiorLightOn;
}

void ZoneResidential::configureInteriorLight() const {
    if (interiorLightOn) {
        glEnable(GL_LIGHT1);
        float pos[]  = { -28.0f, 6.2f, -25.0f, 1.0f }; // Point light inside Pineapple
        float diff[] = { 1.0f, 0.85f, 0.55f, 1.0f };
        float amb[]  = { 0.25f, 0.20f, 0.12f, 1.0f };
        glLightfv(GL_LIGHT1, GL_POSITION, pos);
        glLightfv(GL_LIGHT1, GL_DIFFUSE, diff);
        glLightfv(GL_LIGHT1, GL_AMBIENT, amb);
        glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION, 1.0f);
        glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, 0.07f);
        glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0.015f);
    } else {
        glDisable(GL_LIGHT1);
    }
}

void ZoneResidential::interact(const Vec3& playerPos) {
    Vec3 doorPos(-28.0f, 1.8f, -20.0f);
    if (Vec3::distance(playerPos, doorPos) < 6.0f) {
        doorOpen = !doorOpen;
        gCollisionMgr.setBoxActive(doorColliderIdx, !doorOpen);
      
    }
}

void ZoneResidential::update(float dt) {
    float target = doorOpen ? 95.0f : 0.0f;
    if (doorAngle < target) {
        doorAngle += 140.0f * dt;
        if (doorAngle > target) doorAngle = target;
    } else if (doorAngle > target) {
        doorAngle -= 140.0f * dt;
        if (doorAngle < target) doorAngle = target;
    }
    vaneAngle += 35.0f * dt;
}

void ZoneResidential::drawPineappleHouseOpaque() {
    glPushMatrix();
    glTranslatef(-28.0f, 0.0f, -25.0f);

    glEnable(GL_TEXTURE_2D);
    gTexMgr.bind(TEX_ROCK);
    glColor3f(0.82f, 0.80f, 0.78f);
    for (int i = 0; i < 4; ++i) {
        glPushMatrix();
        glTranslatef(0.0f, 0.06f, 6.5f + i * 1.9f);
        drawTexturedBox(2.2f, 0.12f, 1.1f);
        glPopMatrix();
    }

    gTexMgr.bind(TEX_PINEAPPLE);
    glColor3f(1.0f, 0.96f, 0.88f);

    const int segs = 16;
    const int stacks = 8;
    const float maxH = 11.5f;

    for (int st = 0; st < stacks; ++st) {
        float t0 = (float)st / (float)stacks;
        float t1 = (float)(st + 1) / (float)stacks;
        float y0 = t0 * maxH;
        float y1 = t1 * maxH;

        float r0 = 5.4f * sinf(0.32f + t0 * 2.35f) + 1.1f;
        float r1 = 5.4f * sinf(0.32f + t1 * 2.35f) + 1.1f;
        if (st == 0) r0 = 5.5f;
        if (st == stacks - 1) r1 = 1.2f;

        for (int i = 0; i < segs; ++i) {
            float a0 = (float)i * (float)(2.0 * M_PI / segs);
            float a1 = (float)(i + 1) * (float)(2.0 * M_PI / segs);
            float midA = (a0 + a1) * 0.5f;

            bool isDoorGap = (st < 3) && (fabsf(midA - (float)(M_PI * 0.5)) < 0.35f);
            bool isWindowGap = (st == 3) && (fabsf(midA - (float)(M_PI * 0.25)) < 0.25f || fabsf(midA - (float)(M_PI * 0.75)) < 0.25f);
            if (isDoorGap || isWindowGap) continue;

            float x00 = cosf(a0) * r0, z00 = sinf(a0) * r0;
            float x10 = cosf(a1) * r0, z10 = sinf(a1) * r0;
            float x11 = cosf(a1) * r1, z11 = sinf(a1) * r1;
            float x01 = cosf(a0) * r1, z01 = sinf(a0) * r1;

            float u0 = (float)i / (float)segs * 4.0f;
            float u1 = (float)(i + 1) / (float)segs * 4.0f;

            glBegin(GL_QUADS);
            glNormal3f(cosf(a0), 0.15f, sinf(a0));
            glTexCoord2f(u0, t0 * 3.0f); glVertex3f(x00, y0, z00);
            glNormal3f(cosf(a1), 0.15f, sinf(a1));
            glTexCoord2f(u1, t0 * 3.0f); glVertex3f(x10, y0, z10);
            glNormal3f(cosf(a1), 0.15f, sinf(a1));
            glTexCoord2f(u1, t1 * 3.0f); glVertex3f(x11, y1, z11);
            glNormal3f(cosf(a0), 0.15f, sinf(a0));
            glTexCoord2f(u0, t1 * 3.0f); glVertex3f(x01, y1, z01);
            glEnd();
        }
    }
    glDisable(GL_TEXTURE_2D);

    glColor3f(0.16f, 0.68f, 0.24f);
    for (int i = 0; i < 10; ++i) {
        glPushMatrix();
        glTranslatef(0.0f, 11.2f, 0.0f);
        glRotatef(i * 36.0f, 0.0f, 1.0f, 0.0f);
        glRotatef(26.0f + (i % 2) * 14.0f, 1.0f, 0.0f, 0.0f);
        glBegin(GL_TRIANGLES);
        glNormal3f(0.0f, 0.5f, 1.0f);
        glVertex3f(-0.75f, 0.0f, 0.0f);
        glVertex3f( 0.75f, 0.0f, 0.0f);
        glVertex3f( 0.0f, 4.2f, 0.4f);
        glEnd();
        glPopMatrix();
    }

    glEnable(GL_TEXTURE_2D);
    gTexMgr.bind(TEX_METAL);
    glColor3f(0.55f, 0.68f, 0.85f);
    glPushMatrix(); glTranslatef(-1.55f, 2.1f, 5.45f); drawTexturedBox(0.35f, 4.3f, 0.5f); glPopMatrix();
    glPushMatrix(); glTranslatef( 1.55f, 2.1f, 5.45f); drawTexturedBox(0.35f, 4.3f, 0.5f); glPopMatrix();
    glPushMatrix(); glTranslatef( 0.0f,  4.35f, 5.45f); drawTexturedBox(3.45f, 0.4f, 0.5f); glPopMatrix();

    glPushMatrix();
    glTranslatef(-1.38f, 2.1f, 5.45f);
    glRotatef(-doorAngle, 0.0f, 1.0f, 0.0f);
    glTranslatef(1.38f, 0.0f, 0.0f);
    glColor3f(0.42f, 0.58f, 0.78f);
    drawTexturedBox(2.72f, 4.1f, 0.22f);
    glColor3f(0.85f, 0.72f, 0.25f);
    glTranslatef(0.75f, 0.0f, 0.18f);
    drawSolidTorus(0.06, 0.28, 8, 14);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(4.5f, 8.2f, 0.0f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    glColor3f(0.65f, 0.70f, 0.78f);
    gluCylinder(quad, 0.35, 0.35, 1.8, 12, 2);
    glTranslatef(0.0f, 0.0f, 1.8f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quad, 0.35, 0.45, 2.0, 12, 2);
    glPopMatrix();

    glDisable(GL_TEXTURE_2D);

    drawPineappleHouseInterior();

    glPopMatrix();
}

void ZoneResidential::drawPineappleHouseInterior() {
    glEnable(GL_TEXTURE_2D);
    gTexMgr.bind(TEX_WOOD);
    glColor3f(0.95f, 0.88f, 0.78f);
    glPushMatrix();
    glTranslatef(0.0f, 0.08f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluDisk(quad, 0.0, 5.4, 24, 1);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 6.6f, 0.0f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    gluDisk(quad, 0.0, 5.2, 20, 1);
    glPopMatrix();

    glDisable(GL_TEXTURE_2D);
    glPushMatrix();
    glTranslatef(-2.2f, 0.55f, -2.5f);
    glRotatef(25.0f, 0.0f, 1.0f, 0.0f);
    glColor3f(0.88f, 0.35f, 0.22f);
    drawTexturedBox(3.0f, 0.85f, 1.2f);
    glTranslatef(0.0f, 0.75f, -0.45f);
    drawTexturedBox(3.0f, 0.9f, 0.35f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(2.4f, 0.85f, -1.6f);
    glRotatef(-35.0f, 0.0f, 1.0f, 0.0f);
    glColor3f(0.55f, 0.42f, 0.22f);
    drawTexturedBox(1.4f, 1.2f, 1.0f);
    float tvEmit[] = { 0.2f, 0.65f, 0.85f, 1.0f };
    float zero[]   = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT, GL_EMISSION, tvEmit);
    glColor3f(0.45f, 0.88f, 0.98f);
    glTranslatef(0.0f, 0.05f, 0.52f);
    drawTexturedBox(1.05f, 0.78f, 0.05f);
    glMaterialfv(GL_FRONT, GL_EMISSION, zero);
    glPopMatrix();

    glEnable(GL_TEXTURE_2D);
    gTexMgr.bind(TEX_DARK_WOOD);
    glColor3f(0.85f, 0.72f, 0.55f);
    glPushMatrix();
    glTranslatef(-0.2f, 0.45f, -0.6f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quad, 0.2, 0.2, 0.65, 10, 1);
    glTranslatef(0.0f, 0.0f, 0.65f);
    gluDisk(quad, 0.0, 0.95, 16, 1);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-3.8f, 0.0f, 1.2f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    glPushMatrix(); glTranslatef(-0.45f, 3.2f, 0.0f); drawTexturedBox(0.12f, 6.4f, 0.12f); glPopMatrix();
    glPushMatrix(); glTranslatef( 0.45f, 3.2f, 0.0f); drawTexturedBox(0.12f, 6.4f, 0.12f); glPopMatrix();
    for (int r = 1; r <= 9; ++r) {
        glPushMatrix();
        glTranslatef(0.0f, r * 0.65f, 0.0f);
        drawTexturedBox(0.9f, 0.1f, 0.1f);
        glPopMatrix();
    }
    glPopMatrix();
    glDisable(GL_TEXTURE_2D);

    glPushMatrix();
    glTranslatef(0.0f, 6.2f, 0.0f);
    glColor3f(0.3f, 0.3f, 0.35f);
    glPushMatrix();
    glTranslatef(0.0f, 0.25f, 0.0f);
    drawTexturedBox(0.08f, 0.5f, 0.08f);
    glPopMatrix();

    if (interiorLightOn) {
        float lampEmit[] = { 1.0f, 0.9f, 0.45f, 1.0f };
        glMaterialfv(GL_FRONT, GL_EMISSION, lampEmit);
        glColor3f(1.0f, 0.96f, 0.72f);
    } else {
        glColor3f(0.35f, 0.35f, 0.38f);
    }
    drawSolidSphere(0.38, 12, 10);
   
    glMaterialfv(GL_FRONT, GL_EMISSION, zero);
    glPopMatrix();
}

void ZoneResidential::drawPineappleHouseGlass() {
    glPushMatrix();
    glTranslatef(-28.0f, 0.0f, -25.0f);

    const float angles[2] = { (float)(M_PI * 0.25), (float)(M_PI * 0.75) };
    for (int i = 0; i < 2; ++i) {
        float r = 6.25f;
        float wx = cosf(angles[i]) * r;
        float wz = sinf(angles[i]) * r;
        glPushMatrix();
        glTranslatef(wx, 5.1f, wz);
        glRotatef((i == 0) ? 45.0f : -45.0f, 0.0f, 1.0f, 0.0f);

        glColor4f(0.45f, 0.85f, 0.98f, 0.42f);
        gluDisk(quad, 0.0, 1.1, 18, 1);

        glColor4f(0.45f, 0.55f, 0.72f, 0.95f);
        drawSolidTorus(0.14, 1.12, 8, 18);
        glPopMatrix();
    }

    glPopMatrix();
}

void ZoneResidential::drawPatricksRock() {
    glPushMatrix();
    glTranslatef(-42.0f, 0.0f, -25.0f);

    glEnable(GL_TEXTURE_2D);
    gTexMgr.bind(TEX_ROCK);
    glColor3f(0.62f, 0.48f, 0.44f);

    glPushMatrix();
    glScalef(1.0f, 0.85f, 1.0f);
    gluSphere(quad, 4.0, 18, 14);
    glPopMatrix();
    glDisable(GL_TEXTURE_2D);

    glPushMatrix();
    glTranslatef(0.0f, 3.4f, 0.0f);
    glColor3f(0.85f, 0.76f, 0.38f);
    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quad, 0.12, 0.10, 2.2, 8, 1);
    glPopMatrix();
    glTranslatef(0.0f, 2.0f, 0.0f);
    glRotatef(vaneAngle, 0.0f, 1.0f, 0.0f);
    drawTexturedBox(2.2f, 0.16f, 0.16f);
    glPopMatrix();

    glPopMatrix();
}

void ZoneResidential::drawSquidwardsHouse() {
    glPushMatrix();
    glTranslatef(-14.0f, 0.0f, -25.0f);

    glEnable(GL_TEXTURE_2D);
    gTexMgr.bind(TEX_MOAI);
    glColor3f(0.68f, 0.78f, 0.85f);

    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quad, 3.6, 2.9, 10.8, 18, 4);
    glTranslatef(0.0f, 0.0f, 10.8f);
    gluDisk(quad, 0.0, 2.9, 18, 1);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 5.8f, 3.4f);
    drawTexturedBox(1.3f, 3.8f, 1.3f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 8.1f, 3.2f);
    drawTexturedBox(4.8f, 1.0f, 1.2f);
    glPopMatrix();

    glPushMatrix(); glTranslatef(-3.5f, 5.8f, 0.0f); drawTexturedBox(0.9f, 3.4f, 1.4f); glPopMatrix();
    glPushMatrix(); glTranslatef( 3.5f, 5.8f, 0.0f); drawTexturedBox(0.9f, 3.4f, 1.4f); glPopMatrix();

    gTexMgr.bind(TEX_WOOD);
    glColor3f(0.88f, 0.72f, 0.55f);
    glPushMatrix();
    glTranslatef(0.0f, 1.85f, 3.55f);
    drawTexturedBox(1.8f, 3.5f, 0.25f);
    glPopMatrix();
    glDisable(GL_TEXTURE_2D);

    glColor3f(0.25f, 0.65f, 0.85f);
    glPushMatrix(); glTranslatef(-1.4f, 6.7f, 3.25f); drawSolidTorus(0.12, 0.65, 8, 14); glPopMatrix();
    glPushMatrix(); glTranslatef( 1.4f, 6.7f, 3.25f); drawSolidTorus(0.12, 0.65, 8, 14); glPopMatrix();

    glPopMatrix();
}

void ZoneResidential::drawOpaque() {
    drawPineappleHouseOpaque();
    drawPatricksRock();
    drawSquidwardsHouse();
}

void ZoneResidential::drawTransparent() {
    drawPineappleHouseGlass();
}
