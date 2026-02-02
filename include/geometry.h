#pragma once

#include <glm/glm.hpp>
#include <vector>

class Cylinder {
public:
    glm::vec3 center;
    glm::vec3 axis;
    float radius;
    float height;
    unsigned int VAO, VBO, EBO, normalVBO;
    unsigned int indexCount;
    
    unsigned int capVAO, capVBO, capEBO;
    unsigned int capIndexCount;

    Cylinder(glm::vec3 center, glm::vec3 topCenter, float radius);
    ~Cylinder();

    void generateMesh();
    void generateCaps();
    void render() const;
    void renderCaps() const;

private:
    std::vector<glm::vec3> vertices;
    std::vector<glm::vec3> normals;
    std::vector<unsigned int> indices;
    
    std::vector<glm::vec3> capVertices;
    std::vector<glm::vec3> capNormals;
    std::vector<unsigned int> capIndices;
};

class Ray {
public:
    glm::vec3 origin;
    glm::vec3 direction;
    unsigned int VAO, VBO;

    Ray(glm::vec3 origin, glm::vec3 direction);
    ~Ray();

    void generateMesh(float length = 100.0f);
    void render() const;
};

class PointCloud {
public:
    std::vector<glm::vec3> points;
    unsigned int VAO, VBO;

    PointCloud();
    ~PointCloud();

    void addPoint(const glm::vec3& point);
    void clear();
    void updateMesh();
    void render() const;
};

class AxisDisplay {
public:
    unsigned int VAO, VBO;
    std::vector<glm::vec3> vertices;
    std::vector<glm::vec4> colors;
    
    AxisDisplay();
    ~AxisDisplay();
    
    void generateMesh(float length = 5.0f);
    void render() const;
};
