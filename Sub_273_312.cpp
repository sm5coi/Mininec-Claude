#include <cmath>
#include "ImpedanceMatrix.hpp"

void Sub_273_312(
    const SimulationState& S,
    const Geometry& g,
    PsiArgs psi,
    const PulseFlags& f,
    int J1, int J2,
    double T1, double T2,
    double& U1, double& U2)
{
    //    auto& Sa  = g.Sa;
    // auto& SRM = S.SRM;
    // auto& Xa  = g.Xa;
    // auto& Ya  = g.Ya;
    // auto& Za  = g.Za;
    // auto& W   = S.W;

    // 273 REM ----- COMPUTE PSI(M+1/2,N,N+1)
    psi.P1 = psi.P1 + 0.5;              // 274
    if (f.F8 == 2) psi.P1 = psi.P1 - 1; // 275
    psi.P2 = psi.P3;                    // 276
    psi.P3 = psi.P3 + 1.0;              // 277
    psi.P4 = J2;                      // 278

    double T1_local = T1;
    double T2_local = T2;

    double U5 = 0.0;
    double U6 = 0.0;

    // ===== FIRST CALL =====
    if (f.F8 != 1)                              // 279
    {
        ScalarPotentialPsi(S, psi, T1_local, T2_local);         // 283

        if (f.F8 < 2)                           // 284
        {
            U5 = T1_local;                      // 288
            U6 = T2_local;                      // 289
        }
        else
        {
            U1 = (2*T1_local - 4*U1*f.F5) / g.Sa(J1);   // 285
            U2 = (2*T2_local - 4*U2*f.F5) / g.Sa(J1);   // 286
            return;
        }
    }
    else
    {
        U5 = f.F5 * U1 + T1_local;      // 280
        U6 = f.F5 * U2 + T2_local;      // 281
    }

    // ===== SECOND CALL =====

    // 290 REM ----- COMPUTE PSI(M-1/2,N,N+1)
    psi.P1 = psi.P1 - 1;                        // 291

    ScalarPotentialPsi(S, psi, T1_local, T2_local);         // 292

    U1 = (T1_local - U5) / g.Sa(J2);    //293
    U2 = (T2_local - U6) / g.Sa(J2);    // 294
    //}

    // ===== THIRD CALL =====
    // BASIC 296–299
    // 295 REM ----- COMPUTE PSI(M+1/2,N-1,N)
    psi.P1 = psi.P1 + 1;        // 296
    psi.P3 = psi.P2;            // 297
    psi.P2 = psi.P2 - 1.0;      // 298
    psi.P4 = J1;              // 299

    ScalarPotentialPsi(S, psi, T1_local, T2_local);             // 300

    double U3 = T1_local;                       // 301
    double U4 = T2_local;                       // 302

    // BASIC 304–309
    // 303 REM ----- COMPUTE PSI(M-1/2,N-1,N)
    if (f.F8 < 1)                               // 304
    {
        psi.P1 = psi.P1 - 1;                        // 308

        ScalarPotentialPsi(S, psi, T1_local, T2_local);         // 309
    }
    else
    {
        T1_local = U5;                          // 305
        T2_local = U6;                          // 306
    }

    // 310 REM ----- GRADIENT OF SCALAR POTENTIAL CONTRIBUTION

    U1 = U1 + (U3 - T1_local) / g.Sa(J1);       // 311
    U2 = U2 + (U4 - T2_local) / g.Sa(J1);       // 312
}
