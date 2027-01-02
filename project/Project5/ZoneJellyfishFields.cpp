#include "ZoneJellyfishFields.h"
#include "TextureManager.h"
#include "CollisionManager.h"
#include <cmath>

ZoneJellyfishFields::ZoneJellyfishFields()
    : SceneObject(Vec3(26.0f, 0.0f, -20.0f)),
      quad(NULL),
      coralClusterList(0),
      animTime(0.0f),
      wheelAngle(0.0f),
      wheelRunning(true) {}

ZoneJellyfishFields::~ZoneJellyfishFields() {
    if (coralClusterList) glDeleteLists(coralClusterList, 1);
    if (quad) gluDeleteQuadric(quad);
}

void ZoneJellyfishFields::init() {
    quad = gluNewQuadric();
    gluQuadricTexture(quad, GL_TRUE);
    gluQuadricNormals(quad, GLU_SMOOTH);

    buildDisplayLists();

    gCollisionMgr.addBox(31.2f, 0.0f, -26.2f, 34.8f, 3.0f, -21.8f);

    gCollisionMgr.addBox(16.6f, 0.0f, -16.4f, 23.4f, 4.5f, -15.8f); // Back wall
    gCollisionMgr.addBox(22.8f, 0.0f, -16.4f, 23.4f, 4.5f,  -9.6f); // Right wall

    const float jData[8][6] = {
        {18.0f, 6.0f, -24.0f, 0.0f, 0.98f, 0.38f},
        {24.0f, 7.5f, -28.0f, 1.1f, 0.45f, 0.85f},
        {29.0f, 5.8f, -15.0f, 2.3f, 0.95f, 0.45f},
        {38.0f, 8.2f, -19.0f, 3.0f, 0.72f, 0.35f},
        {21.0f, 9.0f, -31.0f, 4.2f, 0.98f, 0.65f},
        {35.0f, 6.5f, -31.0f, 5.1f, 0.35f, 0.92f},
        {41.0f, 7.0f, -26.0f, 1.8f, 0.96f, 0.35f},
        {26.0f, 10.5f,-21.0f, 2.7f, 0.85f, 0.42f}
    };
    jellies.clear();
    for (int i = 0; i < 8; ++i) {
        Jellyfish jf;
        jf.basePos = Vec3(jData[i][0], jData[i][1], jData[i][2]);
        jf.phase = jData[i][3];
        jf.r = jData[i][4];
        jf.g = jData[i][5];
        jf.b = 0.92f;
        jf.scale = 0.85f + (i % 3) * 0.22f;
        jellies.push_back(jf);
    }
}

void ZoneJellyfishFields::buildDisplayLists() {
    coralClusterList = glGenLists(1);
    glNewList(coralClusterList, GL_COMPILE);
    {
        glEnable(GL_TEXTURE_2D);
        gTexMgr.bind(TEX_CORAL);
        glColor3f(1.0f, 0.85f, 0.92f);

        glPushMatrix();
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        gluCylinder(quad, 0.45, 0.28, 2.6, 10, 2);
        glTranslatef(0.0f, 0.0f, 2.6f);
        drawSolidSphere(0.32, 10, 8);
        glPopMatrix();

        for (int b = 0; b < 3; ++b) {
            glPushMatrix();
            glRotatef(b * 120.0f + 25.0f, 0.0f, 1.0f, 0.0f);
            glTranslatef(0.0f, 0.9f + b * 0.3f, 0.0f);
            glRotatef(42.0f, 1.0f, 0.0f, 0.0f);
            gluCylinder(quad, 0.26, 0.16, 1.5, 8, 1);
            glTranslatef(0.0f, 0.0f, 1.5f);
            drawSolidSphere(0.20, 8, 8);
            glPopMatrix();
        }
        glDisable(GL_TEXTURE_2D);
    }
    glEndList();
}

void ZoneJellyfishFields::interact(const Vec3& playerPos) {
    if (Vec3::distance(playerPos, Vec3(33.0f, 2.0f, -24.0f)) < 14.0f ||
        Vec3::distance(playerPos, Vec3(20.0f, 2.0f, -13.0f)) < 8.0f) {
        wheelRunning = !wheelRunning;
    }
}

void ZoneJellyfishFields::update(float dt) {
    animTime += dt;
    if (wheelRunning) {
        wheelAngle += 28.0f * dt;
        if (wheelAngle > 360.0f) wheelAngle -= 360.0f;
    }
}

void ZoneJellyfishFields::drawCoralArch() {
    glPushMatrix();
    glTranslatef(14.0f, 0.0f, -16.0f);
    glRotatef(-35.0f, 0.0f, 1.0f, 0.0f);

    glEnable(GL_TEXTURE_2D);
    gTexMgr.bind(TEX_CORAL);
    glColor3f(0.95f, 0.52f, 0.65f);

    const int segs = 14;
    const float R = 4.5f;
    for (int i = 0; i < segs; ++i) {
        float a = (float)i * (float)(M_PI / segs);
        float x = cosf(a) * R;
        float y = sinf(a) * R;
        glPushMatrix();
        glTranslatef(x, y, 0.0f);
        drawSolidSphere(0.92, 10, 8);
        glPopMatrix();
    }
    glDisable(GL_TEXTURE_2D);
    glPopMatrix();
}

void ZoneJellyfishFields::drawFerrisWheel() {
    glPushMatrix();
    glTranslatef(33.0f, 0.0f, -24.0f);

    glEnable(GL_TEXTURE_2D);
    gTexMgr.bind(TEX_METAL);
    glColor3f(0.85f, 0.78f, 0.45f);
    for (int side = -1; side <= 1; side += 2) {
        glPushMatrix();
        glTranslatef(0.0f, 0.0f, side * 1.4f);
        glPushMatrix();
        glTranslatef(-2.2f, 3.8f, 0.0f);
        glRotatef(-25.0f, 0.0f, 0.0f, 1.0f);
        drawTexturedBox(0.35f, 8.6f, 0.35f);
        glPopMatrix();
        glPushMatrix();
        glTranslatef( 2.2f, 3.8f, 0.0f);
        glRotatef( 25.0f, 0.0f, 0.0f, 1.0f);
        drawTexturedBox(0.35f, 8.6f, 0.35f);
        glPopMatrix();
        glPopMatrix();
    }
    glDisable(GL_TEXTURE_2D);

    glTranslatef(0.0f, 7.6f, 0.0f);
    glColor3f(0.95f, 0.55f, 0.25f);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -1.6f);
    gluCylinder(quad, 0.32, 0.32, 3.2, 12, 1);
    glPopMatrix();

    glRotatef(wheelAngle, 0.0f, 0.0f, 1.0f);

    glColor3f(0.95f, 0.85f, 0.25f);
    glPushMatrix(); glTranslatef(0.0f, 0.0f, -0.8f); drawSolidTorus(0.14, 5.4, 8, 28); glPopMatrix();
    glPushMatrix(); glTranslatef(0.0f, 0.0f,  0.8f); drawSolidTorus(0.14, 5.4, 8, 28); glPopMatrix();

    const float cabinColors[6][3] = {
        {0.95f, 0.35f, 0.45f}, {0.35f, 0.85f, 0.92f}, {0.98f, 0.78f, 0.22f},
        {0.55f, 0.92f, 0.42f}, {0.82f, 0.45f, 0.95f}, {0.98f, 0.55f, 0.22f}
    };

    for (int i = 0; i < 6; ++i) {
        float ang = i * 60.0f;
        float rad = (float)(ang * DEG2RAD);

        glColor3f(0.85f, 0.88f, 0.92f);
        glPushMatrix();
        glRotatef(ang, 0.0f, 0.0f, 1.0f);
        glPushMatrix(); glTranslatef(2.7f, 0.0f, -0.8f); drawTexturedBox(5.4f, 0.14f, 0.14f); glPopMatrix();
        glPushMatrix(); glTranslatef(2.7f, 0.0f,  0.8f); drawTexturedBox(5.4f, 0.14f, 0.14f); glPopMatrix();
        glPopMatrix();

        glPushMatrix();
        glTranslatef(cosf(rad) * 5.4f, sinf(rad) * 5.4f, 0.0f);
        glRotatef(-wheelAngle, 0.0f, 0.0f, 1.0f); // Keep cabin upright!
        glColor3fv(cabinColors[i]);
        glTranslatef(0.0f, -0.85f, 0.0f);
        drawTexturedBox(1.3f, 1.1f, 1.3f);
        glColor3f(0.95f, 0.95f, 0.95f);
        glTranslatef(0.0f, 0.75f, 0.0f);
        drawTexturedBox(1.5f, 0.18f, 1.5f);
        glPopMatrix();
    }

    glPopMatrix();
}

void ZoneJellyfishFields::drawObservationPavilionOpaque() {
    glPushMatrix();
    glTranslatef(20.0f, 0.0f, -13.0f);

    glEnable(GL_TEXTURE_2D);
    gTexMgr.bind(TEX_WOOD);
    glColor3f(0.92f, 0.82f, 0.68f);
    glPushMatrix();
    glTranslatef(0.0f, 0.12f, 0.0f);
    drawTexturedBox(6.8f, 0.24f, 6.8f, 2.0f, 2.0f);
    glPopMatrix();

    gTexMgr.bind(TEX_DARK_WOOD);
    const float px[4] = {-3.1f, 3.1f, -3.1f, 3.1f};
    const float pz[4] = {-3.1f,-3.1f,  3.1f, 3.1f};
    for (int i = 0; i < 4; ++i) {
        glPushMatrix();
        glTranslatef(px[i], 2.2f, pz[i]);
        drawTexturedBox(0.32f, 4.2f, 0.32f);
        glPopMatrix();
    }

    gTexMgr.bind(TEX_WOOD);
    glPushMatrix(); glTranslatef(0.0f, 0.7f, -3.1f); drawTexturedBox(6.4f, 1.2f, 0.25f); glPopMatrix();
    glPushMatrix(); glTranslatef(3.1f, 0.7f,  0.0f); drawTexturedBox(0.25f, 1.2f, 6.4f); glPopMatrix();

    gTexMgr.bind(TEX_STRIPES);
    glColor3f(1.0f, 1.0f, 1.0f);
    glPushMatrix();
    glTranslatef(0.0f, 4.35f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quad, 5.0, 0.15, 1.6, 4, 1);
    glPopMatrix();

    gTexMgr.bind(TEX_WOOD);
    glColor3f(0.88f, 0.75f, 0.58f);
    glPushMatrix();
    glTranslatef(1.5f, 0.75f, -1.8f);
    drawTexturedBox(2.4f, 1.1f, 1.0f);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(-1.6f, 0.55f, -2.0f);
    drawTexturedBox(2.2f, 0.55f, 0.85f);
    glPopMatrix();
    glDisable(GL_TEXTURE_2D);

    glPushMatrix();
    glTranslatef(2.5f, 0.25f, 1.8f);
    glRotatef(-15.0f, 0.0f, 0.0f, 1.0f);
    glColor3f(0.75f, 0.55f, 0.30f);
    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quad, 0.05, 0.05, 2.2, 8, 1);
    glPopMatrix();
    glTranslatef(0.0f, 2.5f, 0.0f);
    glColor3f(0.95f, 0.45f, 0.65f);
    drawSolidTorus(0.05, 0.42, 8, 14);
    glPopMatrix();

    glPopMatrix();
}

void ZoneJellyfishFields::drawObservationPavilionGlass() {
    glPushMatrix();
    glTranslatef(20.0f, 0.0f, -13.0f);
    glColor4f(0.55f, 0.92f, 0.96f, 0.32f);

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-3.0f, 1.3f, -3.1f);
    glVertex3f( 3.0f, 1.3f, -3.1f);
    glVertex3f( 3.0f, 4.1f, -3.1f);
    glVertex3f(-3.0f, 4.1f, -3.1f);
    glEnd();

    glBegin(GL_QUADS);
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(3.1f, 1.3f, -3.0f);
    glVertex3f(3.1f, 1.3f,  3.0f);
    glVertex3f(3.1f, 4.1f,  3.0f);
    glVertex3f(3.1f, 4.1f, -3.0f);
    glEnd();

    glPopMatrix();
}

void ZoneJellyfishFields::drawOpaque() {
    drawCoralArch();
    drawFerrisWheel();
    drawObservationPavilionOpaque();

    const float coralPos[7][2] = {
        {16, -26}, {22, -32}, {28, -11}, {40, -14}, {43, -28}, {36, -34}, {14, -22}
    };
    for (int i = 0; i < 7; ++i) {
        float cx = coralPos[i][0];
        float cz = coralPos[i][1];
        float cy = CollisionManager::getTerrainHeight(cx, cz);
        glPushMatrix();
        glTranslatef(cx, cy, cz);
        glRotatef(i * 53.0f, 0.0f, 1.0f, 0.0f);
        glScalef(0.85f + (i % 3) * 0.25f, 0.9f + (i % 2) * 0.3f, 0.85f + (i % 3) * 0.25f);
        glCallList(coralClusterList);
        glPopMatrix();
    }
}

void ZoneJellyfishFields::drawTransparent() {
    drawObservationPavilionGlass();

    float zero[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    for (size_t i = 0; i < jellies.size(); ++i) {
        const Jellyfish& jf = jellies[i];
        float bob = sinf(animTime * 2.1f + jf.phase) * 0.9f;
        float driftX = cosf(animTime * 0.7f + jf.phase) * 1.1f;
        float pulse = 1.0f + 0.14f * sinf(animTime * 4.2f + jf.phase);

        float emit[] = { jf.r * 0.45f, jf.g * 0.45f, jf.b * 0.45f, 1.0f };
        glMaterialfv(GL_FRONT, GL_EMISSION, emit);
        glColor4f(jf.r, jf.g, jf.b, 0.58f);

        glPushMatrix();
        glTranslatef(jf.basePos.x + driftX, jf.basePos.y + bob, jf.basePos.z);
        glScalef(jf.scale, jf.scale, jf.scale);

        glPushMatrix();
        glScalef(pulse, 0.72f / pulse, pulse);
        drawSolidSphere(1.0, 14, 12);
        glPopMatrix();

        glLineWidth(2.0f);
        for (int t = 0; t < 5; ++t) {
            float ta = t * (float)(2.0 * M_PI / 5.0);
            float tx = cosf(ta) * 0.45f;
            float tz = sinf(ta) * 0.45f;
            glBegin(GL_LINE_STRIP);
            for (int k = 0; k <= 6; ++k) {
                float ty = -0.25f - k * 0.32f;
                float wave = sinf(animTime * 5.0f + jf.phase + k * 0.7f) * 0.18f;
                glVertex3f(tx + wave, ty, tz + wave * 0.5f);
            }
            glEnd();
        }
        glLineWidth(1.0f);

        glPopMatrix();
    }
    glMaterialfv(GL_FRONT, GL_EMISSION, zero);
}
