#ifndef CAMERA_H
#define CAMERA_H

#include "MathUtils.h"

enum CameraMode {
    CAM_FREE_ROAM = 0,
    CAM_ORBIT,
    CAM_DRIVERS_SEAT
};

class Camera {
private:
    CameraMode mode;

    Vec3 pos;
    float yaw;      // degrees
    float pitch;    // degrees
    float moveSpeed;
    bool swimFreeY; // true = swim vertically, false = walk on seabed

    Vec3 orbitTarget;
    float orbitDist;
    float orbitYaw;
    float orbitPitch;

    Vec3 driverPos;
    Vec3 driverLookAt;

    bool keys[256];

public:
    Camera();

    void setMode(CameraMode m);
    CameraMode getMode() const { return mode; }
    const char* getModeName() const;

    void setKey(unsigned char key, bool pressed);
    void handleMouseDrag(int dx, int dy);
    void handleZoom(float delta);
    void toggleSwimMode() { swimFreeY = !swimFreeY; }
    bool isSwimMode() const { return swimFreeY; }

    void setDriverTransform(const Vec3& seatPos, const Vec3& lookTarget);
    void setOrbitTarget(const Vec3& target) { orbitTarget = target; }

    void update(float dt);
    void applyView() const;

    Vec3 getPosition() const;
    Vec3 getForward() const;
};

#endif
