// Nu med Qt 6.12.1
#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <sstream>

#include "SimulationState.hpp"
#include "ExcitationInput.hpp"
#include "ImpedanceMatrix.hpp"
#include "LoadsInput.hpp"
#include "MediaInput.hpp"
#include "PrintCurrents.hpp"
#include "PrintFarField.hpp"
#include "SourceData.hpp"
#include "InputFile.hpp"

using namespace std;



void NearField() {
    // TODO: Implement
}

// =================================
// ========== MAIN PROGRAM =========
// =================================
//int main() {

int main(int argc, char* argv[]) {
        const std::string fileName = argc > 1 ? argv[1] : "MININEC_DIPOLE.INP";

#ifdef _WIN32
    // Kör "chcp 65001" bara på Windows
    system("chcp 65001 > nul");
#endif

    SimulationState S;

    std::cout << S.BSd << S.BSd << std::endl;

    const InputFile input(fileName);
    S.freq = Frequency(input.frequency());
    S.freq.printWaveLength();
    S.G = input.environment();
    std::cout << "INPUT FILE: " << std::filesystem::absolute(fileName).string() << std::endl;
    MediaInput(S, input);                           // 1379
    S.geom = Geometry(input);
    ExcitationInput(S, input.sources());
    LoadsInput(S, input.loads());
    S.FLG = 0;      // 1296

    const Currents currents = ImpedanceMatrix(S);   // 497
    const double PWR = SourceData(S, currents);     // 476
    PrintCurrents(S, currents);                     // 499
    PrintFarField(S, currents, PWR, input.farFields());     // 621

    /*

     do {
        std::cout << std::endl;
        std::cout << "   G - CHANGE GEOMETRY     C - COMPUTE/DISPLAY CURRENTS\n";
        std::cout << "   E - CHANGE ENVIRONMENT  P - COMPUTE FAR-FIELD PATTERNS\n";
        std::cout << "   X - CHANGE EXCITATION   N - COMPUTE NEAR-FIELDS\n";
        std::cout << "   L - CHANGE LOADS\n";
        std::cout << "   F - CHANGE FREQUENCY    Q - QUIT\n\n";

        std::cout << "   COMMAND ";
        std::cin >> S.CSd;

        S.CSd = std::toupper(S.CSd);

        switch (S.CSd) {
        case 'A':
            cout << "Du valde A: Hej!\n";
            break;

        case 'B':
            cout << "Du valde B: Talet är 42.\n";
            break;
        case 'C':
            cout << "COMPUTE/DISPLAY CURRENTS\n";
            PrintCurrents(S, g);
            break;
        case 'Q':
            cout << "Programmet avslutas.\n";
            break;

        default:
            cout << "Ogiltigt val, försök igen.\n";
        }

    } while (S.CSd != 'Q');

*/

    return 0;
}

// https://chatgpt.com/s/t_695774e61f8c8191922e1140fb1844b8
