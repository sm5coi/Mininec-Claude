//#include "Beta_247_315.hpp"
//#include "VectorPotentialPsi.hpp"
#include "ImpedanceMatrix.hpp"
//#include "Sub_273_312.hpp"
#include <cmath>

void Beta_247_315(
    SimulationState& S,
    const PulseFlags& f,
    int I, int J, int K,
    int J1,
    int J2,
    double T5,
    double T6,
    double T7
    )
{
    const Geometry& g = S.geom;

    PsiArgs psi;
    psi.I = I;
    psi.J = J;
    psi.K = K;

    // 247 REM ----- COMPUTE PSI(M,N,N+1/2)
    psi.P1 = 2 * g.Wp(I) + I - 1;     // 248
    psi.P2 = 2 * g.Wp(J) + J - 1;     // 249
    psi.P3 = psi.P2 + 0.5;                    // 250
    psi.P4 = J2;                          // 251

    double T1, T2;

    VectorPotentialPsi(S, psi, T1, T2);                   // 252

    double U1 = f.F5 * T1;                  // 253
    double U2 = f.F5 * T2;                  // 254

    // 255 REM ----- COMPUTE PSI(M,N-1/2,N)
    psi.P3 = psi.P2;                            // 256
    psi.P2 -= 0.5;                            // 257
    psi.P4 = J1;                              // 258
    if (f.F8 < 2)                           // 259
    {
        VectorPotentialPsi(S, psi, T1, T2);
    }

    double V1 = f.F4 * T1;    // 260
    double V2 = f.F4 * T2;    // 261

    // 262 REM ----- S(N+1/2)*PSI(M,N,N+1/2) + S(N-1/2)*PSI(M,N-1/2,N)
    double X3 = U1 * g.CABG(J2).x + V1 * g.CABG(J1).x;                // 263
    double Y3 = U1 * g.CABG(J2).y + V1 * g.CABG(J1).y;                // 264
    double Z3 = (f.F7*U1*g.CABG(J2).z + f.F6*V1*g.CABG(J1).z)*K;    // 265

    // // 266 REM ----- REAL PART OF VECTOR POTENTIAL CONTRIBUTION
    double D1 = S.freq.W2() * (X3*T5 + Y3*T6 + Z3*T7);                         // 267

    X3 = U2 * g.CABG(J2).x + V2 * g.CABG(J1).x;                       // 268
    Y3 = U2 * g.CABG(J2).y + V2 * g.CABG(J1).y;                       // 269
    Z3 = (f.F7*U2*g.CABG(J2).z + f.F6*V2*g.CABG(J1).z)*K;           // 270

    // 271 REM ----- IMAGINARY PART OF VECTOR POTENTIAL CONTRIBUTION
    double D2 = S.freq.W2() * (X3*T5 + Y3*T6 + Z3*T7);                         // 272

    Sub_273_312(
        S,
        g,
        psi,
        f,
        J1, J2,
        T1, T2,
        U1, U2
        );

    // 313 REM ----- SUM INTO IMPEDANCE MATRIX
    S.zm.add(I, J, K * (D1 + U1),                                     // 314
                 K * (D2 + U2));                                    // 315
}
