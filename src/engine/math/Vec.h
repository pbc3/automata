#pragma once
#include <cmath>

namespace automata
{
struct Vec2
{
    float x, y;
    float dot(Vec2 rhs) const
    {
        return (x * rhs.x) + (y * rhs.y);
    }
    Vec2 operator+(Vec2 rhs) const
    {
        return Vec2{x + rhs.x, y + rhs.y};
    }
    Vec2 operator-(Vec2 rhs) const
    {
        return Vec2{x - rhs.x, y - rhs.y};
    }
    Vec2 operator*(float s) const
    {
        return {x * s, y * s};
    }
    Vec2 operator/(float s) const
    {
        s = 1.0 / s;
        return {x * s, y * s};
    }
    float length()
    {
        return std::hypot(x, y);
    }
    Vec2 normalised()
    {
        float z = length();
        if (z == 0.0f)
        {
            // isnearlyzero() replace with
            return {0.f, 0.f};
        }
        return {x / z, y / z};
    }
    float distance(Vec2 rhs)
    {
        Vec2 to = rhs - *this;
        return to.length();
    }
    Vec2& operator+=(Vec2 rhs)
    {
        x += rhs.x;
        y += rhs.y;
        return *this;
    }
    Vec2& operator-=(Vec2 rhs)
    {
        x -= rhs.x;
        y -= rhs.y;
        return *this;
    }
    Vec2& operator*=(float s)
    {
        x *= s;
        y *= s;
        return *this;
    }
    Vec2& operator/=(float s)
    {
        s = 1.0 / s;
        x *= s;
        y *= s;
        return *this;
    }
    bool operator>=(Vec2 rhs)
    {
        return this->x >= rhs.x && this->y >= rhs.y;
    }
};

struct Vec3{
    union{
    struct{float x,y,z;};
    struct {float r,g,b;};
    float data[3];
    };

};

struct Vec4{
    float x,y,z,w;
    Vec4(float _x, float _y, float _z, float _w) : x(_x),y(_y),z(_z),w(_w){};
    Vec4(float _x, float _y, float _z) : x(_x),y(_y),z(_z),w(1.0f){};
};
};
