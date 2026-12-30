#include "ZMatrix.hpp"

void ZMatrix::reset(int n)
{
    m_N = n;
    m_ZR.assign(n+1, std::vector<double>(n+1, 0.0));
    m_ZI.assign(n+1, std::vector<double>(n+1, 0.0));
}

void ZMatrix::factorize()
{
    m_Pa.resize(m_N+1);

    // 381 X = N
    // 382 PCTN = X * (X - 1) * (X + X - 1)
    for (int K =1; K <= (m_N-1); K++)     // 383 FOR K = 1 TO N - 1
    {
        // 384 REM ----- SEARCH FOR PIVOT
        // 385 T = ZR(K, K) * ZR(K, K) + ZI(K, K) * ZI(K, K)
        double T = m_ZR[K][K]*m_ZR[K][K] + m_ZI[K][K]*m_ZI[K][K];
        int I1 = K;
        // 386 I1 = K
        for (int I = K+1; I <= m_N; I++)   // 387 FOR I = K + 1 TO N
        {
            double T1 = m_ZR[I][K]*m_ZR[I][K] + m_ZI[I][K]*m_ZI[I][K]; // 388 T1 = ZR(I, K) * ZR(I, K) + ZI(I, K) * ZI(I, K)
            if (T1 < T) continue;  // 389 IF T1 < T THEN 392
            I1 = I;     // 390 I1 = I
            T = T1;     // 391 T = T1
        }               // 392 NEXT I
        // 393 REM ----- EXCHANGE ROWS K AND I1
        if (I1 != K)    // 394 IF I1 = K THEN 403
        {
            for (int J = 1; J <= m_N; J++)  // 395 FOR J = 1 TO N
            {
                double T1 = m_ZR[K][J];         // 396 T1 = ZR(K, J)
                double T2 = m_ZI[K][J];         // 397 T2 = ZI(K, J)
                m_ZR[K][J] = m_ZR[I1][J];       // 398 ZR(K, J) = ZR(I1, J)
                m_ZI[K][J] = m_ZI[I1][J];       // 399 ZI(K, J) = ZI(I1, J)
                m_ZR[I1][J] = T1;               // 400 ZR(I1, J) = T1
                m_ZI[I1][J] = T2 ;              // 401 ZI(I1, J) = T2
            }  // 402 NEXT J
        }
        m_Pa[K] = I1;               // 403 P(K) = I1
        //   404 REM ----- SUBTRACT ROW K FROM ROWS K+1 TO N
        for (int I = K+1; I <= m_N; I++)    //   405 FOR I = K + 1 TO N
        {
            //   406 REM ----- COMPUTE MULTIPLIER L(I,K)
            //   407 T1 = (ZR(I, K) * ZR(K, K) + ZI(I, K) * ZI(K, K)) / T
            double T1 = (m_ZR[I][K]*m_ZR[K][K] + m_ZI[I][K]*m_ZI[K][K])/T;
            //   408 T2 = (ZI(I, K) * ZR(K, K) - ZR(I, K) * ZI(K, K)) / T
            double T2 = (m_ZI[I][K]*m_ZR[K][K] - m_ZR[I][K]*m_ZI[K][K])/T;
            m_ZR[I][K] = T1;        // 409 ZR(I, K) = T1
            m_ZI[I][K] = T2;        // 410 ZI(I, K) = T2
            // 411 REM ----- SUBTRACT ROW K FROM ROW I
            for (int J = K+1; J <= m_N; J++)   // 412 FOR J = K + 1 TO N
            {
                //   413 ZR(I, J) = ZR(I, J) - (ZR(K, J) * T1 - ZI(K, J) * T2)
                m_ZR[I][J] = m_ZR[I][J] - (m_ZR[K][J]*T1 - m_ZI[K][J]*T2);

                //   414 ZI(I, J) = ZI(I, J) - (ZR(K, J) * T2 + ZI(K, J) * T1)
                m_ZI[I][J] = m_ZI[I][J] - (m_ZR[K][J] * T2 + m_ZI[K][J] * T1);

            }           //   415 NEXT J
        }           //   416 NEXT I
        //   417 X = N - K
        //   418 PCT = 1 - X * (X - 1) * (X + X - 1) / PCTN
        //           419 GOSUB 1599
    }           //  420 NEXT K
}

void ZMatrix::solve(std::vector<double>& CR, std::vector<double>& CI) const
{
    //   438 REM ----- PERMUTE EXCITATION
    for (int K = 1; K <= m_N -1; ++K)    //   439 FOR K = 1 TO N - 1
    {
        int I1 = m_Pa[K];       // 440 I1 = P(K)
        if (I1 != K)      // 441 IF I1 = K THEN 448
        {
            double T1 = CR[K];    // 442 T1 = CR(K)
            double T2 = CI[K];    // 443 T2 = CI(K)
            CR[K] = CR[I1];     // 444 CR(K) = CR(I1)
            CI[K] = CI[I1];     // 445 CI(K) = CI(I1)
            CR[I1] = T1;          // 446 CR(I1) = T1
            CI[I1] = T2;          // 447 CI(I1) = T2
        }
    }   // 448 NEXT K

    // 449 REM ----- FORWARD ELIMINATION
    for (int I = 2; I <= m_N; ++I)   // 450 FOR I = 2 TO N
    {
        double T1 = 0.0;    // 451 T1 = 0
        double T2 = 0.0;    // 452 T2 = 0
        for (int J = 1; J <= I-1; ++J)  // 453 FOR J = 1 TO I - 1
        {
            // 454 T1 = T1 + ZR(I, J) * CR(J) - ZI(I, J) * CI(J)
            T1 = T1 + m_ZR[I][J]*CR[J] - m_ZI[I][J]*CI[J];
            // 455 T2 = T2 + ZR(I, J) * CI(J) + ZI(I, J) * CR(J)
            T2 = T2 + m_ZR[I][J]*CI[J] + m_ZI[I][J]*CR[J];
        }   // 456 NEXT J
        CR[I] = CR[I] - T1;  // 457 CR(I) = CR(I) - T1
        CI[I] = CI[I] - T2; // 458 CI(I) = CI(I) - T2
    }   // 459 NEXT I

    // 460 REM ----- BACK SUBSTITUTION
    for (int I = m_N; I >= 1; --I)     // 461 FOR I = N TO 1 STEP -1
    {
        double T1 = 0.0;    // 462 T1 = 0
        double T2 = 0.0;    // 463 T2 = 0
        if (I != m_N)       // 464 IF I = N THEN 469
        {
            for (int J = I + 1; J <= m_N; ++J)    // 465 FOR J = I + 1 TO N
            {
                // 466 T1 = T1 + ZR(I, J) * CR(J) - ZI(I, J) * CI(J)
                T1 = T1 + m_ZR[I][J]*CR[J] - m_ZI[I][J]*CI[J];
                // 467 T2 = T2 + ZR(I, J) * CI(J) + ZI(I, J) * CR(J)
                T2 = T2 + m_ZR[I][J]*CI[J] + m_ZI[I][J]*CR[J];
            }   // 468 NEXT J
        }
        // 469 T = ZR(I, I) * ZR(I, I) + ZI(I, I) * ZI(I, I)
        double T = m_ZR[I][I] * m_ZR[I][I] + m_ZI[I][I]*m_ZI[I][I];
        T1 = CR[I] - T1;     // 470 T1 = CR(I) - T1
        T2 = CI[I] - T2;     // 471 T2 = CI(I) - T2
        // 472 CR(I) = (T1 * ZR(I, I) + T2 * ZI(I, I)) / T
        CR[I] = (T1*m_ZR[I][I] + T2*m_ZI[I][I])/T;
        // 473 CI(I) = (T2 * ZR(I, I) - T1 * ZI(I, I)) / T
        CI[I] = (T2 * m_ZR[I][I] - T1*m_ZI[I][I])/T;
    }           //   474 NEXT I
}
