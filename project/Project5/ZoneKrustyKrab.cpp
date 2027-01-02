#include "ZoneKrustyKrab.h"
#include "TextureManager.h"
#include "CollisionManager.h"
#include <cmath>

ZoneKrustyKrab::ZoneKrustyKrab()
    : SceneObject(Vec3(-22.0f, 0.0f, 12.0f)),
      quad(NULL),
      tableList(0),
      doorAngle(0.0f),
      doorOpen(false),
      doorColliderIdx(-1),
      fanAngle(0.0f),
      cachedPlayerPos(0.0f, 2.0f, 0.0f) {}

ZoneKrustyKrab::~ZoneKrustyKrab() {
    if (tableList) glDeleteLists(tableList, 1);
    if (quad) gluDeleteQuadric(quad);
}

void ZoneKrustyKrab::init() {
    quad = gluNewQuadric();
    gluQuadricTexture(quad, GL_TRUE);
    gluQuadricNormals(quad, GLU_SMOOTH);

    buildDisplayLists();

    gCollisionMgr.addBox(-31.4f, 0.0f, 17.6f, -12.6f, 9.0f, 18.4f); // Back wall (+Z)
    gCollisionMgr.addBox(-31.4f, 0.0f,  5.6f, -30.6f, 9.0f, 18.4f); // Left wall (-X)
    gCollisionMgr.addBox(-13.4f, 0.0f,  5.6f, -12.6f, 9.0f, 18.4f); // Right wall (+X)
    gCollisionMgr.addBox(-31.4f, 0.0f,  5.6f, -24.2f, 9.0f,  6.4f); // Front-Left glass wall
    gCollisionMgr.addBox(-19.8f, 0.0f,  5.6f, -12.6f, 9.0f,  6.4f); // Front-Right glass wall

    doorColliderIdx = gCollisionMgr.addBox(-24.2f, 0.0f, 5.6f, -19.8f, 4.2f, 6.4f, true);
}

void ZoneKrustyKrab::buildDisplayLists() {
    tableList = glGenLists(1);
    glNewList(tableList, GL_COMPILE);
    {
        glEnable(GL_TEXTURE_2D);
        gTexMgr.bind(TEX_WOOD);
        glColor3f(0.92f, 0.80f, 0.65f);

        glPushMatrix();
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        gluCylinder(quad, 0.75, 0.82, 1.25, 14, 2);
        glTranslatef(0.0f, 0.0f, 1.25f);
        gluDisk(quad, 0.0, 1.05, 14, 1);
        glPopMatrix();

        for (int s = -1; s <= 1; s += 2) {
            glPushMatrix();
            glTranslatef(s * 1.45f, 0.0f, 0.0f);
            glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
            gluCylinder(quad, 0.42, 0.42, 0.72, 12, 1);
            glTranslatef(0.0f, 0.0f, 0.72f);
            gluDisk(quad, 0.0, 0.45, 12, 1);
            glPopMatrix();
        }
        glDisable(GL_TEXTURE_2D);
    }
    glEndList();
}

void ZoneKrustyKrab::configureInteriorLight() const {
    glEnable(GL_LIGHT2);
    float pos[]  = { -22.0f, 6.8f, 12.0f, 1.0f };
    float diff[] = { 1.0f, 0.92f, 0.75f, 1.0f };
    float amb[]  = { 0.22f, 0.20f, 0.16f, 1.0f };
    glLightfv(GL_LIGHT2, GL_POSITION, pos);
    glLightfv(GL_LIGHT2, GL_DIFFUSE, diff);
    glLightfv(GL_LIGHT2, GL_AMBIENT, amb);
    glLightf(GL_LIGHT2, GL_CONSTANT_ATTENUATION, 1.0f);
    glLightf(GL_LIGHT2, GL_LINEAR_ATTENUATION, 0.045f);
    glLightf(GL_LIGHT2, GL_QUADRATIC_ATTENUATION, 0.008f);
}

void ZoneKrustyKrab::interact(const Vec3& playerPos) {
    Vec3 entrance(-22.0f, 1.8f, 6.0f);
    if (Vec3::distance(playerPos, entrance) < 6.5f) {
        doorOpen = !doorOpen;
        gCollisionMgr.setBoxActive(doorColliderIdx, !doorOpen);
       
    }
}

void ZoneKrustyKrab::update(float dt) {
    fanAngle += 180.0f * dt;
    if (fanAngle > 360.0f) fanAngle -= 360.0f;

    float target = doorOpen ? 90.0f : 0.0f;
    if (doorAngle < target) {
        doorAngle += 150.0f * dt;
        if (doorAngle > target) doorAngle = target;
    } else if (doorAngle > target) {
        doorAngle -= 150.0f * dt;
        if (doorAngle < target) doorAngle = target;
    }
}

void ZoneKrustyKrab::drawExteriorPlaza() {
    const float patioX[2] = { -28.5f, -15.5f };
    for (int i = 0; i < 2; ++i) {
        glPushMatrix();
        glTranslatef(patioX[i], 0.0f, 2.2f);
        glCallList(tableList);

        glColor3f(0.85f, 0.85f, 0.88f);
        glPushMatrix();
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        gluCylinder(quad, 0.08, 0.08, 3.2, 8, 1);
        glPopMatrix();

        glEnable(GL_TEXTURE_2D);
        gTexMgr.bind(TEX_STRIPES);
        glColor3f(1.0f, 1.0f, 1.0f);
        glPushMatrix();
        glTranslatef(0.0f, 3.2f, 0.0f);
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        gluCylinder(quad, 2.0, 0.05, 0.85, 12, 1);
        glPopMatrix();
        glDisable(GL_TEXTURE_2D);

        glPopMatrix();
    }

    glPushMatrix();
    glTranslatef(-13.0f, 0.0f, 1.5f);
    glEnable(GL_TEXTURE_2D);
    gTexMgr.bind(TEX_DARK_WOOD);
    glColor3f(0.8f, 0.7f, 0.55f);
    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quad, 0.22, 0.18, 6.2, 10, 1);
    glPopMatrix();
    glDisable(GL_TEXTURE_2D);

    glColor3f(0.95f, 0.88f, 0.72f);
    glPushMatrix();
    glTranslatef(0.0f, 6.6f, 0.0f);
    glScalef(1.5f, 1.1f, 0.35f);
    drawSolidSphere(1.4, 14, 12);
    glPopMatrix();
    glPopMatrix();
}

void ZoneKrustyKrab::drawBuildingShell() {
    glPushMatrix();
    glTranslatef(-22.0f, 0.0f, 12.0f);

    glEnable(GL_TEXTURE_2D);
    gTexMgr.bind(TEX_CHECKER);
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-9.0f, 0.06f, -6.0f);
    glTexCoord2f(6.0f, 0.0f); glVertex3f( 9.0f, 0.06f, -6.0f);
    glTexCoord2f(6.0f, 4.0f); glVertex3f( 9.0f, 0.06f,  6.0f);
    glTexCoord2f(0.0f, 4.0f); glVertex3f(-9.0f, 0.06f,  6.0f);
    glEnd();

    gTexMgr.bind(TEX_WOOD);
    glColor3f(0.88f, 0.72f, 0.52f);

    glPushMatrix(); glTranslatef(0.0f, 2.75f, 5.9f); drawTexturedBox(18.0f, 5.5f, 0.35f, 4.0f, 2.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(-8.9f, 2.75f, 0.0f); drawTexturedBox(0.35f, 5.5f, 12.0f, 3.0f, 2.0f); glPopMatrix();
    glPushMatrix(); glTranslatef( 8.9f, 2.75f, 0.0f); drawTexturedBox(0.35f, 5.5f, 12.0f, 3.0f, 2.0f); glPopMatrix();

    glPushMatrix(); glTranslatef(-5.6f, 0.55f, -5.9f); drawTexturedBox(6.8f, 1.1f, 0.35f, 2.0f, 1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef( 5.6f, 0.55f, -5.9f); drawTexturedBox(6.8f, 1.1f, 0.35f, 2.0f, 1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(-2.25f, 2.75f, -5.9f); drawTexturedBox(0.35f, 5.5f, 0.4f); glPopMatrix();
    glPushMatrix(); glTranslatef( 2.25f, 2.75f, -5.9f); drawTexturedBox(0.35f, 5.5f, 0.4f); glPopMatrix();
    glPushMatrix(); glTranslatef( 0.0f,  4.85f, -5.9f); drawTexturedBox(18.2f, 1.3f, 0.45f, 4.0f, 1.0f); glPopMatrix();

    gTexMgr.bind(TEX_DARK_WOOD);
    glColor3f(0.85f, 0.68f, 0.48f);
    const int roofSegs = 16;
    const float roofR = 6.2f;
    for (int i = 0; i < roofSegs; ++i) {
        float a0 = (float)i * (float)(M_PI / roofSegs);
        float a1 = (float)(i + 1) * (float)(M_PI / roofSegs);
        float z0 = -cosf(a0) * roofR;
        float y0 = 5.4f + sinf(a0) * 3.6f;
        float z1 = -cosf(a1) * roofR;
        float y1 = 5.4f + sinf(a1) * 3.6f;

        glBegin(GL_QUADS);
        glNormal3f(0.0f, sinf(a0), -cosf(a0));
        glTexCoord2f(0.0f, (float)i / roofSegs * 2.0f); glVertex3f(-9.3f, y0, z0);
        glTexCoord2f(4.0f, (float)i / roofSegs * 2.0f); glVertex3f( 9.3f, y0, z0);
        glNormal3f(0.0f, sinf(a1), -cosf(a1));
        glTexCoord2f(4.0f, (float)(i + 1) / roofSegs * 2.0f); glVertex3f( 9.3f, y1, z1);
        glTexCoord2f(0.0f, (float)(i + 1) / roofSegs * 2.0f); glVertex3f(-9.3f, y1, z1);
        glEnd();
    }

    for (int side = -1; side <= 1; side += 2) {
        float x = side * 9.05f;
        glBegin(GL_TRIANGLE_FAN);
        glNormal3f((float)side, 0.0f, 0.0f);
        glTexCoord2f(0.5f, 0.0f); glVertex3f(x, 5.4f, 0.0f);
        for (int i = 0; i <= roofSegs; ++i) {
            float a = (float)i * (float)(M_PI / roofSegs);
            float z = -cosf(a) * roofR;
            float y = 5.4f + sinf(a) * 3.6f;
            glTexCoord2f(0.5f + 0.5f * cosf(a), sinf(a));
            glVertex3f(x, y, z);
        }
        glEnd();
    }

    gTexMgr.bind(TEX_WOOD);
    glColor3f(0.68f, 0.82f, 0.92f);
    glPushMatrix();
    glTranslatef(-2.05f, 2.1f, -5.9f);
    glRotatef(doorAngle, 0.0f, 1.0f, 0.0f);
    glTranslatef(1.0f, 0.0f, 0.0f);
    drawTexturedBox(1.98f, 4.1f, 0.16f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(2.05f, 2.1f, -5.9f);
    glRotatef(-doorAngle, 0.0f, 1.0f, 0.0f);
    glTranslatef(-1.0f, 0.0f, 0.0f);
    drawTexturedBox(1.98f, 4.1f, 0.16f);
    glPopMatrix();

    glDisable(GL_TEXTURE_2D);

    const float flagColors[6][3] = {
        {0.92f, 0.22f, 0.22f}, {0.98f, 0.82f, 0.15f}, {0.20f, 0.55f, 0.92f},
        {0.25f, 0.80f, 0.35f}, {0.95f, 0.45f, 0.15f}, {0.82f, 0.28f, 0.82f}
    };
    for (int f = 0; f < 6; ++f) {
        float fx = -6.2f + f * 2.48f;
        glColor3fv(flagColors[f]);
        glBegin(GL_TRIANGLES);
        glNormal3f(0.0f, 0.0f, -1.0f);
        glVertex3f(fx - 0.85f, 5.4f, -6.25f);
        glVertex3f(fx + 0.85f, 5.4f, -6.25f);
        glVertex3f(fx,         4.0f, -6.25f);
        glEnd();
    }

    glPopMatrix();
}

void ZoneKrustyKrab::drawInteriorFurniture(bool reflectedPass) {
    glPushMatrix();
    glTranslatef(-22.0f, 0.0f, 12.0f);

    const float tblCoords[4][2] = {
        {-5.2f, -2.2f}, { 5.2f, -2.2f}, {-5.2f, 1.8f}, { 5.2f, 1.8f}
    };
    for (int i = 0; i < 4; ++i) {
        glPushMatrix();
        glTranslatef(tblCoords[i][0], 0.06f, tblCoords[i][1]);
        glCallList(tableList);
        glPopMatrix();
    }

    glEnable(GL_TEXTURE_2D);
    gTexMgr.bind(TEX_DARK_WOOD);
    glColor3f(0.85f, 0.65f, 0.45f);
    glPushMatrix();
    glTranslatef(0.0f, 0.72f, 1.4f);
    drawTexturedBox(3.6f, 1.35f, 1.6f);
    glPopMatrix();
    glDisable(GL_TEXTURE_2D);

    glColor3f(0.28f, 0.72f, 0.65f);
    glPushMatrix();
    glTranslatef(0.0f, 1.75f, 1.4f);
    drawTexturedBox(0.85f, 0.72f, 0.75f);
    glPopMatrix();

    glEnable(GL_TEXTURE_2D);
    gTexMgr.bind(TEX_METAL);
    glColor3f(0.82f, 0.86f, 0.90f);
    glPushMatrix();
    glTranslatef(5.8f, 0.8f, 4.6f);
    drawTexturedBox(3.8f, 1.5f, 1.4f);
    glPopMatrix();
    glDisable(GL_TEXTURE_2D);

    float coalEmit[] = { 0.85f, 0.25f, 0.05f, 1.0f };
    float zero[]     = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT, GL_EMISSION, coalEmit);
    glColor3f(1.0f, 0.35f, 0.1f);
    glPushMatrix();
    glTranslatef(5.8f, 1.58f, 4.6f);
    drawTexturedBox(3.2f, 0.08f, 0.95f);
    glPopMatrix();
    glMaterialfv(GL_FRONT, GL_EMISSION, zero);

    glColor3f(0.45f, 0.22f, 0.10f);
    for (int p = 0; p < 3; ++p) {
        glPushMatrix();
        glTranslatef(4.8f + p * 1.0f, 1.68f, 4.6f);
        glScalef(1.0f, 0.35f, 1.0f);
        drawSolidSphere(0.32, 10, 8);
        glPopMatrix();
    }

    glEnable(GL_TEXTURE_2D);
    gTexMgr.bind(TEX_DARK_WOOD);
    glColor3f(0.75f, 0.45f, 0.25f);
    glPushMatrix();
    glTranslatef(-6.0f, 0.65f, 4.4f);
    drawTexturedBox(3.2f, 1.25f, 1.5f);
    glPopMatrix();
    glDisable(GL_TEXTURE_2D);

    glPushMatrix();
    glTranslatef(0.0f, 7.6f, 0.0f);
    glColor3f(0.45f, 0.35f, 0.25f);
    glPushMatrix();
    glTranslatef(0.0f, 0.6f, 0.0f);
    drawTexturedBox(0.18f, 1.2f, 0.18f);
    glPopMatrix();

    glRotatef(fanAngle, 0.0f, 1.0f, 0.0f);
    drawSolidSphere(0.35, 10, 8);
    glColor3f(0.85f, 0.70f, 0.45f);
    for (int b = 0; b < 4; ++b) {
        glPushMatrix();
        glRotatef(b * 90.0f, 0.0f, 1.0f, 0.0f);
        glTranslatef(1.8f, 0.0f, 0.0f);
        drawTexturedBox(3.0f, 0.08f, 0.55f);
        glPopMatrix();
    }
    glPopMatrix();

    if (reflectedPass) {
        Vec3 localP = cachedPlayerPos - Vec3(-22.0f, 0.0f, 12.0f);
        if (localP.x > -8.8f && localP.x < 8.8f && localP.z > -5.8f && localP.z < 5.6f) {
            glPushMatrix();
            glTranslatef(localP.x, localP.y - 0.4f, localP.z);
            glColor3f(0.98f, 0.90f, 0.22f);
            drawTexturedBox(0.9f, 1.1f, 0.45f);
            glTranslatef(0.0f, -0.75f, 0.0f);
            glColor3f(0.55f, 0.32f, 0.12f);
            drawTexturedBox(0.9f, 0.42f, 0.45f);
            glPopMatrix();
        }
    }

    glPopMatrix();
}

void ZoneKrustyKrab::drawMirrorWithStencil() {
    const float mx0 = -24.5f, mx1 = -19.5f;
    const float my0 = 1.2f,   my1 = 4.6f;
    const float mz  = 17.68f;

    glEnable(GL_STENCIL_TEST);
    glStencilFunc(GL_ALWAYS, 1, 0xFF);
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
    glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
    glDepthMask(GL_FALSE);

    glBegin(GL_QUADS);
    glVertex3f(mx0, my0, mz);
    glVertex3f(mx1, my0, mz);
    glVertex3f(mx1, my1, mz);
    glVertex3f(mx0, my1, mz);
    glEnd();

    glDepthMask(GL_TRUE);
    glStencilFunc(GL_EQUAL, 1, 0xFF);
    glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
    glDepthFunc(GL_ALWAYS);
    glDepthRange(1.0, 1.0);
    glBegin(GL_QUADS);
    glVertex3f(mx0, my0, mz);
    glVertex3f(mx1, my0, mz);
    glVertex3f(mx1, my1, mz);
    glVertex3f(mx0, my1, mz);
    glEnd();
    glDepthRange(0.0, 1.0);
    glDepthFunc(GL_LESS);

    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, mz);
    glScalef(1.0f, 1.0f, -1.0f);
    glTranslatef(0.0f, 0.0f, -mz);

    double clipPlane[4] = { 0.0, 0.0, -1.0, (double)mz };
    glClipPlane(GL_CLIP_PLANE0, clipPlane);
    glEnable(GL_CLIP_PLANE0);

    drawInteriorFurniture(true);

    glDisable(GL_CLIP_PLANE0);
    glPopMatrix();

    glDisable(GL_STENCIL_TEST);

    glEnable(GL_TEXTURE_2D);
    gTexMgr.bind(TEX_DARK_WOOD);
    glColor3f(0.85f, 0.65f, 0.32f);
    glPushMatrix(); glTranslatef((mx0 + mx1) * 0.5f, my1 + 0.12f, mz - 0.05f); drawTexturedBox(5.4f, 0.25f, 0.2f); glPopMatrix();
    glPushMatrix(); glTranslatef((mx0 + mx1) * 0.5f, my0 - 0.12f, mz - 0.05f); drawTexturedBox(5.4f, 0.25f, 0.2f); glPopMatrix();
    glPushMatrix(); glTranslatef(mx0 - 0.12f, (my0 + my1) * 0.5f, mz - 0.05f); drawTexturedBox(0.25f, 3.65f, 0.2f); glPopMatrix();
    glPushMatrix(); glTranslatef(mx1 + 0.12f, (my0 + my1) * 0.5f, mz - 0.05f); drawTexturedBox(0.25f, 3.65f, 0.2f); glPopMatrix();
    glDisable(GL_TEXTURE_2D);
}

void ZoneKrustyKrab::drawOpaque() {
    drawExteriorPlaza();
    drawBuildingShell();
    drawInteriorFurniture(false);
    drawMirrorWithStencil();
}

void ZoneKrustyKrab::drawTransparent() {
    glColor4f(0.72f, 0.90f, 0.96f, 0.26f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-24.5f, 1.2f, 17.65f);
    glVertex3f(-19.5f, 1.2f, 17.65f);
    glVertex3f(-19.5f, 4.6f, 17.65f);
    glVertex3f(-24.5f, 4.6f, 17.65f);
    glEnd();

    glPushMatrix();
    glTranslatef(-22.0f, 0.0f, 12.0f);
    glColor4f(0.55f, 0.88f, 0.98f, 0.34f);

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-8.7f, 1.1f, -5.9f);
    glVertex3f(-2.4f, 1.1f, -5.9f);
    glVertex3f(-2.4f, 4.2f, -5.9f);
    glVertex3f(-8.7f, 4.2f, -5.9f);
    glEnd();

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f( 2.4f, 1.1f, -5.9f);
    glVertex3f( 8.7f, 1.1f, -5.9f);
    glVertex3f( 8.7f, 4.2f, -5.9f);
    glVertex3f( 2.4f, 4.2f, -5.9f);
    glEnd();

    glPopMatrix();
}
