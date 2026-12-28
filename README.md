# Mininec3_object_test

From main.cpp call to:
  FrequencyInput()
  EnvironmentInput()
  GeometryInput()
  PrintCurrent

From GeometryInput call to:
  Connections()
  GeometryOutput()
  ExcitationInput()

From Connections call to:
  WriteConnection()

From PrintCurrent call to:
  ImpedanceMatrix()

From ImpedanceMatrix call to:
  buildZ()
  Factorization()
  MatSolve()
  SourceData()

From buildZ call to:
  Beta_247_315()

From Beta_247_315 call to:
  Gosub102()
  Sub_273_312()

From Gosub102 call to:
  Gosub113()
  Gosub135()

From Sub_272_312 call to:
  Gosub87()

From Gosub87 call to:
  Gosub113()
  Gosub135()

From Gosub135 call to:
  KernelEval()

From KernelEval call to:
  EllipticIntegral()

  
****************************************
    WAVE LENGTH = 1.000 METERS
INPUT FILE: /home/jonny/projects/Mininec-Claude/MININEC_VERTICAL.INP
   In WriteConnection()
            COORDINATES                          END          NO. OF
   X           Y           Z        RADIUS       CONNECTION   SEGMENTS
0.000	0.000	0.000		-1
0.000	0.000	0.250	0.00100	0	 5

WIRE NO.  1	 COORDINATES						  CONNECTION	PULSE
  X      Y      Z    RADIUS	END 1	END 2	 NO.
  0.0000	  0.0000	  0.0000	0.00100	  -1	   1	   1
  0.0000	  0.0000	  0.0500	0.00100	   1	   1	   2
  0.0000	  0.0000	  0.1000	0.00100	   1	   1	   3
  0.0000	  0.0000	  0.1500	0.00100	   1	   1	   4
  0.0000	  0.0000	  0.2000	0.00100	   1	   0	   5
Leaving GeometryOutput. 
Entry of PrintCurrents
Entry of ImpedanceMatrix
Entry of buildZ
Entry of Factorization
Entry of MatSolve
Entry of SourceData

******************** SOURCE DATA ********************
PULSE 1 VOLTAGE = 1.0 , 0.0j
CURRENT = 2.00855e-02 , -9.62292e-03j
IMPEDANCE = 4.04927e+01 , 1.93999e+01j
POWER = 0.01004276 WATTS
Size of S.CurrX: 6
Exit of ImpedanceMatrix


************ CURRENT DATA ************

WIRE NO. 1
PULSE        REAL         IMAGINARY     MAGNITUDE     PHASE
 NO.         (AMPS)       (AMPS)        (AMPS)        (DEGREES)
   1    2.00855e-02   -9.62292e-03    2.22717e-02     -25.59897
   2    1.91713e-02   -1.04329e-02    2.18262e-02     -28.55484
   3    1.65032e-02   -9.65447e-03    1.91197e-02     -30.32788
   4    1.22906e-02   -7.58387e-03    1.44421e-02     -31.67652
   5    6.82020e-03   -4.39501e-03    8.11364e-03     -32.79820
   E    0.00000e+00    0.00000e+00    0.00000e+00       0.00000
Exit of PrintCurrents

****************************************
    WAVE LENGTH = 1.000 METERS
INPUT FILE: /home/jonny/projects/Mininec-Claude/MININEC_DIPOLE.INP
   In WriteConnection()
            COORDINATES                          END          NO. OF
   X           Y           Z        RADIUS       CONNECTION   SEGMENTS
0.000	0.000	-0.250		0
0.000	0.000	0.250	0.00100	0	 10

WIRE NO.  1	 COORDINATES						  CONNECTION	PULSE
  X      Y      Z    RADIUS	END 1	END 2	 NO.
  0.0000	  0.0000	 -0.2000	0.00100	   0	   1	   1
  0.0000	  0.0000	 -0.1500	0.00100	   1	   1	   2
  0.0000	  0.0000	 -0.1000	0.00100	   1	   1	   3
  0.0000	  0.0000	 -0.0500	0.00100	   1	   1	   4
  0.0000	  0.0000	  0.0000	0.00100	   1	   1	   5
  0.0000	  0.0000	  0.0500	0.00100	   1	   1	   6
  0.0000	  0.0000	  0.1000	0.00100	   1	   1	   7
  0.0000	  0.0000	  0.1500	0.00100	   1	   1	   8
  0.0000	  0.0000	  0.2000	0.00100	   1	   0	   9
Leaving GeometryOutput. 
Entry of PrintCurrents
Entry of ImpedanceMatrix
Entry of buildZ
Entry of Factorization
Entry of MatSolve
Entry of SourceData

******************** SOURCE DATA ********************
PULSE 5 VOLTAGE = 1.0 , 0.0j
CURRENT = 1.00428e-02 , -4.81145e-03j
IMPEDANCE = 8.09853e+01 , 3.87996e+01j
POWER = 0.00502139 WATTS
Size of S.CurrX: 10
Exit of ImpedanceMatrix


************ CURRENT DATA ************

WIRE NO. 1
PULSE        REAL         IMAGINARY     MAGNITUDE     PHASE
 NO.         (AMPS)       (AMPS)        (AMPS)        (DEGREES)
   E    0.00000e+00    0.00000e+00    0.00000e+00       0.00000
   1    3.41011e-03   -2.19750e-03    4.05683e-03     -32.79808
   2    6.14531e-03   -3.79192e-03    7.22105e-03     -31.67640
   3    8.25162e-03   -4.82722e-03    9.55988e-03     -30.32776
   4    9.58567e-03   -5.21646e-03    1.09131e-02     -28.55472
   5    1.00428e-02   -4.81145e-03    1.11359e-02     -25.59885
   6    9.58567e-03   -5.21646e-03    1.09131e-02     -28.55472
   7    8.25162e-03   -4.82722e-03    9.55988e-03     -30.32776
   8    6.14531e-03   -3.79192e-03    7.22105e-03     -31.67640
   9    3.41011e-03   -2.19750e-03    4.05683e-03     -32.79808
   E    0.00000e+00    0.00000e+00    0.00000e+00       0.00000
Exit of PrintCurrents

****************************************
    WAVE LENGTH = 1.000 METERS
INPUT FILE: /home/jonny/projects/Mininec-Claude/MININEC_THIN.INP
   In WriteConnection()
            COORDINATES                          END          NO. OF
   X           Y           Z        RADIUS       CONNECTION   SEGMENTS
0.000	0.000	-0.250		0
0.000	0.000	0.250	0.00005	0	 10

WIRE NO.  1	 COORDINATES						  CONNECTION	PULSE
  X      Y      Z    RADIUS	END 1	END 2	 NO.
  0.0000	  0.0000	 -0.2000	0.00005	   0	   1	   1
  0.0000	  0.0000	 -0.1500	0.00005	   1	   1	   2
  0.0000	  0.0000	 -0.1000	0.00005	   1	   1	   3
  0.0000	  0.0000	 -0.0500	0.00005	   1	   1	   4
  0.0000	  0.0000	  0.0000	0.00005	   1	   1	   5
  0.0000	  0.0000	  0.0500	0.00005	   1	   1	   6
  0.0000	  0.0000	  0.1000	0.00005	   1	   1	   7
  0.0000	  0.0000	  0.1500	0.00005	   1	   1	   8
  0.0000	  0.0000	  0.2000	0.00005	   1	   0	   9
Leaving GeometryOutput. 
Entry of PrintCurrents
Entry of ImpedanceMatrix
Entry of buildZ
Entry of Factorization
Entry of MatSolve
Entry of SourceData

******************** SOURCE DATA ********************
PULSE 5 VOLTAGE = 1.0 , 0.0j
CURRENT = 1.00229e-02 , -5.42229e-03j
IMPEDANCE = 7.71823e+01 , 4.17547e+01j
POWER = 0.00501147 WATTS
Size of S.CurrX: 10
Exit of ImpedanceMatrix


************ CURRENT DATA ************

WIRE NO. 1
PULSE        REAL         IMAGINARY     MAGNITUDE     PHASE
 NO.         (AMPS)       (AMPS)        (AMPS)        (DEGREES)
   E    0.00000e+00    0.00000e+00    0.00000e+00       0.00000
   1    3.26499e-03   -2.07805e-03    3.87020e-03     -32.47534
   2    6.02924e-03   -3.73725e-03    7.09357e-03     -31.79292
   3    8.18198e-03   -4.91269e-03    9.54355e-03     -30.98177
   4    9.55240e-03   -5.50303e-03    1.10241e-02     -29.94575
   5    1.00229e-02   -5.42229e-03    1.13956e-02     -28.41284
   6    9.55240e-03   -5.50303e-03    1.10241e-02     -29.94575
   7    8.18198e-03   -4.91269e-03    9.54355e-03     -30.98177
   8    6.02924e-03   -3.73725e-03    7.09357e-03     -31.79292
   9    3.26499e-03   -2.07805e-03    3.87020e-03     -32.47534
   E    0.00000e+00    0.00000e+00    0.00000e+00       0.00000
Exit of PrintCurrents
