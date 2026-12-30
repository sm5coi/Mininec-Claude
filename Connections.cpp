#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include "Connections.hpp"

static void WriteConnection(
    // const std::vector<double>& XYZ1,
    // const std::vector<double>& XYZ2,
    const Vec3& XYZ1,
    const Vec3& XYZ2,
    int I1,
    int I2,
    double A,
    int S1)
{
    std::cout << "   In WriteConnection()\n";
    std::cout << "            COORDINATES                          END          NO. OF\n";
    std::cout << "   X           Y           Z        RADIUS       CONNECTION   SEGMENTS\n";

    std::cout << std::fixed;
    std::cout.precision(3);

    std::cout << XYZ1.x << "\t" << XYZ1.y << "\t" << XYZ1.z
              << "\t\t" << I1 << "\n";

    std::cout << XYZ2.x << "\t" << XYZ2.y << "\t" << XYZ2.z
              << "\t" << std::setprecision(5) << A << std::setprecision(3)
              << "\t" << I2 << "\t " << S1 << "\n\n";

}

// ======================================================================
// TRANSLATED FUNCTION
// ======================================================================

void Connections(
    int I,
    int NW,
    int G,
    // const std::vector<double>& XYZ1,
    // const std::vector<double>& XYZ2,
    const Vec3& XYZ1,
    const Vec3& XYZ2,
    const std::vector<double>& A,
    int S1,
    // std::vector<std::vector<double>>& ELM,
    std::vector<Vec3>& ELM,
    std::vector<int>& J1a,
    std::vector<std::vector<int>>& J2a,
    int &I1,
    int &I2)
{


    // Ensure J arrays allocated
    if ((int)J1a.size() < NW + 5)
        J1a.resize(NW + 5, 0);
    if ((int)J2a.size() < NW + 5)
        J2a.resize(NW + 5, std::vector<int>(3, 0));

    // Equivalent logic
    // ELM[I][1] = XYZ1.x;
    // ELM[I][2] = XYZ1.y;
    // ELM[I][3] = XYZ1.z;

    // ELM[I+NW][1] = XYZ2.x;
    // ELM[I+NW][2] = XYZ2.y;
    // ELM[I+NW][3] = XYZ2.z;

    ELM[I]    = XYZ1;
    ELM[I+NW] = XYZ2;

    int Gp = 0;
    I1 = 0;
    I2 = 0;

    J1a[I] = 0;

    J2a[I][1] = -I;
    J2a[I][2] = -I;

    // ======================================================================
    // CASE 1: FREE SPACE (G == 1)
    // ======================================================================

    if (G == 1) {

        if (I == 1) {
            WriteConnection(XYZ1, XYZ2, I1, I2, A[I], S1);
            return;
        }

        for (int J = 1; J <= I-1; ++J) {

            // END1 to END1
            // if (XYZ1.x == ELM[J][1] &&
            //     XYZ1.y == ELM[J][2] &&
            //     XYZ1.z == ELM[J][3])
            if (XYZ1 == ELM[J])          // END1 to END1
            {
                I1 = -J;
                J2a[I][1] = J;
                if (J2a[J][1] == -J) J2a[J][1] = J;
                break;
            }

            // END1 to END2
            // if (XYZ1.x == ELM[J+NW][1] &&
            //     XYZ1.y == ELM[J+NW][2] &&
            //     XYZ1.z == ELM[J+NW][3])
            if (XYZ1 == ELM[J+NW])       // END1 to END2
            {
                I1 = J;
                J2a[I][1] = J;
                if (J2a[J][2] == -J) J2a[J][2] = J;
                break;
            }
        }

    }

    // ======================================================================
    // CASE 2: GROUND PLANE (G == -1)
    // ======================================================================

    else if (G == -1) {

        if (XYZ1.z == 0) {
            I1 = -I;
            J1a[I] = -1;
        }
        else {
            if (XYZ2.z == 0) {
                I2 = -I;
                J1a[I] = 1;
                Gp = 1;
            }
            if (I == 1) {
                WriteConnection(XYZ1, XYZ2, I1, I2, A[I], S1);
                return;
            }

            for (int J = 1; J <= I-1; ++J) {

                // if (XYZ1.x == ELM[J][1] &&
                //     XYZ1.y == ELM[J][2] &&
                //     XYZ1.z == ELM[J][3])
                if (XYZ1 == ELM[J])          // END1 to END1
                {
                    I1 = -J;
                    J2a[I][1] = J;
                    if (J2a[J][1] == -J) J2a[J][1] = J;
                    break;
                }

                // if (XYZ1.x == ELM[J+NW][1] &&
                //     XYZ1.y == ELM[J+NW][2] &&
                //     XYZ1.z == ELM[J+NW][3])
                if (XYZ1 == ELM[J+NW])       // END1 to END2
                {
                    I1 = J;
                    J2a[I][1] = J;
                    if (J2a[J][2] == -J) J2a[J][2] = J;
                    break;
                }
            }
        }

    }

    // ======================================================================
    // ERROR CASE
    // ======================================================================
    else {
        std::cerr << "Erroneous Environment Variable!\n";
        return;
    }

    // ======================================================================
    // POST-GROUND-CASE OPTIONAL END2 CHECKS
    // ======================================================================

    if (Gp != 1) {

        if (I != 1) {
            for (int J = 1; J <= I-1; ++J) {

                // if (XYZ2.x == ELM[J+NW][1] &&
                //     XYZ2.y == ELM[J+NW][2] &&
                //     XYZ2.z == ELM[J+NW][3])
                if (XYZ2 == ELM[J+NW])       // END2 to END2
                {
                    I2 = -J;
                    J2a[I][2] = J;
                    if (J2a[J][2] == -J) J2a[J][2] = J;
                    break;
                }

                // if (XYZ2.x == ELM[J][1] &&
                //     XYZ2.y == ELM[J][2] &&
                //     XYZ2.z == ELM[J][3])
                if (XYZ2 == ELM[J])          // END2 to END1
                {
                    I2 = J;
                    J2a[I][2] = J;
                    if (J2a[J][1] == -J) J2a[J][1] = J;
                    break;
                }
            }
        }
    }

    WriteConnection(XYZ1, XYZ2, I1, I2, A[I], S1);
}
