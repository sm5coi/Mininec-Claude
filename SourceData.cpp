#include "SourceData.hpp"
#include <complex>
#include <vector>
#include <iostream>
#include <iomanip>

using namespace std;

double SourceData(const SimulationState& S, const Currents& currents)
{
    // 476 REM ********** SOURCE DATA **********

    cout << endl << S.BSd << " SOURCE DATA " << S.BSd << endl;

    double PWR = 0;            // 479
    for (const Source& source : S.sources)
    {
        double cR = real(currents[source.pulse()]);
        double cI = imag(currents[source.pulse()]);
        double T = cR*cR + cI*cI;
        double T1 = (source.real()*cR + source.imag()*cI)/T;
        double T2 = (source.imag()*cR - source.real()*cI)/T;
        double O2 = (source.real()*cR + source.imag()*cI)/2;
        PWR = PWR + O2;

        cout << "PULSE " << source.pulse() << " VOLTAGE = "
             << std::fixed << std::setprecision(4) << source.real()
             << " , " << source.imag() <<"j" << endl; // Ea(I), La(I),Ma(I));

        cout << "CURRENT = " << std::scientific << std::setprecision(5) << cR
             << " , " << cI << "j" << endl;

        cout << "IMPEDANCE = " << T1 << " , " << T2 << "j" << endl;

        cout << "POWER = " << std::fixed << std::setprecision(8) << O2 << " WATTS" << endl;

        cout << std::setprecision(5);
    }

    if (S.sources.size() > 1)       // 493, 494
    {
        cout << endl << "TOTAL POWER = " << std::fixed << std::setprecision(8) << PWR << " WATTS" << endl;
        cout << std::setprecision(5);
    }

    return PWR;
}
