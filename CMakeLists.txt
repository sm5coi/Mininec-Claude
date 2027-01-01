cmake_minimum_required(VERSION 3.16)

project(Mininec-Claude LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Mininec-Claude
    Connections.hpp
    GeometryOutput.hpp
    Connections.cpp
    Geometry.cpp
    GeometryOutput.cpp
    Geometry.hpp
    SimulationState.hpp
    PrintCurrents.cpp
    PrintCurrents.hpp
    FarField.cpp
    FarField.hpp
    Medium.cpp
    Medium.hpp
    MediaInput.cpp
    MediaInput.hpp
    PrintFarField.cpp
    PrintFarField.hpp
    ImpedanceMatrix.cpp
    ImpedanceMatrix.hpp
    Beta_247_315.cpp
    Sub_273_312.cpp
    VectorPotentialPsi.cpp
    RelativeVectors.cpp
    IntegratePsi.cpp
    Frequency.cpp
    Frequency.hpp
    ScalarPotentialPsi.cpp
    Kerneleval.cpp
    EllipticIntegral.cpp
    SourceData.cpp
    SourceData.hpp
    ExcitationInput.cpp
    ExcitationInput.hpp
    Source.hpp
    Load.hpp
    Load.cpp
    LoadsInput.cpp
    LoadsInput.hpp
    Currents.hpp
    MatSolve.cpp
    ZMatrix.hpp
    ZMatrix.cpp
    main.cpp
    buildZ.cpp
    AdditionOfLoads.cpp
    InputFile.hpp
    InputFile.cpp
    Vec3.hpp
    PsiArgs.hpp
    PulseFlags.hpp
)

include(GNUInstallDirs)
install(TARGETS Mininec-Claude
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# ----- Testfall (299.8 MHz, 1 V): impedansen jämförs med facit -----
enable_testing()

function(mininec_test name inputFile impedance)
    add_test(NAME ${name}
        COMMAND Mininec-Claude ${CMAKE_CURRENT_SOURCE_DIR}/${inputFile}
        WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})
    set_tests_properties(${name} PROPERTIES
        PASS_REGULAR_EXPRESSION "IMPEDANCE = ${impedance}")
endfunction()

#            namn       indatafil             R                                     X
mininec_test(dipol      MININEC_DIPOLE.INP   "8\\.0985[0-9]e\\+01 , 3\\.(8799|8800)[0-9]e\\+01j")
mininec_test(monopol    MININEC_VERTICAL.INP "4\\.049(2[5-9]|3[0-4])e\\+01 , 1\\.(9399|9400)[0-9]e\\+01j")
mininec_test(tunn_dipol MININEC_THIN.INP     "7\\.7182[0-9]e\\+01 , 4\\.175[45][0-9]e\\+01j")
mininec_test(tva_tradar MININEC_2WIRE.INP    "8\\.0985[0-9]e\\+01 , 3\\.(8799|8800)[0-9]e\\+01j")
mininec_test(l_antenn   MININEC_L.INP        "3\\.1168[0-9]e\\+02 , -4\\.68(19|20)[0-9]e\\+02j")

# Fler pulser an MININEC3:s grans 50. Referensen kommer fran C++, inte fran BASIC.
mininec_test(stor_dipol tests/large_dipole.inp "8\\.3313[0-9]e\\+01 , 4\\.484[89][0-9]e\\+01j")

# Kalla med fas skild fran 0 (referens: MININEC4.BAS)
mininec_test(kalla_fas tests/source_phase.inp "1\\.2819[89]e\\+02 , 4\\.960[0-9][0-9]e\\+01j")

# Fler varianter, kontrollerade mot MININEC4.BAS (avvikelse under 1e-4)
mininec_test(jordpuls_fas tests/jordpuls_fas.inp "4\\.132[0-9][0-9]e\\+01 , 2\\.002[0-9][0-9]e\\+01j")
mininec_test(tre_tradar tests/tre_tradar.inp "3\\.185[0-9][0-9]e\\+01 , -1\\.423[0-9][0-9]e\\+01j")
mininec_test(olika_radie_segment tests/olika_radie_segment.inp "8\\.145[0-9][0-9]e\\+01 , 4\\.361[0-9][0-9]e\\+01j")
mininec_test(omvanda_riktningar tests/omvanda_riktningar.inp "8\\.631[0-9][0-9]e\\+02 , -5\\.284[0-9][0-9]e\\+02j")
mininec_test(jord_knut_tunn tests/jord_knut_tunn.inp "4\\.502[0-9][0-9]e\\+02 , -3\\.642[0-9][0-9]e\\+02j")

# ----- Felaktiga indata ska stoppas -----
function(mininec_error_test name inputFile message)
    add_test(NAME ${name}
        COMMAND Mininec-Claude ${CMAKE_CURRENT_SOURCE_DIR}/tests/${inputFile}
        WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})
    set_tests_properties(${name} PROPERTIES
        PASS_REGULAR_EXPRESSION "ERROR: ${message}")
endfunction()

mininec_error_test(fel_langd_noll  err_zero_length.inp "Wire 1: zero length wire")
mininec_error_test(fel_radie       err_radius.inp      "Wire 1: radius must be greater than zero")
mininec_error_test(fel_negativt_z  err_negative_z.inp  "Wire 1: Z cannot be negative")
mininec_error_test(fel_kallpuls    err_source_pulse.inp "Source pulse must be 1-9")
mininec_error_test(fel_segment_noll err_segments_zero.inp "Wire 2: number of segments must be a whole number, at least 1")
mininec_error_test(fel_segment_neg err_segments_negative.inp "Wire 2: number of segments must be a whole number, at least 1")
mininec_error_test(fel_segment_decimal err_segments_decimal.inp "Wire 2: number of segments must be a whole number, at least 1")
mininec_error_test(fel_tva_kallor_samma_puls err_source_twice.inp "Pulse 5 has more than one source")
mininec_error_test(fel_kallpuls_decimal err_source_decimal.inp "Bad line: source 5.5 1 0")
mininec_error_test(fel_decimalkomma err_decimal_comma.inp "Bad line: frequency 299,8")
mininec_error_test(fel_extra_tal err_extra_value.inp "Bad line: source 5 1 0 7")

# ----- Flera kallor: alla impedanser och total effekt, kontrollerade mot MININEC4.BAS (avvikelse under 1e-4) -----
mininec_test(tva_kallor tests/tva_kallor.inp "5\\.174[0-9][0-9]e\\+01 , 3\\.418[0-9][0-9]e\\+01j.*IMPEDANCE = 6\\.451[0-9][0-9]e\\+01 , 5\\.958[0-9][0-9]e\\+01j.*TOTAL POWER = 0\\.009404[0-9][0-9] WATTS")
mininec_test(tre_kallor_jord tests/tre_kallor_jord.inp "9\\.469[0-9][0-9]e\\+01 , 5\\.67[56][0-9][0-9]e\\+01j.*IMPEDANCE = 4\\.535[0-9][0-9]e\\+01 , 4\\.132[0-9][0-9]e\\+01j.*IMPEDANCE = 1\\.852[0-9][0-9]e\\+00 , -2\\.392[0-9][0-9]e\\+01j.*TOTAL POWER = 0\\.01783[0-9][0-9][0-9] WATTS")

# ----- Laster R + jX, kontrollerade mot MININEC4.BAS (avvikelse under 1e-4) -----
mininec_test(laster_dipol tests/laster_dipol.inp "1\\.3409[0-9]e\\+02 , 7\\.84[78][0-9][0-9]e\\+01j")
mininec_test(laster_jord tests/laster_jord.inp "6\\.226[0-9][0-9]e\\+01 , 4\\.487[0-9][0-9]e\\+01j")
mininec_error_test(fel_lastpuls err_load_pulse.inp "Load pulse must be 1-9")
mininec_error_test(fel_tva_laster_samma_puls err_load_twice.inp "Pulse 3 has more than one load")

# ----- S-parameterlaster, kontrollerade mot MININEC4.BAS (avvikelse under 1e-4) -----
mininec_test(slaster_dipol tests/slaster_dipol.inp "1\\.04(09|10)[0-9]e\\+02 , 9\\.667[0-9][0-9]e\\+01j")
mininec_test(slaster_jord tests/slaster_jord.inp "2\\.246[0-9][0-9]e\\+01 , -2\\.546[0-9][0-9]e\\+01j")
mininec_error_test(fel_slast_for_fa_tal err_sload_short.inp "Bad line: sload 3 2")
mininec_error_test(fel_slast_oandlig err_sload_infinite.inp "Load on pulse 3 has infinite impedance")

# ----- Fjarrfalt i dBi, kontrollerat mot MININEC4.BAS (avvikelse under 0.002 dB) -----
# Raden som provas: zenitvinkel, azimutvinkel, vertikal, horisontell, total
function(mininec_farfield_test name inputFile row)
    add_test(NAME ${name}
        COMMAND Mininec-Claude ${CMAKE_CURRENT_SOURCE_DIR}/tests/${inputFile}
        WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})
    set_tests_properties(${name} PROPERTIES
        PASS_REGULAR_EXPRESSION "PATTERN DATA.*${row}")
endfunction()

mininec_farfield_test(fjarrfalt_dipol fjarrfalt_dipol.inp "60\\.00 +30\\.00 +0\\.37[0-9][0-9] +-999\\.0000 +0\\.37[0-9][0-9]")
mininec_farfield_test(fjarrfalt_l fjarrfalt_l.inp "45\\.00 +30\\.00 +-2\\.75[0-9][0-9] +3\\.35[0-9][0-9] +4\\.30[0-9][0-9]")
mininec_farfield_test(fjarrfalt_tre_kallor fjarrfalt_tre_kallor.inp "45\\.00 +30\\.00 +-1\\.92[0-9][0-9] +-999\\.0000 +-1\\.92[0-9][0-9]")
mininec_farfield_test(fjarrfalt_tre_tradar fjarrfalt_tre_tradar.inp "45\\.00 +30\\.00 +-10\\.14[0-9][0-9] +-0\\.75[0-9][0-9] +-0\\.28[0-9][0-9]")
mininec_error_test(fel_fjarrfalt_antal err_farfield_count.inp "Bad line: farfield D 0 15 2.5 0 30 4")
mininec_error_test(fel_fjarrfalt_effekt err_farfield_power.inp "Far field needs a total power greater than zero")

# ----- Fjarrfalt i volt/meter, kontrollerat mot MININEC4.BAS (avvikelse under 0.05 %, fasen 0.01 grader) -----
# Raden som provas: zenitvinkel, azimutvinkel, E(theta) belopp och fas, E(phi) belopp och fas
mininec_farfield_test(fjarrfalt_volt_l fjarrfalt_volt_l.inp "45\\.00 +30\\.00 +5\\.64[0-9][0-9]e-02 +-27\\.3[0-9] +1\\.139[0-9]e-01 +-69\\.(79|8[0-9])")
mininec_farfield_test(fjarrfalt_volt_tre_kallor fjarrfalt_volt_tre_kallor.inp "45\\.00 +30\\.00 +8\\.28[0-9][0-9]e-01 +171\\.9[0-9] +0\\.0000e\\+00 +0\\.00")
mininec_farfield_test(fjarrfalt_volt_tre_tradar fjarrfalt_volt_tre_tradar.inp "45\\.00 +30\\.00 +2\\.15[0-9][0-9]e-02 +(6\\.9|7\\.0)[0-9] +6\\.34[0-9][0-9]e-02 +127\\.[67][0-9]")
mininec_error_test(fel_fjarrfalt_volt_for_fa_tal err_farfield_volt.inp "Bad line: farfield V 0 15 7 0 30 4")

# ----- Fjarrfalt over verklig jord (ett medium), kontrollerat mot MININEC4.BAS (avvikelse under 0.001 dB) -----
mininec_farfield_test(jord_l jord_l.inp "45\\.00 +30\\.00 +-9\\.22[0-9][0-9] +1\\.92[0-9][0-9] +2\\.24[0-9][0-9]")
mininec_farfield_test(jord_lutande_dipol jord_lutande_dipol.inp "45\\.00 +30\\.00 +-4\\.84[0-9][0-9] +3\\.16[0-9][0-9] +3\\.80[0-9][0-9]")
mininec_farfield_test(jord_tre_kallor jord_tre_kallor.inp "45\\.00 +30\\.00 +-2\\.59[0-9][0-9] +-999\\.0000 +-2\\.59[0-9][0-9]")
mininec_farfield_test(jord_volt_l jord_volt_l.inp "45\\.00 +30\\.00 +1\\.430[0-9]e-02 +-44\\.6[0-9] +8\\.737[0-9]e-02 +-88\\.3[0-9]")
mininec_error_test(fel_medium_fri_rymd err_medium_free_space.inp "medium needs environment -1")
mininec_error_test(fel_medium_varde err_medium_value.inp "medium: dielectric constant must be at least 1 and conductivity at least 0")

# ----- Flera medier med grans och hojd, kontrollerat mot MININEC4.BAS (avvikelse under 0.001 dB resp. 0.05 %) -----
mininec_farfield_test(jord_rak_grans jord_rak_grans.inp "30\\.00 +0\\.00 +-20\\.87[0-9][0-9] +2\\.45[0-9][0-9] +2\\.47[0-9][0-9]")
mininec_farfield_test(jord_cirkular_grans jord_cirkular_grans.inp "30\\.00 +0\\.00 +-21\\.91[0-9][0-9] +1\\.92[0-9][0-9] +1\\.94[0-9][0-9]")
mininec_farfield_test(jord_volt_rak_grans jord_volt_rak_grans.inp "45\\.00 +0\\.00 +5\\.079[0-9]e-02 +173\\.9[0-9] +0\\.0000e\\+00 +0\\.00")
mininec_error_test(fel_medium_utan_grans err_medium_no_boundary.inp "More than one medium needs boundary 1 or 2")
mininec_error_test(fel_medium_ordning err_medium_order.inp "Medium 3: must start farther out than the medium before it")

# ----- Jordradialer, kontrollerat mot MININEC4.BAS (avvikelse under 0.001 dB resp. 0.05 %) -----
mininec_farfield_test(radialer_l radialer_l.inp "45\\.00 +0\\.00 +-7\\.69[0-9][0-9] +4\\.59[0-9][0-9] +4\\.84[0-9][0-9]")
mininec_farfield_test(radialer_volt_dipol radialer_volt_dipol.inp "45\\.00 +0\\.00 +1\\.030[0-9]e-02 +(0\\.99|1\\.0[0-9]) +1\\.493[0-9]e-01 +58\\.7[0-9]")
mininec_error_test(fel_radialer_utan_cirkular_grans err_radials_boundary.inp "radials needs boundary 2")
