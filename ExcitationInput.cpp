#include "SimulationState.hpp"
#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "ExcitationInput.hpp"
#include "InputFile.hpp"

// void ExcitationInput(SimulationState& S, int N, const std::string& fileName)
// {
//     std::ifstream fid(fileName);
//     std::string line, key;
//     int EM = 0, count = 0;
//     double VM = 0.0, VP = 0.0;

//     while (std::getline(fid, line)) {
//         std::istringstream in(line);
//         if (in >> key && key == "source" && in >> EM >> VM >> VP) count++;
//     }

//     if (count != 1 || EM < 1 || EM > N) {
//         std::cerr << "ERROR: Need one valid source line (pulse 1-" << N << ")\n";
//         exit(1);
//     }

void ExcitationInput(SimulationState& S, int N, const SourceInput& source)
{
    const int EM = source.pulse;
    const double VM = source.magnitude;
    const double VP = source.phase;

    if (EM < 1 || EM > N) {
        std::cerr << "ERROR: Source pulse must be 1-" << N << "\n";
        std::exit(1);
    }

    S.Ea.resize(2);
    S.La.resize(2);
    S.Ma.resize(2);

    S.NS = 1;
    S.Ea[1] = EM;
    S.La[1] = VM * std::cos(VP * S.P0);
    S.Ma[1] = VM * std::sin(VP * S.P0);

    if (S.FLG == 2) S.FLG = 1;
}


// #include "SimulationState.hpp"

// void ExcitationInput(SimulationState& S, int N)

// // global MP P0 FLG Ea La Ma NS
// {
//     S.Ea.resize(2);
//     S.La.resize(2);
//     S.Ma.resize(2);


//     // % 1429 REM ********** EXCITATION INPUT **********
//     // while 1
//     //     NS = 1;
//     //     if NS < 1, NS = 1; end
//     //     if NS <= MP, break, end
//     //     fprintf('NO. OF SOURCES EXCEEDS DIMENSION ...\n')
//     // end
//     // %
//     // for I = 1:NS
//     //     while 1
//     // res = [1,1,0] PULSE NO., VOLTAGE MAGNITUDE, PHASE (DEGREES) [E V P]

//     //int EM = 1;     // For a vertical monopole over ground plane
//     int EM = 5;     // For a dipole over free space
//     double VM = 1.0;
//     double VP = 0.0;


//     //if EM <= N, break, end
//     //         fprintf('PULSE NUMBER EXCEEDS NUMBER OF PULSES...\n')
//     //     end
//     //     %
//     S.NS = 1;
//     S.Ea[1] = EM;
//     S.La[1] = VM*std::cos(VP*S.P0);
//     S.Ma[1] = VM*std::sin(VP*S.P0);
//     // end
//     if (S.FLG == 2) S.FLG = 1;

//     return;
// }
