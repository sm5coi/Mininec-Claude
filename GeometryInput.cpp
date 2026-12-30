#include <iostream>
#include <cmath>
#include "GeometryInput.hpp"
#include "GeometryOutput.hpp"
#include "Connections.hpp"
#include "ExcitationInput.hpp"
#include "SimulationState.hpp"

Geometry GeometryInput(SimulationState& S, const InputFile& input)
{
    Geometry g_;

    const std::vector<WireInput>& wires = input.wires();
    if (wires.empty() || wires.size() > static_cast<size_t>(S.MW)) {
        std::cerr << "ERROR: Wrong number of wires\n";
        exit(1);
    }
    g_.m_NW = static_cast<int>(wires.size());

    g_.m_N = 0;  // 1162

    // resize arrays generously
    g_.A.resize(S.MW+1);

    g_.Sa.resize(S.MW+1);
    g_.CABG.resize(S.MW+1);

    g_.ELM.assign(S.MW+S.MP, Vec3{});

    // make Cp, Wp, Na large enough for pulses
    g_.Cp.resize(S.MP+1, std::vector<int>(3, 0));
    g_.Wp.resize(S.MP+1, 0);
    g_.Na.resize(S.MW+1, std::vector<int>(3, 0));

    g_.points.resize(S.MS+1);           // 6

    for (int I = 1; I <= g_.m_NW; I++) {   // 1163
        int S1 = wires[I-1].segments;
        const Vec3 XYZ1 = wires[I-1].end1;
        const Vec3 XYZ2 = wires[I-1].end2;
        g_.A[I] = wires[I-1].radius;

        // MATLAB: [ELM,I1,I2] = Connections(...)
        int I1 = 0;
        int I2 = 0;

        // 1184
        Connections(I, g_.m_NW, S.G, XYZ1, XYZ2, g_.A, S1, g_.ELM, g_.J1a, g_.J2a, I1, I2);

        // direction cosines

        const Vec3 XYZ3 = XYZ2 - XYZ1;      // 1190-1192
        const double D = XYZ3.length();     // 1193

        g_.CABG[I].x = XYZ3.x/D;  // 1194
        g_.CABG[I].y = XYZ3.y/D;  // 1195
        g_.CABG[I].z = XYZ3.z/D;  // 1196

        g_.Sa[I] = (D / S1);        // 1197

        // Compute connectivity data (Pulse N1 to N)
        int N1 = g_.m_N + 1;          // 1199
        g_.Na[I][1] = N1;           // 1200

        if (S1 == 1 && I1 == 0)     // 1201
            g_.Na[I][1] = 0;

        g_.m_N = N1 + S1;             // 1202

        if (I1 == 0) g_.m_N--;        // 1203
        if (I2 == 0) g_.m_N--;        // 1204

        g_.Na[I][2] = g_.m_N;         // 1206

        if (S1 == 1 && I2 == 0)     // 1207
            g_.Na[I][2] = 0;

            // Fill Cp and Wp
        if (g_.m_N >= N1) {           // 1208

            for (int J = N1; J <= g_.m_N; ++J) {  // 1209 - 1213
                g_.Cp[J][1] = I;
                g_.Cp[J][2] = I;
                g_.Wp[J] = I;
            }

            g_.Cp[N1][1] = I1;      // 1214
            g_.Cp[g_.m_N][2] = I2;    // 1215

            // Compute coordinates of break points
            int I1idx = N1 + 2*(I-1);   //1217
            int I3 = I1idx;             // 1218

            g_.points[I1idx] = XYZ1;        // 1219-1221

            if (g_.Cp[N1][1] != 0) {    // 1222
                int II = std::abs(g_.Cp[N1][1]);                        // 1223
                double F3 = (g_.Cp[N1][1] > 0 ? 1 : -1) * g_.Sa[II];    // 1224

                Vec3& p = g_.points[I1idx];
                p.x -= F3 * g_.CABG[II].x;                    // 1225
                p.y -= F3 * g_.CABG[II].y;                    // 1226
                if (g_.Cp[N1][1] == -I) F3 = -F3;              // 1227
                p.z -= F3 * g_.CABG[II].z;                    // 1228

                I3++;                                                   // 1229
            }

            int I6 = g_.m_N + 2*I;                                        // 1230

            for (int I4 = I1idx+1; I4 <= I6; ++I4) {                    // 1231
                int J = I4 - I3;                                        // 1232

                g_.points[I4] = {XYZ1.x + J*XYZ3.x/S1,                // 1233-1235
                                 XYZ1.y + J*XYZ3.y/S1,
                                 XYZ1.z + J*XYZ3.z/S1};
            }

            if (g_.Cp[g_.m_N][2] != 0) {                                  // 1237
                int II = std::abs(g_.Cp[g_.m_N][2]);                      // 1238
                double F3 = (g_.Cp[g_.m_N][2] > 0 ? 1 : -1) * g_.Sa[II];  // 1239

                int I3x = I6 - 1;                                       // 1240

                const Vec3 q = g_.points[I3x];
                Vec3& p = g_.points[I6];
                p.x = q.x + F3*g_.CABG[II].x;                 // 1241
                p.y = q.y + F3*g_.CABG[II].y;                 // 1242
                if (I == -g_.Cp[g_.m_N][2]) F3 = -F3;            // 1243
                p.z = q.z + F3*g_.CABG[II].z;                 // 1244
            }
        }
        else {
            // single segment  0 pulse case
            int I1idx = N1 + 2*(I-1);           // 1247

            g_.points[I1idx]   = XYZ1;      // 1248-1250
            g_.points[I1idx+1] = XYZ2;      // 1252-1254

        }

    } // end FOR

    //   GEOMETRY OUTPUT
    g_.Cp = GeometryOutput(g_.m_N, g_.Wp, g_.m_NW, g_.Na, g_, g_.A, g_.Cp);
    ExcitationInput(S, g_.m_N, input.source());

    S.FLG = 0;

    return g_;
}
