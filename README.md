# Mininec-Claude

MININEC3 (J.C. Logan och J.W. Rockway, 1986) omskrivet från BASIC till
objektorienterad C++. Programmet beräknar strömmar och matningsimpedans för
trådantenner, i fri rymd eller över jord. Det räknar även ut
fjärrfältet i dBi eller volt/meter.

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
| `environment` | `1` = fri rymd, `-1` = jord |
| `medium` | jordens relativa dielektricitetskonstant och ledningsförmåga i S/m. Valfri. Utan raden är jorden perfekt ledande. En rad per medium, se nedan. |
| `boundary` | gränsen mellan medierna: `1` = rak, `2` = cirkulär. Krävs vid flera medier. |
| `radials` | jordradialer: antal och trådens radie i meter. Valfri. Kräver `boundary 2`, se nedan. |
| `frequency` | frekvens i MHz |
| trådrad | antal segment (heltal, minst 1), ände 1 (x y z), ände 2 (x y z), radie. Allt i meter. |
| `source` | puls, spänning i volt, fas i grader. En rad per källa, högst en källa per puls. |
| `load` | puls, resistans och reaktans i ohm. Valfri. En rad per last, högst en last per puls. |
| `sload` | S-parameterlast: puls, grad och sedan två tal för varje potens av S, se nedan. Valfri. |
| `farfield` | fjärrfält, se nedan. Valfri. En rad per diagram. |

### S-parameterlast

Impedansen är en kvot av två polynom i S = jω, så lasten följer med när
frekvensen ändras. Efter graden kommer täljarens och nämnarens koefficient för
S^0, sedan för S^1 och så vidare. R anges i ohm, L i µH och C i µF
(1 pF = 1e-6 µF).

| Last | Impedans | Rad |
|------|----------|-----|
| R och L i serie | R + SL | `sload puls 1  R 1  L 0` |
| R, L och C i serie | (1 + S RC + S² LC) / (S C) | `sload puls 2  1 0  RC C  LC 0` |
| Trap: R och L i serie, C parallellt | (R + S L) / (1 + S RC + S² LC) | `sload puls 2  R 1  L RC  0 LC` |

`R`, `L`, `RC` och så vidare byts mot uträknade tal. Exempel: en trap på puls 8
med R = 2 ohm, L = 0.02 µH och C = 5 pF:

    sload 8 2  2 1  0.02 1e-5  0 1e-7

### Fjärrfält

    farfield D 0 15 7  0 30 4

`D` betyder dBi. Sedan följer startvärde, steg och antal för zenitvinkeln och
därefter samma sak för azimutvinkeln, i grader. Exemplet ger zenit 0, 15, ... 90
för azimut 0, 30, 60 och 90. Zenitvinkeln räknas från z-axeln, så 90 är horisonten.
Värdet -999 betyder att fältet är noll.

    farfield V 100 1000  0 15 7  0 30 4

`V` betyder volt/meter. Före vinklarna anges då effekt i watt och avstånd i meter,
här 100 W och 1000 m. Effekt 0 ger den effekt som källorna matar in. Avstånd 0 ger
fältet multiplicerat med avståndet, i volt. Beloppen är toppvärden.

### Verklig jord

    environment -1
    medium 13 0.005

Mediet påverkar bara fjärrfältet. Strömmar och impedans räknas alltid med perfekt
ledande jord, som i MININEC3.

Flera medier skrivs inifrån och ut. Från och med det andra anges också var mediet
börjar och dess höjd, i meter:

    environment -1
    boundary 1
    medium 13 0.005
    medium 4 0.001  9 -2
    medium 80 5  25 -6

Här börjar medium 2 vid 9 m och ligger på höjden -2 m, och medium 3 börjar vid
25 m på höjden -6 m. Vid rak gräns (`1`) är avståndet x-koordinaten. Vid cirkulär
gräns (`2`) är det radien från origo. Medium 1 har alltid höjden 0.

Jordradialerna utgår från origo och når till slutet av medium 1. Det krävs därför
minst två medier, men de kan ha samma värden. 16 radialer som är 10 m långa, med
trådradien 1 mm:

    environment -1
    boundary 2
    medium 13 0.005
    medium 13 0.005  10 0
    radials 16 0.001

Radialerna påverkar också bara fjärrfältet, inte matningsimpedansen.

### Regler

Tal skrivs med decimalpunkt. En rad med något extra på slutet, till exempel en
kommentar, ger felet `Bad line`.

Pulsernas nummer står i geometritabellen som programmet skriver ut.
Hur trådar, pulser och kopplingar fungerar beskrivs i `docs/GEOMETRI.md`.

## Så hänger programmet ihop

    main
      InputFile                 läser och kontrollerar indatafilen
      Frequency                 våglängd och värden som beror på frekvensen
      MediaInput                sätter markmedierna och skriver ut dem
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
          Load::impedance       lastens impedans vid frekvensen
        ZMatrix::factorize      LU-uppdelning
        MatSolve                högerled och lösning
          ZMatrix::solve
      SourceData                skriver ut ström, impedans och effekt i källorna
      PrintCurrents             skriver ut strömmarna tråd för tråd
      PrintFarField             skriver ut fjärrfältet i dBi eller volt/meter
        FarField                fjärrfältet i en riktning
          Medium::impedance     jordens impedans vid frekvensen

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
| `Load` | en last, R + jX eller S-parameter |
| `Medium` | ett markmedium, verklig jord |
| `ZMatrix` | impedansmatrisen |
| `Currents` | strömmen i varje puls |
| `FarFieldValue` | fjärrfältet i en riktning, E(theta) och E(phi) |
| `PsiArgs` | argumenten till psi: `I`, `J`, `K` och `P1`-`P4` |
| `PulseFlags` | tecken och flaggor för ett matriselement: `F4`-`F8` |
| `SimulationState` | samlar miljö, frekvens, källor, laster, medier, geometri och matris |

## Finns inte ännu

Närfält och menyn i BASIC.
