#ifndef IMPEDANCEMATRIX_H
#define IMPEDANCEMATRIX_H

#include "Currents.hpp"
#include "PsiArgs.hpp"
#include "PulseFlags.hpp"
#include "SimulationState.hpp"
#include "Vec3.hpp"

// Fyller och löser matrisen, ger strömmen i varje puls
Currents ImpedanceMatrix(SimulationState& S);

struct PulseVectors {
    Vec3 u;     // S(U) - S(M)
    Vec3 v;     // S(V) - S(M)
};

void IntegratePsi(
    const SimulationState& S,
    const PsiArgs& psi,
    const PulseVectors& r,
    int FVS,
    double& T1,
    double& T2
    );

PulseVectors RelativeVectors(const SimulationState& S, const PsiArgs& psi, const Vec3& sm);

void VectorPotentialPsi(const SimulationState& S, const PsiArgs& psi, double& T1, double& T2);

void ScalarPotentialPsi(const SimulationState& S, const PsiArgs& psi, double& T1, double& T2);

void Sub_273_312(
    const SimulationState& S,
    const Geometry& g,
    PsiArgs psi,
    const PulseFlags& f,
    int J1, int J2,
    double T1, double T2,
    double& U1, double& U2
    );

void Beta_247_315(
    SimulationState& S,
    const PulseFlags& f,
    int I, int J, int K,
    int J1,
    int J2,
    double T5,
    double T6,
    double T7
    );


void buildZ(SimulationState& S);

// Lägger till lasterna på matrisens diagonal
void AdditionOfLoads(SimulationState& S);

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
    const SimulationState& S,
    const PsiArgs& psi,
    const PulseVectors& r,
    double T,
    double I6u,
    double& T3,
    double& T4
    );

double EllipticIntegral(double B);

Currents MatSolve(SimulationState& S);

#endif

