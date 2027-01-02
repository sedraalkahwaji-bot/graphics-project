#include "Environment.h"
#include "TextureManager.h"
#include "CollisionManager.h"
#include <cstdlib>
#include <cmath>

Environment::Environment()
    : terrainList(0), rockList(0), kelpList(0), lampList(0), quad(NULL), animTime(0.0f) {}

Environment::~Environment() {
    if (terrainList) glDeleteLists(terrainList, 1);
    if (rockList) glDeleteLists(rockList, 1);
    if (kelpList) glDeleteLists(kelpList, 1);
    if (lampList) glDeleteLists(lampList, 1);
    if (quad) gluDeleteQuadric(quad);
}

void Environment::init() {
    quad = gluNewQuadric();
    gluQuadricTexture(quad, GL_TRUE);
    gluQuadricNormals(quad, GLU_SMOOTH);

    buildDisplayLists();

    bubbles.clear();
    for (int i = 0; i < 75; ++i) {
        Bubble b;
        b.pos.x = -48.0f + (float)(rand() % 96);
        b.pos.z = -40.0f + (float)(rand() % 85);
        b.pos.y = (float)(rand() % 24);
        b.speed = 1.2f + (float)(rand() % 18) * 0.12f;
        b.radius = 0.14f + (float)(rand() % 10) * 0.025f;
        b.phase = (float)(rand() % 628) * 0.01f;
        bubbles.push_back(b);
    }
}

void Environment::buildDisplayLists() {
    terrainList = glGenLists(1);
    glNewList(terrainList, GL_COMPILE);
    {
        const int N = 72;
        const float halfSize = 90.0f;
        const float step = (halfSize * 2.0f) / (float)N;

        glEnable(GL_TEXTURE_2D);
        gTexMgr.bind(TEX_SAND);
        glColor3f(0.95f, 0.95f, 0.90f);

        for (int iz = 0; iz < N; ++iz) {
            float z0 = -halfSize + iz * step;
            float z1 = z0 + step;
            glBegin(GL_TRIANGLE_STRIP);
            for (int ix = 0; ix <= N; ++ix) {
                float x = -halfSize + ix * step;

                float y0 = CollisionManager::getTerrainHeight(x, z0);
                float y1 = CollisionManager::getTerrainHeight(x, z1);

                float hL0 = CollisionManager::getTerrainHeight(x - 1.0f, z0);
                float hR0 = CollisionManager::getTerrainHeight(x + 1.0f, z0);
                float hD0 = CollisionManager::getTerrainHeight(x, z0 - 1.0f);
                float hU0 = CollisionManager::getTerrainHeight(x, z0 + 1.0f);
                Vec3 n0(hL0 - hR0, 2.0f, hD0 - hU0);
                n0 = n0.normalized();

                float hL1 = CollisionManager::getTerrainHeight(x - 1.0f, z1);
                float hR1 = CollisionManager::getTerrainHeight(x + 1.0f, z1);
                float hD1 = CollisionManager::getTerrainHeight(x, z1 - 1.0f);
                float hU1 = CollisionManager::getTerrainHeight(x, z1 + 1.0f);
                Vec3 n1(hL1 - hR1, 2.0f, hD1 - hU1);
                n1 = n1.normalized();

                glNormal3f(n0.x, n0.y, n0.z);
                glTexCoord2f(x * 0.08f, z0 * 0.08f);
                glVertex3f(x, y0, z0);

                glNormal3f(n1.x, n1.y, n1.z);
                glTexCoord2f(x * 0.08f, z1 * 0.08f);
                glVertex3f(x, y1, z1);
            }
            glEnd();
        }
        glDisable(GL_TEXTURE_2D);
    }
    glEndList();

    rockList = glGenLists(1);
    glNewList(rockList, GL_COMPILE);
    {
        glEnable(GL_TEXTURE_2D);
        gTexMgr.bind(TEX_ROCK);
        glColor3f(0.85f, 0.82f, 0.80f);

        glPushMatrix();
        glScalef(1.4f, 0.9f, 1.1f);
        gluSphere(quad, 1.2, 12, 10);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(1.1f, -0.2f, 0.6f);
        glScalef(0.9f, 0.7f, 0.8f);
        gluSphere(quad, 0.85, 10, 8);
        glPopMatrix();

        glDisable(GL_TEXTURE_2D);
    }
    glEndList();

    kelpList = glGenLists(1);
    glNewList(kelpList, GL_COMPILE);
    {
        glColor3f(0.12f, 0.62f, 0.28f);
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= 8; ++i) {
            float y = i * 0.6f;
            float w = 0.22f * (1.0f - (float)i / 10.0f);
            float bend = sinf(i * 0.65f) * 0.25f;
            glNormal3f(0.0f, 0.2f, 1.0f);
            glVertex3f(-w + bend, y, 0.0f);
            glVertex3f( w + bend, y, 0.0f);
        }
        glEnd();
    }
    glEndList();

    lampList = glGenLists(1);
    glNewList(lampList, GL_COMPILE);
    {
        glEnable(GL_TEXTURE_2D);
        gTexMgr.bind(TEX_DARK_WOOD);
        glColor3f(0.85f, 0.75f, 0.55f);
        glPushMatrix();
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        gluCylinder(quad, 0.14, 0.10, 4.5, 10, 2);
        glPopMatrix();
        glDisable(GL_TEXTURE_2D);

        float emit[] = { 0.8f, 0.75f, 0.3f, 1.0f };
        float zero[] = { 0.0f, 0.0f, 0.0f, 1.0f };
        glMaterialfv(GL_FRONT, GL_EMISSION, emit);
        glColor3f(1.0f, 0.95f, 0.6f);
        glPushMatrix();
        glTranslatef(0.0f, 4.65f, 0.0f);
        drawSolidSphere(0.32, 12, 10);
        glPopMatrix();
        glMaterialfv(GL_FRONT, GL_EMISSION, zero);
    }
    glEndList();
}

void Environment::drawSkybox() const {
    glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_FOG);
    glEnable(GL_TEXTURE_2D);
    gTexMgr.bind(TEX_SKY_WATER);
    glColor3f(1.0f, 1.0f, 1.0f);

    float s = 92.0f;
    float hTop = 65.0f;
    float hBot = -16.0f;

    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-s, hBot, -s);
    glTexCoord2f(2.0f, 0.0f); glVertex3f( s, hBot, -s);
    glTexCoord2f(2.0f, 1.0f); glVertex3f( s, hTop, -s);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-s, hTop, -s);

    glTexCoord2f(0.0f, 0.0f); glVertex3f( s, hBot,  s);
    glTexCoord2f(2.0f, 0.0f); glVertex3f(-s, hBot,  s);
    glTexCoord2f(2.0f, 1.0f); glVertex3f(-s, hTop,  s);
    glTexCoord2f(0.0f, 1.0f); glVertex3f( s, hTop,  s);

    glTexCoord2f(0.0f, 0.0f); glVertex3f(-s, hBot,  s);
    glTexCoord2f(2.0f, 0.0f); glVertex3f(-s, hBot, -s);
    glTexCoord2f(2.0f, 1.0f); glVertex3f(-s, hTop, -s);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-s, hTop,  s);

    glTexCoord2f(0.0f, 0.0f); glVertex3f( s, hBot, -s);
    glTexCoord2f(2.0f, 0.0f); glVertex3f( s, hBot,  s);
    glTexCoord2f(2.0f, 1.0f); glVertex3f( s, hTop,  s);
    glTexCoord2f(0.0f, 1.0f); glVertex3f( s, hTop, -s);

    glColor3f(0.35f, 0.85f, 0.95f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-s, hTop, -s);
    glTexCoord2f(1.0f, 0.0f); glVertex3f( s, hTop, -s);
    glTexCoord2f(1.0f, 1.0f); glVertex3f( s, hTop,  s);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-s, hTop,  s);
    glEnd();

    glPopAttrib();
}

void Environment::drawRoads() const {
    glEnable(GL_TEXTURE_2D);
    gTexMgr.bind(TEX_ROAD);
    glColor3f(0.95f, 0.95f, 0.95f);

    float y = 0.04f;
    glNormal3f(0.0f, 1.0f, 0.0f);

    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-46.0f, y, -12.0f);
    glTexCoord2f(0.0f, 12.0f); glVertex3f( 22.0f, y, -12.0f);
    glTexCoord2f(1.0f, 12.0f); glVertex3f( 22.0f, y,  -6.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-46.0f, y,  -6.0f);
    glEnd();

    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-25.0f, y + 0.01f, -6.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-19.0f, y + 0.01f, -6.0f);
    glTexCoord2f(1.0f, 3.0f); glVertex3f(-19.0f, y + 0.01f,  6.0f);
    glTexCoord2f(0.0f, 3.0f); glVertex3f(-25.0f, y + 0.01f,  6.0f);
    glEnd();

    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(19.0f, y + 0.01f, -6.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(25.0f, y + 0.01f, -6.0f);
    glTexCoord2f(1.0f, 4.0f); glVertex3f(25.0f, y + 0.01f, 14.0f);
    glTexCoord2f(0.0f, 4.0f); glVertex3f(19.0f, y + 0.01f, 14.0f);
    glEnd();

    glDisable(GL_TEXTURE_2D);
}

void Environment::update(float dt) {
    animTime += dt;
    for (size_t i = 0; i < bubbles.size(); ++i) {
        bubbles[i].pos.y += bubbles[i].speed * dt;
        if (bubbles[i].pos.y > 26.0f) {
            bubbles[i].pos.y = 0.2f;
        }
    }
}

void Environment::drawOpaque() {
    drawSkybox();
    glCallList(terrainList);
    drawRoads();

    const float rockPos[][2] = {
        {-52, -18}, {-50, 5}, {-38, 22}, {-8, 25}, {44, -2}, {48, -28}, {-2, -38}, {-30, -40}
    };
    for (int i = 0; i < 8; ++i) {
        float rx = rockPos[i][0];
        float rz = rockPos[i][1];
        float ry = CollisionManager::getTerrainHeight(rx, rz);
        glPushMatrix();
        glTranslatef(rx, ry + 0.4f, rz);
        glRotatef(i * 47.0f, 0.0f, 1.0f, 0.0f);
        glCallList(rockList);
        glPopMatrix();
    }

    const float kelpPos[][2] = {
        {-48, -14}, {-45, 10}, {-35, -34}, {8, -32}, {42, -16}, {38, 6}, {-6, 18}, {3, -18}
    };
    for (int i = 0; i < 8; ++i) {
        float kx = kelpPos[i][0];
        float kz = kelpPos[i][1];
        float ky = CollisionManager::getTerrainHeight(kx, kz);
        float sway = sinf(animTime * 1.8f + i) * 7.0f;
        glPushMatrix();
        glTranslatef(kx, ky, kz);
        glRotatef(sway, 0.0f, 0.0f, 1.0f);
        glCallList(kelpList);
        glRotatef(65.0f, 0.0f, 1.0f, 0.0f);
        glScalef(0.85f, 0.85f, 0.85f);
        glCallList(kelpList);
        glPopMatrix();
    }

    const float lampPos[][2] = {
        {-36, -13}, {-20, -13}, {-4, -13}, {12, -13}, {-16, -5}, {17, 4}
    };
    for (int i = 0; i < 6; ++i) {
        glPushMatrix();
        glTranslatef(lampPos[i][0], 0.0f, lampPos[i][1]);
        glCallList(lampList);
        glPopMatrix();
    }
}

void Environment::drawTransparent() {
    glColor4f(0.75f, 0.95f, 1.0f, 0.42f);
    for (size_t i = 0; i < bubbles.size(); ++i) {
        float wobbleX = sinf(animTime * 2.2f + bubbles[i].phase) * 0.25f;
        glPushMatrix();
        glTranslatef(bubbles[i].pos.x + wobbleX, bubbles[i].pos.y, bubbles[i].pos.z);
        drawSolidSphere(bubbles[i].radius, 8, 8);
        glPopMatrix();
    }
}
