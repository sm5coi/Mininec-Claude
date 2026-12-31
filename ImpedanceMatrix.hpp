#ifndef IMPEDANCEMATRIX_H
#define IMPEDANCEMATRIX_H

#include "Currents.hpp"
#include "SimulationState.hpp"
#include "Vec3.hpp"

// Fyller och löser matrisen, ger strömmen i varje puls
Currents ImpedanceMatrix(SimulationState& S);

struct PulseVectors {
    Vec3 u;     // S(U) - S(M)
    Vec3 v;     // S(V) - S(M)
};

void IntegratePsi(
    SimulationState& S,
    const PulseVectors& r,
    int FVS,
    double& T1,
    double& T2
    );

PulseVectors RelativeVectors(const SimulationState& S, const Vec3& sm);

void VectorPotentialPsi( SimulationState& S, double& T1, double& T2);

void ScalarPotentialPsi( SimulationState& S, double& T1, double& T2);

void Sub_273_312(
    SimulationState& S,
    const Geometry& g,
    int J1, int J2,
    double T1, double T2,
    double& U1, double& U2
    );

void Beta_247_315(
    SimulationState& S,
    int J1,
    int J2,
    double T5,
    double T6,
    double T7
    );


void buildZ(SimulationState& S);

// void KernelEval(
//     SimulationState& S,
//     double X2, double Y2, double Z2,
//     double V1, double V2, double V3,
//     double T,
//     double I6u,
//     double& T3,
//     double& T4
//     );

void KernelEval(
    SimulationState& S,
    const PulseVectors& r,
    double T,
    double I6u,
    double& T3,
    double& T4
    );

double EllipticIntegral(double B);

Currents MatSolve(SimulationState& S);

void SourceData(const SimulationState& S, const Currents& currents);

#endif

