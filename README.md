# Mininec-Claude

MININEC3 (J.C. Logan och J.W. Rockway, 1986) omskrivet från BASIC till
objektorienterad C++. Programmet beräknar strömmar och matningsimpedans för
trådantenner, i fri rymd eller över perfekt ledande jord.

BASIC-programmet finns i `mininec4/MININEC4.BAS` och är facit. Siffrorna i
kodens kommentarer är MININEC3:s radnummer. Samma rad i `MININEC4.BAS` har
tio gånger så högt nummer, till exempel 497 och 4970. Femsiffriga nummer i
kommentarerna gäller `MININEC4.BAS`.

## Bygga och testa

    cmake -S . -B build/Debug
    cmake --build build/Debug
    ctest --test-dir build/Debug

## Köra

    build/Debug/Mininec-Claude MININEC_L.INP

Utan filnamn läses `MININEC_DIPOLE.INP` i den aktuella mappen.

## Indatafilen

    environment -1
    frequency 299.8
    4 0 0 0      0 0     0.191 0.004
    6 0 0 0.191  0 0.309 0.191 0.004
    source 1 1 0

| Rad | Betydelse |
|-----|-----------|
| `environment` | `1` = fri rymd, `-1` = perfekt ledande jord |
| `frequency` | frekvens i MHz |
| trådrad | antal segment (heltal, minst 1), ände 1 (x y z), ände 2 (x y z), radie. Allt i meter. |
| `source` | puls, spänning i volt, fas i grader. En rad per källa, högst en källa per puls. |
| `load` | puls, resistans och reaktans i ohm. Valfri. En rad per last, högst en last per puls. |

Tal skrivs med decimalpunkt. En rad med något extra på slutet, till exempel en
kommentar, ger felet `Bad line`.

Pulsernas nummer står i geometritabellen som programmet skriver ut.
Hur trådar, pulser och kopplingar fungerar beskrivs i `docs/GEOMETRI.md`.

## Så hänger programmet ihop

    main
      InputFile                 läser och kontrollerar indatafilen
      Frequency                 våglängd och värden som beror på frekvensen
      Geometry                  trådar, pulser och brytpunkter
        Connections             vilka trådändar som sitter ihop
        GeometryOutput          skriver ut geometrin
      ExcitationInput           sätter källorna
      LoadsInput                sätter lasterna och skriver ut dem
      ImpedanceMatrix           räknar ut strömmarna
        buildZ                  fyller matrisen (manualen ekv. 27)
          Beta_247_315          ett element i matrisen
            VectorPotentialPsi
            Sub_273_312         skalärpotentialens del
              ScalarPotentialPsi
        AdditionOfLoads         lägger till lasterna på diagonalen
        ZMatrix::factorize      LU-uppdelning
        MatSolve                högerled och lösning
          ZMatrix::solve
      SourceData                skriver ut ström, impedans och effekt i källorna
      PrintCurrents             skriver ut strömmarna tråd för tråd

`VectorPotentialPsi` och `ScalarPotentialPsi` beräknar integralen psi
(manualen ekv. 12) på samma sätt:

    RelativeVectors             vektorer till integrationens gränser
    IntegratePsi                Gausskvadratur
      KernelEval                kärnan (ekv. 22 och 24)
        EllipticIntegral        elliptisk integral (ekv. 17)

## Klasser och strukturer

| Namn | Innehåll |
|------|----------|
| `InputFile` | innehållet i indatafilen |
| `Vec3` | punkt eller riktning |
| `Frequency` | `W`, `W2`, `M`, `SRM` och `S0` |
| `Geometry` | antennens geometri |
| `Source` | en spänningskälla |
| `Load` | en last, R + jX |
| `ZMatrix` | impedansmatrisen |
| `Currents` | strömmen i varje puls |
| `PsiArgs` | argumenten till psi: `I`, `J`, `K` och `P1`-`P4` |
| `PulseFlags` | tecken och flaggor för ett matriselement: `F4`-`F8` |
| `SimulationState` | samlar miljö, frekvens, källor, laster, geometri och matris |

## Finns inte ännu

S-parameterlaster, fjärrfält, närfält, verklig jord och menyn i BASIC.
