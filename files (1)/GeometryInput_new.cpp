#include "GeometryInput.hpp"
#include "SimulationState.hpp"
#include <iostream>
#include <cmath>
#include <fstream>

// ===================================================================
// Point3D implementation
// ===================================================================
double Point3D::length() const {
    return std::sqrt(x*x + y*y + z*z);
}

Point3D Point3D::operator-(const Point3D& other) const {
    return Point3D(x - other.x, y - other.y, z - other.z);
}

// ===================================================================
// GeometryData implementation
// ===================================================================
void GeometryData::clear() {
    numWires = 0;
    numPulses = 0;
    wires.clear();
    radii.clear();
    segmentLengths.clear();
    directionCosines.clear();
    connections.clear();
    wireIndex.clear();
    pulseRange.clear();
    X.clear();
    Y.clear();
    Z.clear();
    junctionType.clear();
    junctions.clear();
}

void GeometryData::allocate(int nwires, int npulses) {
    numWires = nwires;
    numPulses = npulses;
    
    wires.resize(nwires);
    radii.resize(nwires);
    segmentLengths.resize(nwires);
    directionCosines.resize(nwires);
    pulseRange.resize(nwires);
    
    connections.resize(npulses);
    wireIndex.resize(npulses);
    
    junctionType.resize(nwires);
    junctions.resize(nwires);
    
    // Break points: need 2*numWires + numPulses vertices
    int numVertices = 2 * nwires + npulses;
    X.resize(numVertices);
    Y.resize(numVertices);
    Z.resize(numVertices);
}

// ===================================================================
// GeometryInput implementation
// ===================================================================

GeometryInput::GeometryInput() {
    // Constructor
}

// ===================================================================
// Lines 1150-1297: Main geometry input routine
// ===================================================================
GeometryData GeometryInput::inputGeometry(SimulationState& state) {
    GeometryData geom;
    
    std::cout << "\n********** GEOMETRY INPUT **********\n";
    
    // Line 1155: Get number of wires
    int numWires;
    std::cout << "NO. OF WIRES: ";
    std::cin >> numWires;
    
    if (numWires == 0) {
        return geom;  // Empty geometry
    }
    
    // TODO: Check against maximum (MW)
    
    geom.numWires = numWires;
    geom.numPulses = 0;  // Line 1162: Initialize to zero
    
    // Line 1163: Loop over wires
    for (int i = 0; i < numWires; i++) {
        WireDefinition wire = inputWire(i + 1, state.G, geom.wires);
        
        // Add wire to geometry
        geom.wires.push_back(wire);
        
        // Lines 1190-1197: Compute direction cosines
        computeDirectionCosines(geom, i);
        
        // Lines 1198-1213: Compute pulse data
        computePulseData(geom, i);
        
        // Lines 1216-1254: Compute break points
        computeBreakPoints(geom, i);
    }
    
    // Lines 1256-1286: Output geometry
    displayGeometry(geom);
    
    // Line 1289: Ask if user wants to change geometry
    std::string response;
    std::cout << "\n    CHANGE GEOMETRY (Y/N)? ";
    std::cin >> response;
    
    if (response == "Y" || response == "y") {
        return inputGeometry(state);  // Recursive call
    }
    
    return geom;
}

// ===================================================================
// Lines 1164-1189: Input single wire
// ===================================================================
WireDefinition GeometryInput::inputWire(
    int wireNumber, 
    int groundPlane,
    const std::vector<WireDefinition>& existingWires
) {
    WireDefinition wire;
    wire.wireNumber = wireNumber;
    
    bool changeWire = true;
    
    while (changeWire) {
        std::cout << "\nWIRE NO. " << wireNumber << "\n";
        
        // Line 1167: Number of segments
        std::cout << "   NO. OF SEGMENTS: ";
        std::cin >> wire.numSegments;
        
        if (wire.numSegments == 0) {
            // Line 1168: Return to wire input
            continue;
        }
        
        // Lines 1169-1172: End one coordinates
        std::cout << "   END ONE COORDINATES (X,Y,Z): ";
        std::cin >> wire.end1.x >> wire.end1.y >> wire.end1.z;
        
        // Line 1172: Check for negative Z with ground plane
        if (groundPlane < 0 && wire.end1.z < 0) {
            std::cout << "Z CANNOT BE NEGATIVE\n";
            continue;
        }
        
        // Lines 1173-1176: End two coordinates
        std::cout << "   END TWO COORDINATES (X,Y,Z): ";
        std::cin >> wire.end2.x >> wire.end2.y >> wire.end2.z;
        
        if (groundPlane < 0 && wire.end2.z < 0) {
            std::cout << "Z CANNOT BE NEGATIVE\n";
            continue;
        }
        
        // Line 1177: Check for zero length
        if (isZeroLength(wire.end1, wire.end2)) {
            std::cout << "ZERO LENGTH WIRE.\n";
            continue;
        }
        
        // Lines 1178-1181: Radius
        std::cout << "   RADIUS: ";
        std::cin >> wire.radius;
        
        if (wire.radius <= 0) {
            continue;
        }
        
        // Lines 1182-1184: Determine connections
        computeConnections(wire, groundPlane, existingWires);
        
        // Display connection information
        displayWireConnections(wire);
        
        // Lines 1185-1188: Ask to change wire
        std::string response;
        std::cout << "CHANGE WIRE NO. " << wireNumber << " (Y/N)? ";
        std::cin >> response;
        
        if (response == "Y" || response == "y") {
            changeWire = true;
        } else if (response == "N" || response == "n") {
            changeWire = false;
        } else {
            // Invalid response, ask again
            continue;
        }
    }
    
    return wire;
}

// ===================================================================
// Lines 1299-1362: CONNECTIONS subroutine
// ===================================================================
void GeometryInput::computeConnections(
    WireDefinition& wire,
    int groundPlane,
    const std::vector<WireDefinition>& existingWires
) {
    int i = wire.wireNumber;
    
    // Lines 1306-1310: Initialize connections
    wire.end1Connection = 0;  // I1
    wire.end2Connection = 0;  // I2
    
    // TODO: Initialize J1(I), J2(I,1), J2(I,2)
    // These track junction types
    
    // Lines 1311-1322: Check for ground connection
    checkGroundConnection(wire, groundPlane);
    
    // Lines 1323-1357: Check for wire-to-wire connections
    if (i > 1) {
        checkWireConnections(wire, existingWires);
    }
}

// ===================================================================
// Lines 1312-1322: Check for ground plane connection
// ===================================================================
void GeometryInput::checkGroundConnection(
    WireDefinition& wire,
    int groundPlane
) {
    if (groundPlane == 1) {
        return;  // No ground plane (free space)
    }
    
    int i = wire.wireNumber;
    
    // Line 1313-1317: Check if end1 is at ground (Z=0)
    if (wire.end1.z == 0.0) {
        wire.end1Connection = -i;  // Connected to ground
        // J1(I) = -1
        return;  // Line 1317: Jump to end
    }
    
    // Line 1318-1322: Check if end2 is at ground (Z=0)
    if (wire.end2.z == 0.0) {
        wire.end2Connection = -i;  // Connected to ground
        // J1(I) = 1
        // G% = 1  (flag that end2 is grounded)
    }
}

// ===================================================================
// Lines 1323-1357: Check for wire-to-wire connections
// ===================================================================
void GeometryInput::checkWireConnections(
    WireDefinition& wire,
    const std::vector<WireDefinition>& existingWires
) {
    int i = wire.wireNumber;
    
    // Lines 1324-1339: Check connections at end1
    for (int j = 0; j < existingWires.size(); j++) {
        int jWire = j + 1;  // 1-based wire number
        const WireDefinition& otherWire = existingWires[j];
        
        // Lines 1326-1331: Check for end1 to end1 connection
        if (wire.end1 == otherWire.end1) {
            wire.end1Connection = -jWire;
            // J2(I, 1) = J
            // If J2(J, 1) = -J then J2(J, 1) = J
            return;  // Line 1331: Jump to end
        }
        
        // Lines 1333-1338: Check for end1 to end2 connection
        if (wire.end1 == otherWire.end2) {
            wire.end1Connection = jWire;
            // J2(I, 1) = J
            // If J2(J, 2) = -J then J2(J, 2) = J
            return;  // Line 1338: Jump to end
        }
    }
    
    // Lines 1342-1357: Check connections at end2
    // Only if end2 is not grounded (G% = 0)
    if (wire.end2Connection == -i) {
        return;  // End2 is grounded, skip
    }
    
    for (int j = 0; j < existingWires.size(); j++) {
        int jWire = j + 1;
        const WireDefinition& otherWire = existingWires[j];
        
        // Lines 1344-1349: Check for end2 to end2 connection
        if (wire.end2 == otherWire.end2) {
            wire.end2Connection = -jWire;
            // J2(I, 2) = J
            // If J2(J, 2) = -J then J2(J, 2) = J
            return;  // Line 1349: Jump to end
        }
        
        // Lines 1351-1356: Check for end2 to end1 connection
        if (wire.end2 == otherWire.end1) {
            wire.end2Connection = jWire;
            // J2(I, 2) = J
            // If J2(J, 1) = -J then J2(J, 1) = J
            return;  // Line 1356: Jump to end
        }
    }
}

// ===================================================================
// Lines 1190-1197: Compute direction cosines
// ===================================================================
void GeometryInput::computeDirectionCosines(
    GeometryData& geom,
    int wireIndex
) {
    const WireDefinition& wire = geom.wires[wireIndex];
    
    // Line 1190-1192: Wire direction vector
    double X3 = wire.end2.x - wire.end1.x;
    double Y3 = wire.end2.y - wire.end1.y;
    double Z3 = wire.end2.z - wire.end1.z;
    
    // Line 1193: Wire length
    double D = std::sqrt(X3*X3 + Y3*Y3 + Z3*Z3);
    
    // Lines 1194-1196: Direction cosines
    Point3D dirCos;
    dirCos.x = X3 / D;  // CA(I)
    dirCos.y = Y3 / D;  // CB(I)
    dirCos.z = Z3 / D;  // CG(I)
    geom.directionCosines[wireIndex] = dirCos;
    
    // Line 1197: Segment length
    double segmentLength = D / wire.numSegments;
    geom.segmentLengths[wireIndex] = segmentLength;
    
    // Store radius
    geom.radii[wireIndex] = wire.radius;
}

// ===================================================================
// Lines 1198-1213: Compute connectivity data (pulse assignment)
// ===================================================================
void GeometryInput::computePulseData(
    GeometryData& geom,
    int wireIndex
) {
    const WireDefinition& wire = geom.wires[wireIndex];
    int S1 = wire.numSegments;
    int I1 = wire.end1Connection;
    int I2 = wire.end2Connection;
    
    // Line 1199: First pulse for this wire
    int N1 = geom.numPulses;
    
    // Lines 1200-1201: Set first pulse number
    geom.wires[wireIndex].firstPulse = N1;
    if (S1 == 1 && I1 == 0) {
        geom.wires[wireIndex].firstPulse = 0;  // Single segment, free end
    }
    
    // Lines 1202-1204: Compute last pulse number
    int N = N1 + S1;
    if (I1 == 0) N--;
    if (I2 == 0) N--;
    
    // Line 1205: Check maximum pulse number
    // TODO: Check N > MP
    
    // Lines 1206-1207: Set last pulse number
    geom.wires[wireIndex].lastPulse = N;
    if (S1 == 1 && I2 == 0) {
        geom.wires[wireIndex].lastPulse = 0;
    }
    
    // Update total pulse count
    geom.numPulses = N;
    
    // Lines 1209-1213: Fill pulse connection data
    if (N >= N1) {
        geom.connections.resize(N + 1);
        geom.wireIndex.resize(N + 1);
        
        for (int j = N1; j < N; j++) {
            geom.connections[j][0] = wireIndex + 1;  // C%(J,1) = I
            geom.connections[j][1] = wireIndex + 1;  // C%(J,2) = I
            geom.wireIndex[j] = wireIndex + 1;       // W%(J) = I
        }
        
        // Lines 1214-1215: Set end connections
        geom.connections[N1][0] = I1;
        geom.connections[N][1] = I2;
    }
}

// ===================================================================
// Lines 1216-1254: Compute coordinates of break points
// ===================================================================
void GeometryInput::computeBreakPoints(
    GeometryData& geom,
    int wireIndex
) {
    const WireDefinition& wire = geom.wires[wireIndex];
    int i = wireIndex + 1;  // 1-based
    int N1 = wire.firstPulse;
    int N = wire.lastPulse;
    int S1 = wire.numSegments;
    
    if (N < N1) {
        // Lines 1246-1254: Single segment, 0 pulse case
        int I1 = N1 + 2 * (i - 1);
        geom.X[I1] = wire.end1.x;
        geom.Y[I1] = wire.end1.y;
        geom.Z[I1] = wire.end1.z;
        
        I1++;
        geom.X[I1] = wire.end2.x;
        geom.Y[I1] = wire.end2.y;
        geom.Z[I1] = wire.end2.z;
        return;
    }
    
    // Lines 1217-1229: Set up first break point
    int I1 = N1 + 2 * (i - 1);
    int I3 = I1;
    
    geom.X[I1] = wire.end1.x;
    geom.Y[I1] = wire.end1.y;
    geom.Z[I1] = wire.end1.z;
    
    // Lines 1222-1228: Adjust for connection at end1
    if (geom.connections[N1][0] != 0) {
        int I2 = std::abs(geom.connections[N1][0]);
        double F3 = sgn(geom.connections[N1][0]) * geom.segmentLengths[I2 - 1];
        
        geom.X[I1] -= F3 * geom.directionCosines[I2 - 1].x;
        geom.Y[I1] -= F3 * geom.directionCosines[I2 - 1].y;
        
        if (geom.connections[N1][0] == -i) {
            F3 = -F3;
        }
        geom.Z[I1] -= F3 * geom.directionCosines[I2 - 1].z;
        
        I3++;
    }
    
    // Lines 1230-1236: Fill intermediate break points
    int I6 = N + 2 * i;
    double X3 = wire.end2.x - wire.end1.x;
    double Y3 = wire.end2.y - wire.end1.y;
    double Z3 = wire.end2.z - wire.end1.z;
    
    for (int I4 = I1 + 1; I4 <= I6; I4++) {
        int J = I4 - I3;
        geom.X[I4] = wire.end1.x + J * X3 / S1;
        geom.Y[I4] = wire.end1.y + J * Y3 / S1;
        geom.Z[I4] = wire.end1.z + J * Z3 / S1;
    }
    
    // Lines 1237-1244: Adjust for connection at end2
    if (geom.connections[N][1] != 0) {
        int I2 = std::abs(geom.connections[N][1]);
        double F3 = sgn(geom.connections[N][1]) * geom.segmentLengths[I2 - 1];
        I3 = I6 - 1;
        
        geom.X[I6] = geom.X[I3] + F3 * geom.directionCosines[I2 - 1].x;
        geom.Y[I6] = geom.Y[I3] + F3 * geom.directionCosines[I2 - 1].y;
        
        if (i == -geom.connections[N][1]) {
            F3 = -F3;
        }
        geom.Z[I6] = geom.Z[I3] + F3 * geom.directionCosines[I2 - 1].z;
    }
}

// ===================================================================
// Display functions
// ===================================================================

void GeometryInput::displayWireConnections(const WireDefinition& wire) {
    std::cout << "            COORDINATES      END         NO. OF\n";
    std::cout << "   X       Y       Z       RADIUS     CONNECTION     SEGMENTS\n";
    
    std::cout << wire.end1.x << "  " << wire.end1.y << "  " << wire.end1.z 
              << "          " << wire.end1Connection << "\n";
    std::cout << wire.end2.x << "  " << wire.end2.y << "  " << wire.end2.z
              << "  " << wire.radius << "  " << wire.end2Connection 
              << "  " << wire.numSegments << "\n";
}

void GeometryInput::displayGeometry(const GeometryData& geom) {
    std::cout << "\n                  **** ANTENNA GEOMETRY ****\n";
    
    // Lines 1264-1286: Display all wires and pulses
    // TODO: Implement detailed geometry output
    
    std::cout << "\nTotal wires: " << geom.numWires << "\n";
    std::cout << "Total pulses: " << geom.numPulses << "\n";
}

// ===================================================================
// Validation helpers
// ===================================================================

bool GeometryInput::isZeroLength(const Point3D& end1, const Point3D& end2) {
    return end1 == end2;
}

bool GeometryInput::validateWire(
    const WireDefinition& wire,
    int groundPlane,
    std::string& errorMsg
) {
    if (wire.numSegments <= 0) {
        errorMsg = "Number of segments must be positive";
        return false;
    }
    
    if (wire.radius <= 0) {
        errorMsg = "Radius must be positive";
        return false;
    }
    
    if (isZeroLength(wire.end1, wire.end2)) {
        errorMsg = "Wire has zero length";
        return false;
    }
    
    if (groundPlane < 0) {
        if (wire.end1.z < 0 || wire.end2.z < 0) {
            errorMsg = "Z coordinate cannot be negative with ground plane";
            return false;
        }
    }
    
    return true;
}
