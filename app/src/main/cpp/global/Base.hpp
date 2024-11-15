//
// Created by gank on 2024/11/15.
//

#ifndef SOFTRENDER_BASE_HPP
#define SOFTRENDER_BASE_HPP

#include<iostream>
#include<vector>
#include<map>
#include<cmath>

#define PI					3.14159265358979323
#define DEG2RAD(theta)		(0.01745329251994329 * (theta))
#define FRACTION(v)			((v) - (int)(v))

using byte = unsigned char;

struct RGBA {
    byte mR;
    byte mG;
    byte mB;
    byte mA;

    explicit RGBA(
            byte r = 255,
            byte g = 255,
            byte b = 255,
            byte a = 255)
    {
        mR = r;
        mG = g;
        mB = b;
        mA = a;
    }
};

#endif //SOFTRENDER_BASE_HPP
