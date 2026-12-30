# Geometrin i MININEC: trådar, pulser och kopplingar

Bakgrund: J.C. Logan och J.W. Rockway, *MININEC(3)*, september 1986.
Koden finns i `Geometry.cpp` och `Connections.cpp`. Radnummer avser `MININEC4.BAS`.

## Trådar, segment och pulser

- En tråd är rak, har två ändar, en radie och delas i lika långa segment.
- En böj modelleras som två trådar.
- Strömmen beskrivs med **pulser** centrerade i skarvarna mellan segment,
  en halv segmentlängd åt vardera håll.
- En fri ände har ingen puls, eftersom strömmen där är noll.

Antal pulser på en tråd:

    segment - 1 + (1 om ände 1 är ansluten) + (1 om ände 2 är ansluten)

Strömmens positiva riktning går från ände 1 till ände 2.

## Knutpunkter (avsnitt 2.2)

- I en knutpunkt får den **senare** tråden en extra puls, som når ett halvt
  segment in på den tidigare tråden.
- N trådar i en knutpunkt ger N-1 sådana pulser. Då uppfylls Kirchhoffs strömlag.
- Ändarna kopplas bara om koordinaterna är **exakt** lika.
- Bara ändar jämförs. En ände mitt på en annan tråd kopplas inte.

Anslutningskoden `I1`/`I2` (rad 12980-13620), för tråd I mot en tidigare tråd J:

| Värde | Betydelse |
|-------|-----------|
| `0`   | fri ände |
| `+J`  | ände 1 mot ände 2, eller ände 2 mot ände 1 |
| `-J`  | ände 1 mot ände 1, eller ände 2 mot ände 2 |
| `-I`  | ansluten till jord |

## Jordplan (avsnitt 2.3)

- Perfekt ledande jord beräknas med spegelbilder.
- En ände med z = 0 får en puls vid jorden, med andra halvan i spegelbilden.
- Matar man en jordpuls sätts spänningen till det dubbla (rad 434).
  Rapportens text säger att den halveras. Utgå från BASIC-koden.
- Om ände 1 ligger på jorden söks ingen annan tråd för den änden.

## Data i klassen `Geometry`

| Funktion | Innehåll |
|----------|----------|
| `Na(tråd, 1/2)` | första och sista pulsen på tråden, 0 om pulser saknas |
| `Wp(puls)` | tråden som pulsen tillhör |
| `Cp(puls, 1/2)` | tråd för pulsens två halvor, tecknet anger riktning |
| `J1a(tråd)` | jord: -1 ände 1, 1 ände 2, 0 ingen |
| `J2a(tråd, 1/2)` | tråd som änden hör ihop med |
| `point(i)` | brytpunkter |

Varje tråd har två brytpunkter fler än antalet pulser. Puls p på tråd w har
sin mittpunkt i `point(2*w - 1 + p)`. Punkten före och efter kan ligga på en
annan tråd eller i spegelbilden.

## Modelleringsråd (avsnitt 3 och 4)

- Gör alltid ett konvergenstest: öka antalet segment och se om svaret står still.
- Segmentlängden bör vara större än 1e-4 våglängder (enkel precision).
- Radien bör vara högst 1e-2 våglängder, och segment/radie större än 2,5.
- Vid radie upp till 1e-4 våglängder (`SRM`) används en förenklad kärna.
- Källor och laster kan bara placeras på pulser.

## Exempel: inverterad L (avsnitt 4.1)

299,8 MHz, jordplan, källa 1 V på puls 1:

    environment -1
    4  0 0 0       0 0     0.191  0.004
    6  0 0 0.191   0 0.309 0.191  0.004

Ger 10 pulser. Puls 5 ligger i knutpunkten och tillhör tråd 2.
Impedans: 311.68 - j468.20 ohm.
