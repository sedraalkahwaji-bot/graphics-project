#ifndef COLLISION_MANAGER_H
#define COLLISION_MANAGER_H

#include "MathUtils.h"
#include <vector>

class CollisionManager {
private:
    std::vector<AABB> boxes;

public:
    CollisionManager();

    int addBox(float minX, float minY, float minZ, float maxX, float maxY, float maxZ, bool active = true);
    void setBoxActive(int index, bool active);

    static float getTerrainHeight(float x, float z);

    Vec3 resolveMovement(const Vec3& currentPos, const Vec3& targetPos, float playerRadius, float playerHeight) const;
    bool collidesPoint(const Vec3& pos, float radius, float height) const;
};

extern CollisionManager gCollisionMgr;

#endif
