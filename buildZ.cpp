#include "ImpedanceMatrix.hpp"

void buildZ(SimulationState& S)

{
    // =========================
    // MAIN IMPEDANCE CALC LOOP
    // =========================

    const Geometry& g = S.geom;

    // REM ----- COMPUTE ROW I OF MATRIX (OBSERVATION LOOP)
    for (int I = 1; I <= g.N(); ++I)                        // 211
    {
        int I1 = std::abs(g.Cp(I, 1));                    // 212
        int I2 = std::abs(g.Cp(I, 2));                    // 213

        double F4i = std::copysign(g.Sa(I1), g.Cp(I, 1));     // 214
        double F5i = std::copysign(g.Sa(I2), g.Cp(I, 2));     // 215

        // 216 REM ----- R(M + 1/2) - R(M - 1/2) HAS COMPONENTS (T5,T6,T7)
        double T5 = F4i * g.CABG(I1).x + F5i * g.CABG(I2).x;    // 217
        double T6 = F4i * g.CABG(I1).y + F5i * g.CABG(I2).y;    // 218
        double T7 = F4i * g.CABG(I1).z + F5i * g.CABG(I2).z;    // 219

        if (g.Cp(I, 1) == -g.Cp(I, 2))
        {
            T7 = g.Sa(I1) * (g.CABG(I1).z + g.CABG(I2).z);
        }

        // 221 REM ----- COMPUTE COLUMN J OF ROW I (SOURCE LOOP)
        for (int J = 1; J <= g.N(); ++J)
        {
            int J1 = std::abs(g.Cp(J, 1));            // 223
            int J2 = std::abs(g.Cp(J, 2));            // 224
            PulseFlags f;
            f.F4 = (int) copysign(1, g.Cp(J, 1));   // 225
            f.F5 = (int) copysign(1, g.Cp(J, 2));   // 226
            f.F6 = 1;                                 // 227
            f.F7 = 1;                                 // 228

            // 229 REM ----- IMAGE LOOP
            for (int K = 1; K >= S.G; K -= 2)         // 230
            {
                if (!(g.Cp(J, 1) != -g.Cp(J, 2)))   // 231
                {
                    if (K < 0) continue;              // 232
                    f.F6 = f.F4;                            // 233
                    f.F7 = f.F5;                            // 234
                }
                f.F8 = 0;                             // 235
                if (K < 0)                            // 236
                {
                    // COMPUTE PSI AND GRADIENT OF SCALAR POTENTIAL CONTRIBUTION
                    Beta_247_315(S, f, I, J, K, J1, J2, T5, T6, T7); // 247 - 315
                }
                else {
                    // REM ----- SET FLAG TO AVOID REDUNANT CALCULATIONS
                    bool L238 = (I1 != I2);
                    bool L239 = ((g.CABG(I1).x + g.CABG(I1).y) == 0);
                    bool L240 = (g.Cp(I, 1) != g.Cp(I, 2));
                    bool L241 = (J1 != J2);
                    bool L242 = ((g.CABG(J1).x + g.CABG(J1).y) == 0);
                    bool L243 = (g.Cp(J, 1) != g.Cp(J, 2));

                    //  Tested with http://electronics-course.com/boolean-algebra
                    if ((L239 || !L240) && (L242 || !L243) && !L238 && !L241 )
                    {
                        if (I1 == J1) f.F8 = 1;             // 244
                        if (I == J) f.F8 = 2;           // 245
                    }

                    if (S.zm.real(I, J) == 0)                // 246
                    {
                        // COMPUTE PSI AND GRADIENT OF SCALAR POTENTIAL CONTRIBUTION
                        Beta_247_315(S, f, I, J, K, J1, J2, T5, T6, T7); // 247 - 315
                    }
                }
                // 316 REM ----- AVOID REDUNANT CALCULATIONS

                if (J < I) continue;                    // 317
                if (f.F8 == 0) continue;                    // 318
                S.zm.copy(I, J, J, I);                     // 319, 320

                // 321 REM ----- SEGMENTS ON SAME WIRE SAME DISTANCE APART HAVE SAME Z
                int P1 = J + 1;                           // 322
                if (P1 > g.N()) continue;                     // 323
                if (g.Cp(P1, 1) != g.Cp(P1, 2)) continue;   // 324
                if (!(g.Cp(P1, 2) == g.Cp(J, 2)))         // 325
                {
                    if (g.Cp(P1, 2) != -g.Cp(J, 2)) continue;         // 326
                    if ((g.CABG(J2).x + g.CABG(J2).y) != 0) continue; // 327
                }
                int P2 = I + 1;                           // 328
                if (P2 > g.N()) continue;                     // 329
                S.zm.copy(I, J, P2, P1);                       // 330, 331
            } // Next K                                     // 332
        } // Next J                                         // 333
    } // Next I                                             // 336
}
