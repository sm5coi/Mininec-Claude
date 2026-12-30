#ifndef GEOMETRYDATA_HPP
#define GEOMETRYDATA_HPP

#include <vector>
#include "Vec3.hpp"

struct GeometryData
{
    int N;
    int NW;
    std::vector<std::vector<double>> CABG;
    std::vector<double> Sa;
    std::vector<std::vector<int>> Na;
    std::vector<std::vector<int>> Cp;
    std::vector<double> A;
    std::vector<int> Wp;
    // std::vector<double> Xa;
    // std::vector<double> Ya;
    // std::vector<double> Za;
    std::vector<Vec3> points;       // brytpunkter, index från 1
    // std::vector<std::vector<double>> ELM;
    std::vector<Vec3> ELM;
    std::vector<int> J1a;
    std::vector<std::vector<int>> J2a;

    // Brytpunkt nummer i
    Vec3 point(int i) const { return points[i]; }

    // Heltal = brytpunkt, annars mitten av segmentet
    Vec3 pointAt(double p) const
    {
        const int i = static_cast<int>(p);
        return (i == p) ? point(i) : (point(i) + point(i + 1)) * 0.5;
    }

};

#endif // GEOMETRYDATA_HPP
