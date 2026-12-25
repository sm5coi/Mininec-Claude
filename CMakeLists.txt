cmake_minimum_required(VERSION 3.16)

project(Mininec-Claude LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Mininec-Claude
    GeometryInput.hpp
    Connections.hpp
    GeometryOutput.hpp
    Connections.cpp
    GeometryInput.cpp
    GeometryOutput.cpp
    GeometryData.hpp
    SimulationState.hpp
    PrintCurrents.cpp
    PrintCurrents.hpp
    ImpedanceMatrix.cpp
    ImpedanceMatrix.hpp
    Beta_247_315.cpp
    Sub_273_312.cpp
    VectorPotentialPsi.cpp
    RelativeVectors.cpp
    IntegratePsi.cpp
    FrequencyInput.cpp
    FrequencyInput.hpp
    ScalarPotentialPsi.cpp
    Kerneleval.cpp
    EllipticIntegral.cpp
    SourceData.cpp
    ExcitationInput.cpp
    ExcitationInput.hpp
    MatSolve.cpp
    Factorization.cpp
    main.cpp
    buildZ.cpp
    InputFile.hpp
    InputFile.cpp
    Vec3.hpp
)

include(GNUInstallDirs)
install(TARGETS Mininec-Claude
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
