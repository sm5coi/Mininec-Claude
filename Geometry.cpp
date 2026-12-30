#include <iostream>
#include <cmath>
#include <algorithm>
#include "Geometry.hpp"
#include "InputFile.hpp"
#include "GeometryOutput.hpp"
#include "Connections.hpp"
#include "ExcitationInput.hpp"
#include "SimulationState.hpp"

Geometry::Geometry(SimulationState& S, const InputFile& input)
{
    const std::vector<WireInput>& wires = input.wires();
    if (wires.empty()) {
        std::cerr << "ERROR: Wrong number of wires\n";
        exit(1);
    }
    m_NW = static_cast<int>(wires.size());

    m_N = 0;  // 1162

    // Storlekarna bestäms av antennen (MININEC3 hade fasta gränser)
    int segments = 0;
    for (const WireInput& w : wires) segments += std::max(0, w.segments);
    const int maxPulses = segments + m_NW;          // högst en extra puls per tråd
    const int maxPoints = maxPulses + 2*m_NW;       // två extra brytpunkter per tråd

    m_A.resize(m_NW+1);

    m_Sa.resize(m_NW+1);
    m_CABG.resize(m_NW+1);

    m_ELM.assign(2*m_NW+1, Vec3{});

    m_Cp.resize(maxPulses+1, std::vector<int>(3, 0));
    m_Wp.resize(maxPulses+1, 0);
    m_Na.resize(m_NW+1, std::vector<int>(3, 0));

    m_points.resize(maxPoints+1);      // 6

    for (int I = 1; I <= m_NW; I++) {   // 1163
        int S1 = wires[I-1].segments;
        const Vec3 XYZ1 = wires[I-1].end1;
        const Vec3 XYZ2 = wires[I-1].end2;
        m_A[I] = wires[I-1].radius;

        // MATLAB: [ELM,I1,I2] = Connections(...)
        int I1 = 0;
        int I2 = 0;

        // 1184
        Connections(I, m_NW, S.G, XYZ1, XYZ2, m_A, S1, m_ELM, m_J1a, m_J2a, I1, I2);

        // direction cosines

        const Vec3 XYZ3 = XYZ2 - XYZ1;      // 1190-1192
        const double D = XYZ3.length();     // 1193

        m_CABG[I].x = XYZ3.x/D;  // 1194
        m_CABG[I].y = XYZ3.y/D;  // 1195
        m_CABG[I].z = XYZ3.z/D;  // 1196

        m_Sa[I] = (D / S1);        // 1197

        // Compute connectivity data (Pulse N1 to N)
        int N1 = m_N + 1;          // 1199
        m_Na[I][1] = N1;           // 1200

        if (S1 == 1 && I1 == 0)     // 1201
            m_Na[I][1] = 0;

        m_N = N1 + S1;             // 1202

        if (I1 == 0) m_N--;        // 1203
        if (I2 == 0) m_N--;        // 1204

        m_Na[I][2] = m_N;         // 1206

        if (S1 == 1 && I2 == 0)     // 1207
            m_Na[I][2] = 0;

            // Fill Cp and Wp
        if (m_N >= N1) {           // 1208

            for (int J = N1; J <= m_N; ++J) {  // 1209 - 1213
                m_Cp[J][1] = I;
                m_Cp[J][2] = I;
                m_Wp[J] = I;
            }

            m_Cp[N1][1] = I1;      // 1214
            m_Cp[m_N][2] = I2;    // 1215

            // Compute coordinates of break points
            int I1idx = N1 + 2*(I-1);   //1217
            int I3 = I1idx;             // 1218

            m_points[I1idx] = XYZ1;        // 1219-1221

            if (m_Cp[N1][1] != 0) {    // 1222
                int II = std::abs(m_Cp[N1][1]);                        // 1223
                double F3 = (m_Cp[N1][1] > 0 ? 1 : -1) * m_Sa[II];    // 1224

                Vec3& p = m_points[I1idx];
                p.x -= F3 * m_CABG[II].x;                    // 1225
                p.y -= F3 * m_CABG[II].y;                    // 1226
                if (m_Cp[N1][1] == -I) F3 = -F3;              // 1227
                p.z -= F3 * m_CABG[II].z;                    // 1228

                I3++;                                                   // 1229
            }

            int I6 = m_N + 2*I;                                        // 1230

            for (int I4 = I1idx+1; I4 <= I6; ++I4) {                    // 1231
                int J = I4 - I3;                                        // 1232

                m_points[I4] = {XYZ1.x + J*XYZ3.x/S1,                // 1233-1235
                                 XYZ1.y + J*XYZ3.y/S1,
                                 XYZ1.z + J*XYZ3.z/S1};
            }

            if (m_Cp[m_N][2] != 0) {                                  // 1237
                int II = std::abs(m_Cp[m_N][2]);                      // 1238
                double F3 = (m_Cp[m_N][2] > 0 ? 1 : -1) * m_Sa[II];  // 1239

                int I3x = I6 - 1;                                       // 1240

                const Vec3 q = m_points[I3x];
                Vec3& p = m_points[I6];
                p.x = q.x + F3*m_CABG[II].x;                 // 1241
                p.y = q.y + F3*m_CABG[II].y;                 // 1242
                if (I == -m_Cp[m_N][2]) F3 = -F3;            // 1243
                p.z = q.z + F3*m_CABG[II].z;                 // 1244
            }
        }
        else {
            // single segment  0 pulse case
            int I1idx = N1 + 2*(I-1);           // 1247

            m_points[I1idx]   = XYZ1;      // 1248-1250
            m_points[I1idx+1] = XYZ2;      // 1252-1254

        }

    } // end FOR

    //   GEOMETRY OUTPUT
    GeometryOutput(*this);
    completeConnections();
    ExcitationInput(S, m_N, input.source());

    S.FLG = 0;
}

// Fria ändar (0) får trådens eget nummer (MININEC3: i geometriutskriften)
void Geometry::completeConnections()
{
    for (int I = 1; I <= m_N; ++I) {                 // 12660
        if (m_Cp[I][1] == 0) m_Cp[I][1] = m_Wp[I];   // 12820
        if (m_Cp[I][2] == 0) m_Cp[I][2] = m_Wp[I];   // 12830
    }
}
