#include <iostream>
#include <cmath>
#include "GeometryInput.hpp"
#include "GeometryOutput.hpp"
#include "Connections.hpp"
#include "ExcitationInput.hpp"
#include "SimulationState.hpp"

GeometryData GeometryInput(SimulationState& S, const InputFile& input)
{
    GeometryData g_;

    const std::vector<WireInput>& wires = input.wires();
    if (wires.empty() || wires.size() > static_cast<size_t>(S.MW)) {
        std::cerr << "ERROR: Wrong number of wires\n";
        exit(1);
    }
    g_.NW = static_cast<int>(wires.size());

    g_.N = 0;  // 1162

    // resize arrays generously
    g_.A.resize(S.MW+1);

    g_.Sa.resize(S.MW+1);
    g_.CABG.resize(S.MW+1, std::vector<double>(4, 0.0));

    // g_.ELM.assign(S.MW+S.MP, std::vector<double>(4, 0.0));
    g_.ELM.assign(S.MW+S.MP, Vec3{});

    // make Cp, Wp, Na large enough for pulses
    g_.Cp.resize(S.MP+1, std::vector<int>(3, 0));
    g_.Wp.resize(S.MP+1, 0);
    g_.Na.resize(S.MW+1, std::vector<int>(3, 0));

    // g_.Xa.resize(S.MS+1);               // 6
    // g_.Ya.resize(S.MS+1);               // 6
    // g_.Za.resize(S.MS+1);               // 6

    g_.points.resize(S.MS+1);           // 6

    for (int I = 1; I <= g_.NW; I++) {   // 1163
        int S1 = wires[I-1].segments;
        const Vec3 XYZ1 = wires[I-1].end1;
        const Vec3 XYZ2 = wires[I-1].end2;
        // std::vector<double> XYZ1 = wires[I-1].end1;
        // std::vector<double> XYZ2 = wires[I-1].end2;
        g_.A[I] = wires[I-1].radius;

        // MATLAB: [ELM,I1,I2] = Connections(...)
        int I1 = 0;
        int I2 = 0;

        // 1184
        Connections(I, g_.NW, S.G, XYZ1, XYZ2, g_.A, S1, g_.ELM, g_.J1a, g_.J2a, I1, I2);

        // direction cosines
        //std::vector<double> XYZ3(4);

        // XYZ3.x = XYZ2.x - XYZ1.x;    // 1190
        // XYZ3.y = XYZ2.y - XYZ1.y;    // 1191
        // XYZ3.z = XYZ2.z - XYZ1.z;    // 1192
        const Vec3 XYZ3 = XYZ2 - XYZ1;      // 1190-1192
        const double D = XYZ3.length();     // 1193

        //double D = std::sqrt(XYZ3.x*XYZ3.x + XYZ3.y*XYZ3.y + XYZ3.z*XYZ3.z); // 1193

        g_.CABG[I][1] = XYZ3.x/D;  // 1194
        g_.CABG[I][2] = XYZ3.y/D;  // 1195
        g_.CABG[I][3] = XYZ3.z/D;  // 1196

        g_.Sa[I] = (D / S1);        // 1197

        // Compute connectivity data (Pulse N1 to N)
        int N1 = g_.N + 1;          // 1199
        g_.Na[I][1] = N1;           // 1200

        if (S1 == 1 && I1 == 0)     // 1201
            g_.Na[I][1] = 0;

        g_.N = N1 + S1;             // 1202

        if (I1 == 0) g_.N--;        // 1203
        if (I2 == 0) g_.N--;        // 1204

        g_.Na[I][2] = g_.N;         // 1206

        if (S1 == 1 && I2 == 0)     // 1207
            g_.Na[I][2] = 0;

            // Fill Cp and Wp
        if (g_.N >= N1) {           // 1208

            for (int J = N1; J <= g_.N; ++J) {  // 1209 - 1213
                g_.Cp[J][1] = I;
                g_.Cp[J][2] = I;
                g_.Wp[J] = I;
            }

            g_.Cp[N1][1] = I1;      // 1214
            g_.Cp[g_.N][2] = I2;    // 1215

            // Compute coordinates of break points
            int I1idx = N1 + 2*(I-1);   //1217
            int I3 = I1idx;             // 1218

            // g_.Xa[I1idx] = XYZ1.x;     // 1219
            // g_.Ya[I1idx] = XYZ1.y;     // 1220
            // g_.Za[I1idx] = XYZ1.z;     // 1221

            // g_.points[I1idx] = {XYZ1.x, XYZ1.y, XYZ1.z};             // 1219-1221
            g_.points[I1idx] = XYZ1;        // 1219-1221

            if (g_.Cp[N1][1] != 0) {    // 1222
                int II = std::abs(g_.Cp[N1][1]);                        // 1223
                double F3 = (g_.Cp[N1][1] > 0 ? 1 : -1) * g_.Sa[II];    // 1224

/*                g_.Xa[I1idx] -= F3 * g_.CABG[II][1];                    // 1225
                g_.Ya[I1idx] -= F3 * g_.CABG[II][2];                    // 1226
                // 1227 IF (C%(N1,1)=-I THEN F3 = -F3
                if (g_.Cp[N1][1] == -I) F3 = -F3;
                g_.Za[I1idx] -= F3 * g_.CABG[II][3];  */                  // 1228

                Vec3& p = g_.points[I1idx];
                p.x -= F3 * g_.CABG[II][1];                    // 1225
                p.y -= F3 * g_.CABG[II][2];                    // 1226
                if (g_.Cp[N1][1] == -I) F3 = -F3;              // 1227
                p.z -= F3 * g_.CABG[II][3];                    // 1228

                I3++;                                                   // 1229
            }

            int I6 = g_.N + 2*I;                                        // 1230

            for (int I4 = I1idx+1; I4 <= I6; ++I4) {                    // 1231
                int J = I4 - I3;                                        // 1232
                // g_.Xa[I4] = XYZ1.x + J*XYZ3.x/S1;                     // 1233
                // g_.Ya[I4] = XYZ1.y + J*XYZ3.y/S1;                     // 1234
                // g_.Za[I4] = XYZ1.z + J*XYZ3.z/S1;                     // 1235

                g_.points[I4] = {XYZ1.x + J*XYZ3.x/S1,                // 1233-1235
                                 XYZ1.y + J*XYZ3.y/S1,
                                 XYZ1.z + J*XYZ3.z/S1};
            }

            if (g_.Cp[g_.N][2] != 0) {                                  // 1237
                int II = std::abs(g_.Cp[g_.N][2]);                      // 1238
                double F3 = (g_.Cp[g_.N][2] > 0 ? 1 : -1) * g_.Sa[II];  // 1239

                int I3x = I6 - 1;                                       // 1240
                // g_.Xa[I6] = g_.Xa[I3x] + F3*g_.CABG[II][1];             // 1241
                // g_.Ya[I6] = g_.Ya[I3x] + F3*g_.CABG[II][2];             // 1242
                // // 1243 IF I=-C%(N,2) THEN F3=-F3
                // if (I == -g_.Cp[g_.N][2]) F3 = -F3;
                // g_.Za[I6] = g_.Za[I3x] + F3*g_.CABG[II][3];             // 1244

                const Vec3 q = g_.points[I3x];
                Vec3& p = g_.points[I6];
                p.x = q.x + F3*g_.CABG[II][1];                 // 1241
                p.y = q.y + F3*g_.CABG[II][2];                 // 1242
                if (I == -g_.Cp[g_.N][2]) F3 = -F3;            // 1243
                p.z = q.z + F3*g_.CABG[II][3];                 // 1244
            }
        }
        else {
            // single segment  0 pulse case
            int I1idx = N1 + 2*(I-1);           // 1247

            // g_.Xa[I1idx]   = XYZ1.x;           // 1248
            // g_.Ya[I1idx]   = XYZ1.y;           // 1249
            // g_.Za[I1idx]   = XYZ1.z;           // 1250

            // g_.Xa[I1idx+1] = XYZ2.x;           // 1252
            // g_.Ya[I1idx+1] = XYZ2.y;           // 1253
            // g_.Za[I1idx+1] = XYZ2.z;           // 1254

            g_.points[I1idx]   = XYZ1;      // 1248-1250
            g_.points[I1idx+1] = XYZ2;      // 1252-1254

            // g_.points[I1idx]   = {XYZ1.x, XYZ1.y, XYZ1.z};
            // g_.points[I1idx+1] = {XYZ2.x, XYZ2.y, XYZ2.z};
        }

    } // end FOR

    //   GEOMETRY OUTPUT
    //g_.Cp = GeometryOutput(g_.N, g_.Wp, g_.NW, g_.Na, g_.Xa, g_.Ya, g_.Za, g_.A, g_.Cp);
    g_.Cp = GeometryOutput(g_.N, g_.Wp, g_.NW, g_.Na, g_, g_.A, g_.Cp);
    ExcitationInput(S, g_.N, input.source());

    S.FLG = 0;

    return g_;
}
