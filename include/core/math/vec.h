#pragma once

#include <cstddef>
#include <string>

namespace dem{
namespace math{
    
class vec2{
public:
   union{
        struct{
            float x, y;
        };
        float data[2];
    };
    
    vec2();
    vec2(float a, float b);

    vec2 operator-(const vec2& b);
    vec2 operator+(const vec2& b);
    vec2& operator=(const vec2& b);
    vec2 operator*(const float b);
    vec2 operator/(const float b);

    vec2& operator+=(const vec2& b);
    vec2& operator-=(const vec2& b);
    vec2& operator*=(const float b);
    vec2& operator/=(const float b);

    bool operator==(const vec2&b);
    bool operator!=(const vec2&b);

    float& operator[](size_t index);
    const float& operator[](size_t index) const;

    operator std::string() const;
};

class vec3{
public:
    union{
        struct{
            float x, y, z;
        };
        float data[3];
    };

    vec3();
    vec3(float a, float b, float c);

    vec3 operator-(const vec3& b);
    vec3 operator+(const vec3& b);
    vec3& operator=(const vec3& b);
    vec3 operator*(const float b);
    vec3 operator/(const float b);

    vec3& operator+=(const vec3& b);
    vec3& operator-=(const vec3& b);
    vec3& operator*=(const float b);
    vec3& operator/=(const float b);

    bool operator==(const vec3&b);
    bool operator!=(const vec3&b);

    float& operator[](size_t index);
    const float& operator[](size_t index) const;

    operator std::string() const;
};

class vec4{
public:
    union{
        struct{
            float x, y, z, w;
        };
        float data[4];
    };

    vec4();
    vec4(float a, float b, float c, float d);
    vec4(vec3 v, float d);

    vec4 operator-(const vec4& b);
    vec4 operator+(const vec4& b);
    vec4& operator=(const vec4& b);
    vec4 operator*(const float b);
    vec4 operator/(const float b);

    vec4& operator+=(const vec4& b);
    vec4& operator-=(const vec4& b);
    vec4& operator*=(const float b);
    vec4& operator/=(const float b);

    bool operator==(const vec4&b);
    bool operator!=(const vec4&b);

    explicit operator vec3() const;

    float& operator[](size_t index);
    const float& operator[](size_t index) const;

    operator std::string() const;
};

float dot(vec2 a, vec2 b);
float dot(vec3 a, vec3 b);
float dot(vec4 a, vec4 b);

vec2 normalize(vec2 a);
vec3 normalize(vec3 a);
vec4 normalize(vec4 a);

vec3 normal(vec3 a, vec3 b);

}
}