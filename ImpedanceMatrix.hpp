#ifndef IMPEDANCEMATRIX_H
#define IMPEDANCEMATRIX_H

#include "SimulationState.hpp"
#include "Vec3.hpp"

void ImpedanceMatrix(SimulationState& S);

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

// void IntegratePsi(
//     SimulationState& S,
//     double X2, double Y2, double Z2,
//     double V1, double V2, double V3,
//     int FVS,
//     double& T1,
//     double& T2
//     );

// void RelativeVectors(
//     SimulationState& S,
//     double X1, double Y1, double Z1,
//     double& X2, double& Y2, double& Z2,
//     double& V1, double& V2, double& V3
//     );



PulseVectors RelativeVectors(const SimulationState& S, const Vec3& sm);

void VectorPotentialPsi( SimulationState& S, double& T1, double& T2);

void ScalarPotentialPsi( SimulationState& S, double& T1, double& T2);

void Sub_273_312(
    SimulationState& S,
    GeometryData g,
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

void KernelEval(
    SimulationState& S,
    double X2, double Y2, double Z2,
    double V1, double V2, double V3,
    double T,
    double I6u,
    double& T3,
    double& T4
    );

double EllipticIntegral(double B);

void Factorization(SimulationState& S);

void MatSolve(SimulationState& S);

void SourceData(SimulationState& S);

#endif

