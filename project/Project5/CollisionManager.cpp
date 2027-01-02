#include "CollisionManager.h"
#include <cmath>

CollisionManager gCollisionMgr;

CollisionManager::CollisionManager() {}

int CollisionManager::addBox(float minX, float minY, float minZ, float maxX, float maxY, float maxZ, bool active) {
    boxes.push_back(AABB(minX, minY, minZ, maxX, maxY, maxZ, active));
    return (int)boxes.size() - 1;
}

void CollisionManager::setBoxActive(int index, bool active) {
    if (index >= 0 && index < (int)boxes.size()) {
        boxes[index].active = active;
    }
}

float CollisionManager::getTerrainHeight(float x, float z) {
    if (x > 2.0f && z > 20.0f) {
        float dx = clampFloat((x - 2.0f) / 10.0f, 0.0f, 1.0f);
        float dz = clampFloat((z - 20.0f) / 8.0f, 0.0f, 1.0f);
        float blend = dx * dz;
        return -5.5f * blend;
    }

    bool inFlatTown = (x >= -50.0f && x <= 46.0f && z >= -36.0f && z <= 22.0f);
    if (inFlatTown) {
        if (x > 28.0f && z < -28.0f) {
            float t = clampFloat((x - 28.0f) / 16.0f, 0.0f, 1.0f) * clampFloat((-28.0f - z) / 8.0f, 0.0f, 1.0f);
            return t * (1.8f + 0.8f * sinf(x * 0.25f) * cosf(z * 0.25f));
        }
        return 0.0f;
    }

    if (z < -55.0f) {
        float t = clampFloat((-55.0f - z) / 15.0f, 0.0f, 1.0f);
        return -10.0f * t + 0.6f * sinf(x * 0.2f);
    }

    float distX = 0.0f;
    if (x < -50.0f) distX = -50.0f - x;
    else if (x > 46.0f) distX = x - 46.0f;

    float distZ = 0.0f;
    if (z < -36.0f) distZ = -36.0f - z;
    else if (z > 22.0f) distZ = z - 22.0f;

    float edge = sqrtf(distX * distX + distZ * distZ);
    float factor = clampFloat(edge / 14.0f, 0.0f, 1.0f);

    float hills = 2.6f * sinf(x * 0.09f) * cosf(z * 0.09f) + 1.4f * sinf(x * 0.17f + z * 0.11f) + 2.0f;
    return hills * factor;
}

bool CollisionManager::collidesPoint(const Vec3& pos, float radius, float height) const {
    float pMinX = pos.x - radius;
    float pMaxX = pos.x + radius;
    float pMinY = pos.y - height;
    float pMaxY = pos.y + 0.4f;
    float pMinZ = pos.z - radius;
    float pMaxZ = pos.z + radius;

    for (size_t i = 0; i < boxes.size(); ++i) {
        const AABB& b = boxes[i];
        if (!b.active) continue;
        if (pMaxX > b.minX && pMinX < b.maxX &&
            pMaxY > b.minY && pMinY < b.maxY &&
            pMaxZ > b.minZ && pMinZ < b.maxZ) {
            return true;
        }
    }
    return false;
}

Vec3 CollisionManager::resolveMovement(const Vec3& currentPos, const Vec3& targetPos, float playerRadius, float playerHeight) const {
    Vec3 result = currentPos;

    Vec3 clamped = targetPos;
    clamped.x = clampFloat(clamped.x, -82.0f, 82.0f);
    clamped.z = clampFloat(clamped.z, -82.0f, 82.0f);
    clamped.y = clampFloat(clamped.y, -4.0f, 45.0f);

    Vec3 tryX(clamped.x, result.y, result.z);
    if (!collidesPoint(tryX, playerRadius, playerHeight)) {
        result.x = clamped.x;
    }

    Vec3 tryZ(result.x, result.y, clamped.z);
    if (!collidesPoint(tryZ, playerRadius, playerHeight)) {
        result.z = clamped.z;
    }

    float groundY = getTerrainHeight(result.x, result.z);
    if (result.x >= 18.5f && result.x <= 25.5f && result.z >= 13.0f && result.z <= 35.5f) {
        if (groundY < 0.45f) groundY = 0.45f;
    }

    float minEyeY = groundY + playerHeight;
    float tryYVal = clamped.y;
    if (tryYVal < minEyeY) tryYVal = minEyeY;

    Vec3 tryY(result.x, tryYVal, result.z);
    if (!collidesPoint(tryY, playerRadius, playerHeight)) {
        result.y = tryYVal;
    }

    return result;
}
