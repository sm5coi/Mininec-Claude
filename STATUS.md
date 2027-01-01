# Status

Klistra in texten nedan när en ny chatt startas. Uppdatera den vid varje milstolpe.

---

Jag skriver om MININEC3.BAS till objektorienterad C++.
Miljö: Ubuntu (på svenska), Qt Creator, CMake, Git/GitHub
(sm5coi/Mininec-Claude), gren: objektorientering.
Även Windows och en Matlab-version finns.
BASIC-facit: mininec4/MININEC4.BAS, körs med pcbasic.
Läs först: README.md (struktur och indata) och docs/GEOMETRI.md.
Teorin finns i manualen MININEC(3), som jag kan ladda upp som PDF.

Arbetssätt: små steg, ingen ändring av logiken (fel rättas i egen
commit), BASIC-radnumren behålls i kommentarerna. Du ger mig en
patchfil, jag kör git apply --index, bygger, kör ctest, committar
och pushar. Byggmapp: build/Desktop_Qt_6_10_1_Debug.
Svara vänligt och kort.

Kommandon (fungerar oavsett språk på datorn):

    git pull
    git apply --index "$(xdg-user-dir DOWNLOAD)/NAMN.patch"
    cmake --build build/Desktop_Qt_6_10_1_Debug
    ctest --test-dir build/Desktop_Qt_6_10_1_Debug
    git commit -m "..."
    git push

Klart:
- Klasserna InputFile, Vec3, Geometry, ZMatrix, Source, Currents och
  Frequency, samt strukturerna PsiArgs och PulseFlags.
- SimulationState är uppdelad. Kvar i den: G, TB, NR, RR, FLG, P0, G0, BSd, CSd,
  frekvensen, källorna, lasterna, medierna, geometrin och matrisen.
- Geometry är fristående. Beräkning och utskrift är åtskilda.
- Flera källor och laster (R + jX och S-parameter), kontrollerade mot
  MININEC4.BAS. L anges i µH och C i µF.
- Inga fasta storleksgränser. Indata kontrolleras.
- Fjärrfält i dBi och volt/meter (`farfield D` och `farfield V`), fri
  rymd och perfekt jord, kontrollerat mot MININEC4.BAS.
- Verklig jord i fjärrfältet, ett eller flera medier med gräns och höjd
  (`medium`, `boundary`) och jordradialer (`radials`), kontrollerat mot
  MININEC4.BAS. Därmed är hela fjärrfältet klart.
- 57 ctest-tester. L-antennen stämmer med manualens avsnitt 4.1.

Nästa steg: närfält (BASIC rad 873-).

Senare: menyn och städning i Matlab-versionen.

Bra att veta:
- Speglingspunkten räknas ut med antennens höjd över 0, även när mediet
  där har en annan höjd (rad 749). Det är som i BASIC.
- Verklig jord påverkar bara fjärrfältet. En puls som sitter i jorden
  räknas även där med perfekt spegelbild (rad 717 och 741-743), så
  fältet vid horisonten blir inte noll. Det är som i BASIC.
- Fasen i fjärrfältet blir 0 när realdelen är exakt noll (ska vara +-90
  grader) och när fältet är reellt och negativt (ska vara 180). Det är
  som i BASIC rad 845-849.
- C6 och C8 i EllipticIntegral skiljer sig i sista siffrorna från
  manualen, men är som i BASIC. Det påverkar inte resultatet. Låt dem vara.
- FLG och Frequency::S0 påverkar inget ännu. De behövs för menyn och
  närfältet.

Tips för BASIC-körning: välj utdata till fil (D, OUT.TXT) och
avsluta indatan med Q och SYSTEM. Håll fallen under 20 pulser.
