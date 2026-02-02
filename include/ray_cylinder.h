#pragma once

#include <glm/glm.hpp>
#include <vector>

struct IntersectionResult {
    bool intersects;
    std::vector<glm::vec3> points;      // Intersection points on cylinder surface
    std::vector<float> distances;       // Distance from ray origin to each intersection point
};

class RayCylinderIntersection {
public:
    /**
     * Calculate intersection between a ray and a cylinder
     * @param rayOrigin - Starting point of the ray
     * @param rayDir - Direction of the ray (will be normalized internally)
     * @param cylinderBottomCenter - Center point at the bottom of the cylinder
     * @param cylinderTopCenter - Center point at the top of the cylinder
     * @param cylinderRadius - Radius of the cylinder
     * @return IntersectionResult containing intersection points and distances
     */
    static IntersectionResult intersect(
        const glm::vec3& rayOrigin,
        const glm::vec3& rayDir,
        const glm::vec3& cylinderBottomCenter,
        const glm::vec3& cylinderTopCenter,
        float cylinderRadius
    );

private:
    /**
     * Check if a point lies on the cylinder surface
     */
    static bool isPointOnCylinder(
        const glm::vec3& point,
        const glm::vec3& cylinderBottomCenter,
        const glm::vec3& cylinderTopCenter,
        float cylinderRadius
    );

    /**
     * Check intersection with a circular cap (disk)
     */
    static bool rayIntersectsDisk(
        const glm::vec3& rayOrigin,
        const glm::vec3& rayDir,
        const glm::vec3& diskCenter,
        const glm::vec3& diskNormal,
        float diskRadius,
        glm::vec3& outPoint,
        float& outDistance
    );
};
