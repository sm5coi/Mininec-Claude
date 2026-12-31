#ifndef SIMULATIONSTATE_HPP
#define SIMULATIONSTATE_HPP

#include <vector>
#include <string>
#include <cmath>
#include "Frequency.hpp"
#include "Geometry.hpp"
#include "Source.hpp"
#include "ZMatrix.hpp"

struct SimulationState
{
    // State variabled due to Common in MININEC3
    int G = 1;  // Freespace G = 1; Ground Plane G = -1
    int FLG = 0;
    double P0 = M_PI / 180.0;;
    double G0 = 29.979221;  // Intrinsic impedance of free space divided by 2*pi
    std::string BSd = "********************";
    char CSd = ' ';

    // Frekvensvärdena
    Frequency freq;

    // =================== impedance calc flags ========================
    int F4 = 0;
    int F5 = 0;
    int F6 = 0;
    int F7 = 0;
    int F8 = 0;

    double P1 = 0.0;
    double P2 = 0.0;
    double P3 = 0.0;
    int P4 = 0;

    // loop variabels in ImpedanceMatrixCalculation ad it subs
    int I;
    int J;
    int K;

    // Spänningskällor
    std::vector<Source> sources;

    Geometry geom;
    ZMatrix zm;
};

#endif // SIMULATIONSTATE_HPP

