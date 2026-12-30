#include <iostream>
#include <vector>
#include <iomanip>
#include "GeometryOutput.hpp"

void GeometryOutput(const Geometry& g)
{
    const int N = g.N();
    const int NW = g.NW();

    // Lokal kopia: utskriften visar en ansluten ände även efter att den fyllts i
    std::vector<std::vector<int>> Cp(N + 1, std::vector<int>(3, 0));
    for (int I = 1; I <= N; ++I) {
        Cp[I][1] = g.Cp(I, 1);
        Cp[I][2] = g.Cp(I, 2);
    }

    int K = 1;
    int J = 0;

    std::cout << std::fixed << std::setprecision(4);

    for (int I = 1; I <= N; ++I)
    {
        int I1 = 2 * g.Wp(I) - 1 + I;

        if (K > NW || K == J)
        {
            const Vec3 p = g.point(I1);
            std::cout << std::setw(8) << p.x << "\t"
                      << std::setw(8) << p.y << "\t"
                      << std::setw(8) << p.z << "\t"
                      << std::setw(7) << std::setprecision(5) << g.A(g.Wp(I)) << std::setprecision(4) << "\t"
                      << std::setw(4) << Cp[I][1] << "\t"
                      << std::setw(4) << Cp[I][2] << "\t"
                      << std::setw(4) << I << "\n";

            if (I == g.Na(K, 2) ||
                g.Na(K, 1) == g.Na(K, 2) ||
                Cp[I][2] == 0)
            {
                K++;
            }

            if (Cp[I][1] == 0)
                Cp[I][1] = g.Wp(I);

            if (Cp[I][2] == 0)
                Cp[I][2] = g.Wp(I);

            if (!((K == NW) && (g.Na(K, 1) == 0) && (g.Na(K, 2) == 0)))
            {
                if (!((I == N) && (K < NW)))
                    continue;
            }
        }

        while (true)
        {
            J = K;

            std::cout << "WIRE NO."
                      << std::setw(3) << K
                      << "\t COORDINATES\t\t\t\t\t\t  CONNECTION\tPULSE\n";

            std::cout << "  X      Y      Z    RADIUS\tEND 1\tEND 2\t NO.\n";

            if (g.Na(K, 1) != 0 || g.Na(K, 2) != 0)
            {
                const Vec3 p = g.point(I1);
                std::cout << std::setw(8) << p.x << "\t"
                          << std::setw(8) << p.y << "\t"
                          << std::setw(8) << p.z << "\t"
                          << std::setw(6) << std::setprecision(5) << g.A(g.Wp(I)) << std::setprecision(4) << "\t"
                          << std::setw(4) << Cp[I][1] << "\t"
                          << std::setw(4) << Cp[I][2] << "\t"
                          << std::setw(4) << I << "\n";

                if (I == g.Na(K, 2) ||
                    g.Na(K, 1) == g.Na(K, 2) ||
                    Cp[I][2] == 0)
                {
                    K++;
                }

                if (Cp[I][1] == 0)
                    Cp[I][1] = g.Wp(I);

                if (Cp[I][2] == 0)
                    Cp[I][2] = g.Wp(I);

                if (!((K == NW) && (g.Na(K, 1) == 0) && (g.Na(K, 2) == 0)))
                {
                    if (!((I == N) && (K < NW)))
                        break;
                }
            }
            else
            {
                K++;

                if (K > NW)
                    break;
            }
        }
    }

    std::cout << "Leaving GeometryOutput. " << std::endl;
}
