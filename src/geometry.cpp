#include "geometry.h"
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

Cylinder::Cylinder(glm::vec3 center, glm::vec3 topCenter, float radius)
    : center(center), radius(radius), VAO(0), VBO(0), EBO(0), normalVBO(0), indexCount(0) {

    auto offdir = topCenter - center;
    this->axis = glm::normalize(offdir);
    height = glm::length(offdir);

    generateMesh();
    generateCaps();
}

Cylinder::~Cylinder() {
    if (VAO) glDeleteVertexArrays(1, &VAO);
    if (VBO) glDeleteBuffers(1, &VBO);
    if (EBO) glDeleteBuffers(1, &EBO);
    if (normalVBO) glDeleteBuffers(1, &normalVBO);
    if (capVAO) glDeleteVertexArrays(1, &capVAO);
    if (capVBO) glDeleteBuffers(1, &capVBO);
    if (capEBO) glDeleteBuffers(1, &capEBO);
}

void Cylinder::generateMesh() {
    vertices.clear();
    indices.clear();
    normals.clear();

    const int segments = 32;
    const float pi = 3.14159265359f;

    float dotre = glm::dot(axis, glm::vec3(1, 0, 0));
    glm::vec3 right = glm::normalize(glm::cross(axis, glm::vec3(1, 0, 0)));
    if (abs(dotre) < 0.001f) {
        right = glm::normalize(glm::cross(axis, glm::vec3(0, 0, 1)));
    }
    glm::vec3 up = glm::normalize(glm::cross(right, axis));

    // Generate vertices along the cylinder from bottom to top
    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * pi * i / segments;
        float x = radius * cos(angle);
        float y = radius * sin(angle);

        glm::vec3 offset = right * x + up * y;
        glm::vec3 normal = glm::normalize(offset);  // Normal points radially outward

        // Bottom vertex
        vertices.push_back(center + offset);
        // Top vertex
        vertices.push_back(center + axis* height + offset);
        
        normals.push_back(normal);
        normals.push_back(normal);
    }

    for (int i = 0; i < segments; i++) {
        int base = i * 2;
        indices.push_back(base);
        indices.push_back(base + 1);
        indices.push_back(base + 2);

        indices.push_back(base + 1);
        indices.push_back(base + 3);
        indices.push_back(base + 2);
    }

    indexCount = indices.size();

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
    glGenBuffers(1, &normalVBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(glm::vec3), &vertices[0], GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), &indices[0], GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);
    glEnableVertexAttribArray(0);

    // Bind normals to attribute location 2
    glBindBuffer(GL_ARRAY_BUFFER, normalVBO);
    glBufferData(GL_ARRAY_BUFFER, normals.size() * sizeof(glm::vec3), &normals[0], GL_STATIC_DRAW);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);
    glEnableVertexAttribArray(2);

    // Set default color attribute to zero (will use uniform color)
    glVertexAttrib4f(1, 0.0f, 0.0f, 0.0f, 0.0f);

    // Don't unbind EBO - it needs to stay bound to VAO
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

}

void Cylinder::generateCaps() {
    capVertices.clear();
    capNormals.clear();
    capIndices.clear();

    const int segments = 32;
    const float pi = 3.14159265359f;

    float dotre = glm::dot(axis, glm::vec3(1, 0, 0));
    glm::vec3 right = glm::normalize(glm::cross(axis, glm::vec3(1, 0, 0)));
    if (abs(dotre) < 0.001f) {
        right = glm::normalize(glm::cross(axis, glm::vec3(0, 0, 1)));
    }
    glm::vec3 up = glm::normalize(glm::cross(right, axis));

    // Bottom cap
    capVertices.push_back(center);  // Center vertex
    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * pi * i / segments;
        float x = radius * cos(angle);
        float y = radius * sin(angle);
        glm::vec3 offset = right * x + up * y;
        capVertices.push_back(center + offset);
    }

    // Bottom cap indices (normal pointing down)
    for (int i = 0; i < segments; i++) {
        capIndices.push_back(0);
        capIndices.push_back(i + 2);
        capIndices.push_back(i + 1);
    }

    // Top cap
    int topCenterIdx = capVertices.size();
    capVertices.push_back(center + axis * height);  // Center vertex
    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * pi * i / segments;
        float x = radius * cos(angle);
        float y = radius * sin(angle);
        glm::vec3 offset = right * x + up * y;
        capVertices.push_back(center + axis * height + offset);
    }

    // Top cap indices (normal pointing up)
    for (int i = 0; i < segments; i++) {
        capIndices.push_back(topCenterIdx);
        capIndices.push_back(topCenterIdx + i + 1);
        capIndices.push_back(topCenterIdx + i + 2);
    }

    // Generate normals for caps
    for (size_t i = 0; i < capVertices.size(); i++) {
        if (i == 0) {
            capNormals.push_back(-axis);  // Bottom cap normal
        } else if (i == topCenterIdx) {
            capNormals.push_back(axis);   // Top cap normal
        } else if (i < topCenterIdx) {
            capNormals.push_back(-axis);  // Bottom cap
        } else {
            capNormals.push_back(axis);   // Top cap
        }
    }

    capIndexCount = capIndices.size();

    glGenVertexArrays(1, &capVAO);
    glGenBuffers(1, &capVBO);
    glGenBuffers(1, &capEBO);

    unsigned int capNormalVBO;
    glGenBuffers(1, &capNormalVBO);

    glBindVertexArray(capVAO);
    glBindBuffer(GL_ARRAY_BUFFER, capVBO);
    glBufferData(GL_ARRAY_BUFFER, capVertices.size() * sizeof(glm::vec3), &capVertices[0], GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, capEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, capIndices.size() * sizeof(unsigned int), &capIndices[0], GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, capNormalVBO);
    glBufferData(GL_ARRAY_BUFFER, capNormals.size() * sizeof(glm::vec3), &capNormals[0], GL_STATIC_DRAW);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);
    glEnableVertexAttribArray(2);

    glVertexAttrib4f(1, 0.0f, 0.0f, 0.0f, 0.0f);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void Cylinder::render() const {
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);

}

void Cylinder::renderCaps() const {
    glBindVertexArray(capVAO);
    glDrawElements(GL_TRIANGLES, capIndexCount, GL_UNSIGNED_INT, 0);
}

Ray::Ray(glm::vec3 origin, glm::vec3 direction)
    : origin(origin), direction(glm::normalize(direction)), VAO(0), VBO(0) {
    generateMesh();
}

Ray::~Ray() {
    if (VAO) glDeleteVertexArrays(1, &VAO);
    if (VBO) glDeleteBuffers(1, &VBO);
}

void Ray::generateMesh(float length) {
    std::vector<glm::vec3> rayVertices = {
        origin,
        origin + direction * length
    };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, rayVertices.size() * sizeof(glm::vec3), &rayVertices[0], GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);
    glEnableVertexAttribArray(0);

    // Set default color attribute to zero (will use uniform color)
    glVertexAttrib4f(1, 0.0f, 0.0f, 0.0f, 0.0f);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void Ray::render() const {
    glBindVertexArray(VAO);
    glDrawArrays(GL_LINE_STRIP, 0, 2);
}

PointCloud::PointCloud() : VAO(0), VBO(0) {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
}

PointCloud::~PointCloud() {
    if (VAO) glDeleteVertexArrays(1, &VAO);
    if (VBO) glDeleteBuffers(1, &VBO);
}

void PointCloud::addPoint(const glm::vec3& point) {
    points.push_back(point);
}

void PointCloud::clear() {
    points.clear();
}

void PointCloud::updateMesh() {
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, points.size() * sizeof(glm::vec3), points.data(), GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);
    glEnableVertexAttribArray(0);

    // Set default color attribute to zero (will use uniform color)
    glVertexAttrib4f(1, 0.0f, 0.0f, 0.0f, 0.0f);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void PointCloud::render() const {
    if (points.empty()) return;
    glBindVertexArray(VAO);
    glDrawArrays(GL_POINTS, 0, points.size());
}

AxisDisplay::AxisDisplay() : VAO(0), VBO(0) {
    generateMesh();
}

AxisDisplay::~AxisDisplay() {
    if (VAO) glDeleteVertexArrays(1, &VAO);
    if (VBO) glDeleteBuffers(1, &VBO);
}

void AxisDisplay::generateMesh(float length) {
    vertices = {
        glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(length, 0.0f, 0.0f),  // X axis
        glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, length, 0.0f),  // Y axis
        glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, length)   // Z axis
    };

    colors = {
        glm::vec4(1.0f, 0.0f, 0.0f, 1.0f), glm::vec4(1.0f, 0.0f, 0.0f, 1.0f),  // Red X
        glm::vec4(0.0f, 1.0f, 0.0f, 1.0f), glm::vec4(0.0f, 1.0f, 0.0f, 1.0f),  // Green Y
        glm::vec4(0.0f, 0.0f, 1.0f, 1.0f), glm::vec4(0.0f, 0.0f, 1.0f, 1.0f)   // Blue Z
    };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    
    // Create a combined buffer for vertices and colors
    unsigned int colorVBO;
    glGenBuffers(1, &colorVBO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(glm::vec3), vertices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, colorVBO);
    glBufferData(GL_ARRAY_BUFFER, colors.size() * sizeof(glm::vec4), colors.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(glm::vec4), (void*)0);
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void AxisDisplay::render() const {
    glBindVertexArray(VAO);
    glLineWidth(3.0f);
    glDrawArrays(GL_LINES, 0, 6);
    glLineWidth(1.0f);
}
