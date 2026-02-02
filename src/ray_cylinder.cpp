#include "ray_cylinder.h"
#include <glm/gtc/epsilon.hpp>
#include <cmath>
#include <algorithm>

IntersectionResult RayCylinderIntersection::intersect(
    const glm::vec3& rayOrigin,
    const glm::vec3& rayDir,
    const glm::vec3& cylinderBottomCenter,
    const glm::vec3& cylinderTopCenter,
    float cylinderRadius) {

    IntersectionResult result;
    result.intersects = false;

    // Calculate cylinder axis and height
    glm::vec3 axis = cylinderTopCenter - cylinderBottomCenter;
    float cylinderHeight = glm::length(axis);
    
    if (cylinderHeight < 1e-6f) {
        return result; // Degenerate cylinder
    }
    
    axis /= cylinderHeight;  // Normalize in-place
    float halfHeight = cylinderHeight * 0.5f;
    glm::vec3 cylinderCenter = cylinderBottomCenter + axis * halfHeight;

    glm::vec3 d = glm::normalize(rayDir);
    glm::vec3 oc = rayOrigin - cylinderCenter;

    // Project ray direction and origin offset onto plane perpendicular to axis
    float dDotAxis = glm::dot(d, axis);
    float ocDotAxis = glm::dot(oc, axis);

    // Coefficients for quadratic equation: a*t^2 + b*t + c = 0
    float a = 1.0f - dDotAxis * dDotAxis;  // glm::dot(d, d) = 1 since d is normalized
    float b = 2.0f * (glm::dot(oc, d) - ocDotAxis * dDotAxis);
    float c = glm::dot(oc, oc) - ocDotAxis * ocDotAxis - cylinderRadius * cylinderRadius;

    // Handle degenerate case where ray is parallel to cylinder axis
    if (a > 1e-6f) {
        float discriminant = b * b - 4.0f * a * c;

        if (discriminant >= 0.0f) {
            float sqrtDisc = std::sqrt(discriminant);
            float invTwoA = 0.5f / a;
            float t1 = (-b - sqrtDisc) * invTwoA;
            float t2 = (-b + sqrtDisc) * invTwoA;

            // Check t1
            if (t1 > 1e-6f) {
                float projLength = glm::dot(oc + d * t1, axis);
                if (projLength >= -halfHeight && projLength <= halfHeight) {
                    result.distances.push_back(t1);
                    result.points.push_back(rayOrigin + d * t1);
                }
            }

            // Check t2
            if (t2 > 1e-6f) {
                float projLength = glm::dot(oc + d * t2, axis);
                if (projLength >= -halfHeight && projLength <= halfHeight) {
                    result.distances.push_back(t2);
                    result.points.push_back(rayOrigin + d * t2);
                }
            }
        }
    }

    // Check intersection with bottom cap (disk)
    float denom = glm::dot(d, -axis);
    if (std::abs(denom) > 1e-6f) {
        glm::vec3 toCenter = cylinderBottomCenter - rayOrigin;
        float t = glm::dot(toCenter, -axis) / denom;
        if (t > 1e-6f) {
            glm::vec3 point = rayOrigin + d * t;
            glm::vec3 toPoint = point - cylinderBottomCenter;
            if (glm::dot(toPoint, toPoint) <= cylinderRadius * cylinderRadius + 1e-8f) {
                result.distances.push_back(t);
                result.points.push_back(point);
            }
        }
    }

    // Check intersection with top cap (disk)
    denom = glm::dot(d, axis);
    if (std::abs(denom) > 1e-6f) {
        glm::vec3 toCenter = cylinderTopCenter - rayOrigin;
        float t = glm::dot(toCenter, axis) / denom;
        if (t > 1e-6f) {
            glm::vec3 point = rayOrigin + d * t;
            glm::vec3 toPoint = point - cylinderTopCenter;
            if (glm::dot(toPoint, toPoint) <= cylinderRadius * cylinderRadius + 1e-8f) {
                result.distances.push_back(t);
                result.points.push_back(point);
            }
        }
    }

    // Sort intersection points by distance if needed
    if (!result.points.empty()) {
        result.intersects = true;
        
        // Only sort if we have more than 2 points
        if (result.points.size() > 2) {
            std::vector<std::pair<float, glm::vec3>> sorted;
            sorted.reserve(result.points.size());
            for (size_t i = 0; i < result.points.size(); ++i) {
                sorted.push_back({result.distances[i], result.points[i]});
            }
            std::sort(sorted.begin(), sorted.end(), [](const std::pair<float, glm::vec3>& a, const std::pair<float, glm::vec3>& b){
                return a.first < b.first;
            });
            
            result.points.clear();
            result.distances.clear();
            for (const auto& p : sorted) {
                result.distances.push_back(p.first);
                result.points.push_back(p.second);
            }
        }
    }

    return result;
}

bool RayCylinderIntersection::isPointOnCylinder(
    const glm::vec3& point,
    const glm::vec3& cylinderBottomCenter,
    const glm::vec3& cylinderTopCenter,
    float cylinderRadius) {

    // Calculate cylinder axis
    glm::vec3 axis = cylinderTopCenter - cylinderBottomCenter;
    float cylinderHeight = glm::length(axis);
    
    if (cylinderHeight < 1e-6f) {
        return false;
    }
    
    axis = glm::normalize(axis);
    glm::vec3 cylinderCenter = (cylinderBottomCenter + cylinderTopCenter) * 0.5f;
    
    glm::vec3 pc = point - cylinderCenter;
    
    // Project point onto cylinder axis
    float projLength = glm::dot(pc, axis);

    // Check if point is within cylinder height bounds
    if (projLength < -cylinderHeight / 2.0f || projLength > cylinderHeight / 2.0f) {
        return false;
    }

    // Calculate distance from point to cylinder axis
    glm::vec3 projPoint = axis * projLength;
    float distToAxis = glm::length(pc - projPoint);

    // Check if point is on cylinder surface (with small tolerance)
    return distToAxis <= cylinderRadius + 1e-4f;
}

bool RayCylinderIntersection::rayIntersectsDisk(
    const glm::vec3& rayOrigin,
    const glm::vec3& rayDir,
    const glm::vec3& diskCenter,
    const glm::vec3& diskNormal,
    float diskRadius,
    glm::vec3& outPoint,
    float& outDistance) {

    // Normalize disk normal
    glm::vec3 normal = glm::normalize(diskNormal);
    
    // Calculate denominator: ray direction dot disk normal
    float denom = glm::dot(rayDir, normal);
    
    // Ray is parallel to disk plane
    if (glm::abs(denom) < 1e-6f) {
        return false;
    }
    
    // Calculate distance to disk plane
    glm::vec3 toCenter = diskCenter - rayOrigin;
    float t = glm::dot(toCenter, normal) / denom;
    
    // Intersection point is behind ray origin
    if (t < 1e-6f) {
        return false;
    }
    
    // Calculate intersection point
    glm::vec3 point = rayOrigin + rayDir * t;
    
    // Check if point is within disk radius
    glm::vec3 toPoint = point - diskCenter;
    float distFromCenter = glm::length(toPoint);
    
    if (distFromCenter <= diskRadius + 1e-4f) {
        outPoint = point;
        outDistance = t;
        return true;
    }
    
    return false;
}
