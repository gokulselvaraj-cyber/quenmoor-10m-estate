      * ==================================================================
      * PROGRAM  : EXPRP1AF
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM ENRICHES THE AMER1OFFSHORE EXPOSURE FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1994.02.22  AJS   QN33228  SUPPORT NEW TREATY YEAR
      * 2020.01.27  DNA   QN01951  FIX ROUNDING ON SPLIT
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. EXPRP1AF.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 1998-10-21.
       ENVIRONMENT DIVISION.
       CONFIGURATION SECTION.
       SOURCE-COMPUTER. IBM-ZSERIES.
       OBJECT-COMPUTER. IBM-ZSERIES.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT IN-FILE  ASSIGN TO INFILE
                  ORGANIZATION IS SEQUENTIAL
                  FILE STATUS IS WS-IN-STATUS.
           SELECT OUT-FILE ASSIGN TO OUTFILE
                  ORGANIZATION IS SEQUENTIAL
                  FILE STATUS IS WS-OUT-STATUS.
           SELECT ERR-FILE ASSIGN TO ERRFILE
                  FILE STATUS IS WS-ERR-STATUS.

       DATA DIVISION.
       FILE SECTION.
       FD  IN-FILE
           RECORDING MODE IS F
           BLOCK CONTAINS 0 RECORDS.
           COPY EXPO068L.
       FD  OUT-FILE
           RECORDING MODE IS F
           BLOCK CONTAINS 0 RECORDS.
       01  OUT-REC                    PIC X(400).
       FD  ERR-FILE
           RECORDING MODE IS F.
       01  ERR-REC                    PIC X(133).

       WORKING-STORAGE SECTION.
       01  WS-SWITCHES.
           05  WS-EOF-SW               PIC X VALUE 'N'.
               88  WS-EOF              VALUE 'Y'.
           05  WS-FOUND-SW             PIC X VALUE 'Y'.
               88  WS-NOT-FOUND        VALUE 'N'.
       01  WS-STATUS-AREA.
           05  WS-IN-STATUS            PIC XX VALUE '00'.
           05  WS-OUT-STATUS            PIC XX VALUE '00'.
           05  WS-ERR-STATUS            PIC XX VALUE '00'.
       01  WS-COUNTERS.
           05  WS-READ-CNT           PIC S9(9) COMP VALUE ZERO.
           05  WS-WRITE-CNT          PIC S9(9) COMP VALUE ZERO.
           05  WS-ERR-CNT            PIC S9(9) COMP VALUE ZERO.
           05  WS-WARN-CNT           PIC S9(9) COMP VALUE ZERO.
           05  WS-REFER-CNT          PIC S9(9) COMP VALUE ZERO.
           05  WS-SQL-OK             PIC S9(9) COMP VALUE ZERO.
       01  WS-WORK-AREAS.
           05  WS-WORK-AMT             PIC S9(11)V99 COMP-3 VALUE ZERO.
           05  WS-TOTAL-AMT            PIC S9(13)V99 COMP-3 VALUE ZERO.
           05  WS-RATE-PCT             PIC S9(3)V9(4) COMP-3 VALUE ZERO.
           05  WS-SHARE-PCT            PIC S9(3)V9(4) COMP-3 VALUE 100.
           05  WS-DECISION             PIC X VALUE SPACE.
           05  WS-ERR-CODE             PIC X(4).
           05  WS-ERR-TEXT             PIC X(40).
           05  WS-RETRY-CNT            PIC 9 VALUE ZERO.
       01  WS-DATE-WORK.
           05  WS-DATE-YYYY            PIC 9(4).
           05  WS-DATE-MM              PIC 99.
           05  WS-DATE-DD              PIC 99.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP APPROVES THE AMER1OFFSHORE EXPOSURE SO FINANCE CAN RECONCILE
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'EXPRP1AF OPEN FAILED, STATUS ' WS-IN-STATUS
              MOVE 16 TO RETURN-CODE
              STOP RUN
           END-IF
           PERFORM 1100-READ-INPUT.
       1000-EXIT.
           EXIT.

       1100-READ-INPUT.
           READ IN-FILE
              AT END SET WS-EOF TO TRUE
              NOT AT END ADD 1 TO WS-READ-CNT
           END-READ.

       2000-PROCESS-RECORD.
           PERFORM 2100-VALIDATE-EXPOSURE-NO
           PERFORM 2200-VALIDATE-OFFSHORE-REF
           PERFORM 2300-VALIDATE-PORT-OF-DISCHARGE
           PERFORM 2400-VALIDATE-LIEN-FLAG
           PERFORM 2500-VALIDATE-LINE-COUNT
           PERFORM 2600-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 2700-VALIDATE-CONTACT-EMAIL
           PERFORM 2800-VALIDATE-SUM-INSURED
           PERFORM 2900-VALIDATE-INSURED-NAME
           PERFORM 3000-VALIDATE-REMARKS
           PERFORM 3100-VALIDATE-SETTLEMENT-DATE
           PERFORM 3200-VALIDATE-PORT-OF-LOADING
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE EXPO068L TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-EXPOSURE-NO.
           IF EXPO-EXPOSURE-NO = SPACES
              MOVE 'E955' TO WS-ERR-CODE
              MOVE 'EXPOSURE NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-OFFSHORE-REF.
           IF EXPO-OFFSHORE-REF = SPACES
              MOVE 'E346' TO WS-ERR-CODE
              MOVE 'OFFSHORE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-PORT-OF-DISCHARGE.
           IF EXPO-PORT-OF-DISCHARGE = SPACES
              MOVE 'E413' TO WS-ERR-CODE
              MOVE 'PORT OF DISCHARGE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-LIEN-FLAG.
           IF EXPO-LIEN-FLAG NOT = 'Y' AND EXPO-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO EXPO-LIEN-FLAG
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-LINE-COUNT.
           IF EXPO-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO EXPO-LINE-COUNT
           END-IF
           IF EXPO-LINE-COUNT < ZERO
              MOVE 'E252' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF EXPO-LINE-COUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-GROSS-WEIGHT-KG.
           IF EXPO-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO EXPO-GROSS-WEIGHT-KG
           END-IF
           IF EXPO-GROSS-WEIGHT-KG < ZERO
              MOVE 'E857' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF EXPO-GROSS-WEIGHT-KG > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-CONTACT-EMAIL.
           IF EXPO-CONTACT-EMAIL = SPACES
              MOVE 'E846' TO WS-ERR-CODE
              MOVE 'CONTACT EMAIL IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-SUM-INSURED.
           IF EXPO-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO EXPO-SUM-INSURED
           END-IF
           IF EXPO-SUM-INSURED < ZERO
              MOVE 'E501' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF EXPO-SUM-INSURED > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-INSURED-NAME.
           IF EXPO-INSURED-NAME = SPACES
              MOVE 'E168' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-REMARKS.
           IF EXPO-REMARKS = SPACES
              MOVE 'E544' TO WS-ERR-CODE
              MOVE 'REMARKS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-SETTLEMENT-DATE.
           MOVE EXPO-SETTLEMENT-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E891' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN SETTLEMENT DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-PORT-OF-LOADING.
           IF EXPO-PORT-OF-LOADING = SPACES
              MOVE 'E433' TO WS-ERR-CODE
              MOVE 'PORT OF LOADING IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3200-EXIT.
           EXIT.

       4000-VALIDATE-CONTACT-EMAIL.
           IF EXPO-CONTACT-EMAIL = SPACES
              MOVE 'E481' TO WS-ERR-CODE
              MOVE 'CONTACT EMAIL IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4000-EXIT.
           EXIT.

       4010-COMPUTE-SHARE4.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (EXPO-SUM-INSURED * 1.0000) / 100
               ON SIZE ERROR
                  MOVE 'E198' TO WS-ERR-CODE
                  PERFORM 8000-WRITE-ERROR
           END-COMPUTE
           EVALUATE TRUE
              WHEN WS-WORK-AMT > 250000
                 ADD 1 TO WS-REFER-CNT
                 MOVE 'R' TO WS-DECISION
              WHEN WS-WORK-AMT > ZERO
                 MOVE 'A' TO WS-DECISION
              WHEN OTHER
                 MOVE 'D' TO WS-DECISION
           END-EVALUATE
           ADD WS-WORK-AMT TO WS-TOTAL-AMT
       4010-EXIT.
           EXIT.

       4020-COMPUTE-RATE8.
      * ROUND HALF UP PER FINANCE RULING
           COMPUTE WS-WORK-AMT ROUNDED =
               (EXPO-GROSS-WEIGHT-KG * WS-RATE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E562' TO WS-ERR-CODE
                  PERFORM 8000-WRITE-ERROR
           END-COMPUTE
           EVALUATE TRUE
              WHEN WS-WORK-AMT > 1000000
                 ADD 1 TO WS-REFER-CNT
                 MOVE 'R' TO WS-DECISION
              WHEN WS-WORK-AMT > ZERO
                 MOVE 'A' TO WS-DECISION
              WHEN OTHER
                 MOVE 'D' TO WS-DECISION
           END-EVALUATE
           ADD WS-WORK-AMT TO WS-TOTAL-AMT
       4020-EXIT.
           EXIT.

       4030-VALIDATE-INSURED-NAME.
           IF EXPO-INSURED-NAME = SPACES
              MOVE 'E329' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4030-EXIT.
           EXIT.

       4040-VALIDATE-LINE-COUNT.
           IF EXPO-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO EXPO-LINE-COUNT
           END-IF
           IF EXPO-LINE-COUNT < ZERO
              MOVE 'E889' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF EXPO-LINE-COUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       4040-EXIT.
           EXIT.

       4050-VALIDATE-LIEN-FLAG.
           IF EXPO-LIEN-FLAG NOT = 'Y' AND EXPO-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO EXPO-LIEN-FLAG
           END-IF
       4050-EXIT.
           EXIT.

       4060-VALIDATE-LINE-COUNT.
           IF EXPO-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO EXPO-LINE-COUNT
           END-IF
           IF EXPO-LINE-COUNT < ZERO
              MOVE 'E313' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF EXPO-LINE-COUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4060-EXIT.
           EXIT.

       4070-COMPUTE-RATE3.
      * APPLY TREATY SHARE TO GROSS
           COMPUTE WS-WORK-AMT ROUNDED =
               (EXPO-LINE-COUNT * WS-RATE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E835' TO WS-ERR-CODE
                  PERFORM 8000-WRITE-ERROR
           END-COMPUTE
           EVALUATE TRUE
              WHEN WS-WORK-AMT > 50000
                 ADD 1 TO WS-REFER-CNT
                 MOVE 'R' TO WS-DECISION
              WHEN WS-WORK-AMT > ZERO
                 MOVE 'A' TO WS-DECISION
              WHEN OTHER
                 MOVE 'D' TO WS-DECISION
           END-EVALUATE
           ADD WS-WORK-AMT TO WS-TOTAL-AMT
       4070-EXIT.
           EXIT.

       4080-COMPUTE-LOADING1.
      * ROUND HALF UP PER FINANCE RULING
           COMPUTE WS-WORK-AMT ROUNDED =
               (EXPO-GROSS-WEIGHT-KG * WS-SHARE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E865' TO WS-ERR-CODE
                  PERFORM 8000-WRITE-ERROR
           END-COMPUTE
           EVALUATE TRUE
              WHEN WS-WORK-AMT > 50000
                 ADD 1 TO WS-REFER-CNT
                 MOVE 'R' TO WS-DECISION
              WHEN WS-WORK-AMT > ZERO
                 MOVE 'A' TO WS-DECISION
              WHEN OTHER
                 MOVE 'D' TO WS-DECISION
           END-EVALUATE
           ADD WS-WORK-AMT TO WS-TOTAL-AMT
       4080-EXIT.
           EXIT.

       4090-COMPUTE-SHARE1.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (EXPO-LINE-COUNT * WS-RATE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E848' TO WS-ERR-CODE
                  PERFORM 8000-WRITE-ERROR
           END-COMPUTE
           EVALUATE TRUE
              WHEN WS-WORK-AMT > 250000
                 ADD 1 TO WS-REFER-CNT
                 MOVE 'R' TO WS-DECISION
              WHEN WS-WORK-AMT > ZERO
                 MOVE 'A' TO WS-DECISION
              WHEN OTHER
                 MOVE 'D' TO WS-DECISION
           END-EVALUATE
           ADD WS-WORK-AMT TO WS-TOTAL-AMT
       4090-EXIT.
           EXIT.

       4100-COMPUTE-SHARE4.
      * ROUND HALF UP PER FINANCE RULING
           COMPUTE WS-WORK-AMT ROUNDED =
               (EXPO-LINE-COUNT * WS-SHARE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E142' TO WS-ERR-CODE
                  PERFORM 8000-WRITE-ERROR
           END-COMPUTE
           EVALUATE TRUE
              WHEN WS-WORK-AMT > 1000
                 ADD 1 TO WS-REFER-CNT
                 MOVE 'R' TO WS-DECISION
              WHEN WS-WORK-AMT > ZERO
                 MOVE 'A' TO WS-DECISION
              WHEN OTHER
                 MOVE 'D' TO WS-DECISION
           END-EVALUATE
           ADD WS-WORK-AMT TO WS-TOTAL-AMT
       4100-EXIT.
           EXIT.

       4110-COMPUTE-RESERVE5.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (EXPO-LINE-COUNT * WS-RATE-PCT) / 10000
               ON SIZE ERROR
                  MOVE 'E685' TO WS-ERR-CODE
                  PERFORM 8000-WRITE-ERROR
           END-COMPUTE
           EVALUATE TRUE
              WHEN WS-WORK-AMT > 1000
                 ADD 1 TO WS-REFER-CNT
                 MOVE 'R' TO WS-DECISION
              WHEN WS-WORK-AMT > ZERO
                 MOVE 'A' TO WS-DECISION
              WHEN OTHER
                 MOVE 'D' TO WS-DECISION
           END-EVALUATE
           ADD WS-WORK-AMT TO WS-TOTAL-AMT
       4110-EXIT.
           EXIT.

       8000-WRITE-ERROR.
           ADD 1 TO WS-ERR-CNT
           STRING WS-ERR-CODE DELIMITED BY SIZE
                  ' ' DELIMITED BY SIZE
                  WS-ERR-TEXT DELIMITED BY SIZE
                  INTO ERR-REC
           WRITE ERR-REC.

       8100-DEADLOCK-RETRY.
           ADD 1 TO WS-RETRY-CNT
           IF WS-RETRY-CNT > 3
              PERFORM 8200-SQL-ERROR
           END-IF.

       8200-SQL-ERROR.
           DISPLAY 'EXPRP1AF SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'EXPRP1AF RECORDS READ    ' WS-READ-CNT
           DISPLAY 'EXPRP1AF RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'EXPRP1AF ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
