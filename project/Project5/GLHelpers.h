#ifndef GL_HELPERS_H
#define GL_HELPERS_H

#include <windows.h>
#include <gl/GL.h>
#include <gl/GLU.h>
#include <cmath>

#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "glu32.lib")
#pragma comment(lib, "winmm.lib")

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

inline void drawSolidSphere(double radius, int slices, int stacks) {
    static GLUquadric* sSphereQuad = NULL;
    if (!sSphereQuad) {
        sSphereQuad = gluNewQuadric();
        gluQuadricNormals(sSphereQuad, GLU_SMOOTH);
    }
    gluSphere(sSphereQuad, radius, slices, stacks);
}

inline void drawSolidTorus(double innerRadius, double outerRadius, int nsides, int rings) {
    float ringDelta = (float)(2.0 * M_PI / rings);
    float sideDelta = (float)(2.0 * M_PI / nsides);

    float theta = 0.0f;
    float cosTheta = 1.0f;
    float sinTheta = 0.0f;

    for (int i = rings - 1; i >= 0; --i) {
        float theta1 = theta + ringDelta;
        float cosTheta1 = cosf(theta1);
        float sinTheta1 = sinf(theta1);

        glBegin(GL_QUAD_STRIP);
        float phi = 0.0f;
        for (int j = nsides; j >= 0; --j) {
            phi += sideDelta;
            float cosPhi = cosf(phi);
            float sinPhi = sinf(phi);
            float dist = (float)outerRadius + (float)innerRadius * cosPhi;

            glNormal3f(cosTheta1 * cosPhi, -sinTheta1 * cosPhi, sinPhi);
            glVertex3f(cosTheta1 * dist, -sinTheta1 * dist, (float)innerRadius * sinPhi);

            glNormal3f(cosTheta * cosPhi, -sinTheta * cosPhi, sinPhi);
            glVertex3f(cosTheta * dist, -sinTheta * dist, (float)innerRadius * sinPhi);
        }
        glEnd();

        theta = theta1;
        cosTheta = cosTheta1;
        sinTheta = sinTheta1;
    }
}

#endif
