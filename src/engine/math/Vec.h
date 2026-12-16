#pragma once
namespace automata{
    struct Vec2{
        float x,y;
        float dot(Vec2 rhs) const {
            return (x * rhs.x) + (y*rhs.y);
        }
        Vec2 operator+(Vec2 rhs) const {
            return Vec2{x+rhs.x,y+rhs.y};
        }
        Vec2 operator-(Vec2 rhs)const {
            return Vec2{x-rhs.x,y-rhs.y};
        }
        Vec2 operator*(float s) const{
            return {x*s,y*s};
        }
        Vec2 operator/(float s) const{
            s = 1.0/s;
            return {x*s,y*s};
        }
        Vec2& operator+=(Vec2 rhs){
            x += rhs.x;
            y+=rhs.y;
            return *this;
        }
        Vec2& operator-=(Vec2 rhs){
            x -= rhs.x;
            y-=rhs.y;
            return *this;
        }
        Vec2& operator*=(float s){
            x*=s;
            y*=s;
            return *this;
        }
        Vec2& operator/=(float s){
            s = 1.0/s;
            x*=s;
            y*=s;
            return *this;
        }
    };
};