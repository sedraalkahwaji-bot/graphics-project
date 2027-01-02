#include "Camera.h"
#include "CollisionManager.h"
#include "GLHelpers.h"
#include <cmath>
#include <cctype>

Camera::Camera()
    : mode(CAM_FREE_ROAM),
      pos(0.0f, 2.3f, -6.0f),
      yaw(-110.0f),
      pitch(-5.0f),
      moveSpeed(12.0f),
      swimFreeY(false),
      orbitTarget(0.0f, 2.0f, -2.0f),
      orbitDist(48.0f),
      orbitYaw(35.0f),
      orbitPitch(28.0f),
      driverPos(28.0f, 0.0f, 36.0f),
      driverLookAt(30.0f, 0.0f, 36.0f) {
    for (int i = 0; i < 256; ++i) keys[i] = false;
}

void Camera::setMode(CameraMode m) {
    mode = m;
}

const char* Camera::getModeName() const {
    switch (mode) {
    case CAM_FREE_ROAM:    return swimFreeY ? "Free Roam (Swim)" : "Free Roam (Walk)";
    case CAM_ORBIT:        return "Orbit View";
    case CAM_DRIVERS_SEAT: return "Driver's Seat (Submarine)";
    default:               return "Unknown";
    }
}

void Camera::setKey(unsigned char key, bool pressed) {
    unsigned char lower = (unsigned char)tolower(key);
    keys[lower] = pressed;
}

void Camera::handleMouseDrag(int dx, int dy) {
    float sensitivity = 0.25f;
    if (mode == CAM_FREE_ROAM) {
        yaw += dx * sensitivity;
        pitch -= dy * sensitivity;
        pitch = clampFloat(pitch, -80.0f, 80.0f);
    } else if (mode == CAM_ORBIT) {
        orbitYaw += dx * sensitivity * 1.2f;
        orbitPitch += dy * sensitivity * 1.2f;
        orbitPitch = clampFloat(orbitPitch, 8.0f, 82.0f);
    }
}

void Camera::handleZoom(float delta) {
    if (mode == CAM_ORBIT) {
        orbitDist = clampFloat(orbitDist + delta, 12.0f, 95.0f);
    }
}

void Camera::setDriverTransform(const Vec3& seatPos, const Vec3& lookTarget) {
    driverPos = seatPos;
    driverLookAt = lookTarget;
}

Vec3 Camera::getForward() const {
    float radYaw = (float)(yaw * DEG2RAD);
    float radPitch = (float)(pitch * DEG2RAD);
    return Vec3(
        cosf(radPitch) * cosf(radYaw),
        sinf(radPitch),
        cosf(radPitch) * sinf(radYaw)
    ).normalized();
}

Vec3 Camera::getPosition() const {
    if (mode == CAM_DRIVERS_SEAT) {
        return driverPos;
    }
    if (mode == CAM_ORBIT) {
        float ry = (float)(orbitYaw * DEG2RAD);
        float rp = (float)(orbitPitch * DEG2RAD);
        return Vec3(
            orbitTarget.x + orbitDist * cosf(rp) * cosf(ry),
            orbitTarget.y + orbitDist * sinf(rp),
            orbitTarget.z + orbitDist * cosf(rp) * sinf(ry)
        );
    }
    return pos;
}

void Camera::update(float dt) {
    if (mode == CAM_FREE_ROAM) {
        float radYaw = (float)(yaw * DEG2RAD);
        Vec3 forwardXZ(cosf(radYaw), 0.0f, sinf(radYaw));
        Vec3 rightXZ(-sinf(radYaw), 0.0f, cosf(radYaw));
        Vec3 forwardFull = getForward();

        Vec3 move(0.0f, 0.0f, 0.0f);
        if (keys['w']) move = move + (swimFreeY ? forwardFull : forwardXZ);
        if (keys['s']) move = move - (swimFreeY ? forwardFull : forwardXZ);
        if (keys['d']) move = move + rightXZ;
        if (keys['a']) move = move - rightXZ;

        if (swimFreeY) {
            if (keys['q']) move.y += 1.0f;
            if (keys['z']) move.y -= 1.0f;
        }

        if (move.length() > 0.001f) {
            move = move.normalized() * (moveSpeed * dt);
        }

        Vec3 target = pos + move;
        if (!swimFreeY) {
            float groundY = CollisionManager::getTerrainHeight(target.x, target.z);
            if (target.x >= 18.5f && target.x <= 25.5f && target.z >= 13.0f && target.z <= 35.5f) {
                if (groundY < 0.45f) groundY = 0.45f;
            }
            target.y = groundY + 2.1f;
        }

        pos = gCollisionMgr.resolveMovement(pos, target, 0.7f, 2.0f);
    } else if (mode == CAM_ORBIT) {
        if (keys['a']) orbitYaw -= 50.0f * dt;
        if (keys['d']) orbitYaw += 50.0f * dt;
        if (keys['w']) orbitDist = clampFloat(orbitDist - 25.0f * dt, 12.0f, 95.0f);
        if (keys['s']) orbitDist = clampFloat(orbitDist + 25.0f * dt, 12.0f, 95.0f);
    }
}

void Camera::applyView() const {
    if (mode == CAM_FREE_ROAM) {
        Vec3 look = pos + getForward();
        gluLookAt(pos.x, pos.y, pos.z, look.x, look.y, look.z, 0.0, 1.0, 0.0);
    } else if (mode == CAM_ORBIT) {
        Vec3 camPos = getPosition();
        gluLookAt(camPos.x, camPos.y, camPos.z, orbitTarget.x, orbitTarget.y, orbitTarget.z, 0.0, 1.0, 0.0);
    } else if (mode == CAM_DRIVERS_SEAT) {
        gluLookAt(driverPos.x, driverPos.y, driverPos.z,
                  driverLookAt.x, driverLookAt.y, driverLookAt.z,
                  0.0, 1.0, 0.0);
    }
}
