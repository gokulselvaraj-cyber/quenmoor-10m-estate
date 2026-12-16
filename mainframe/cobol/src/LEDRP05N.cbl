      * ==================================================================
      * PROGRAM  : LEDRP05N
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM EXTRACTS THE EMEA OFFSHORE LEDGER FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1995.11.09  CRH   QN88074  FIX ROUNDING ON SPLIT
      * 1996.12.26  PLN   QN39942  INITIAL VERSION
      * 1997.10.11  TVO   QN37088  ADD AUDIT TRAIL RECORD
      * 2007.09.15  AJS   QN25801  FIX ROUNDING ON SPLIT
      * 2023.10.28  SJT   QN21136  ADD CURRENCY EDIT
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. LEDRP05N.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2014-08-04.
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
           COPY LEDO011D.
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
      * THIS STEP RECONCILES THE EMEA OFFSHORE LEDGER FOR THE CLAIMS HANDLER QUEUE
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'LEDRP05N OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-LEDGER-NO
           PERFORM 2200-VALIDATE-OFFSHORE-REF
           PERFORM 2300-VALIDATE-CARGO-CLASS
           PERFORM 2400-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 2500-VALIDATE-SUM-INSURED
           PERFORM 2600-VALIDATE-TREATY-REF
           PERFORM 2700-VALIDATE-INSURED-NAME
           PERFORM 2800-VALIDATE-LINE-COUNT
           PERFORM 2900-VALIDATE-PRIORITY
           PERFORM 3000-VALIDATE-CONTAINER-COUNT
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE LEDO011D TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-LEDGER-NO.
           IF LEDO-LEDGER-NO = SPACES
              MOVE 'E956' TO WS-ERR-CODE
              MOVE 'LEDGER NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-OFFSHORE-REF.
           IF LEDO-OFFSHORE-REF = SPACES
              MOVE 'E725' TO WS-ERR-CODE
              MOVE 'OFFSHORE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-CARGO-CLASS.
           IF LEDO-CARGO-CLASS = SPACES
              MOVE 'E612' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE LEDO-CARGO-CLASS
              WHEN 'TRN' OR 'USD' OR 'XOL'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E674' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2300-EXIT.
           EXIT.

       2400-VALIDATE-GROSS-WEIGHT-KG.
           IF LEDO-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO LEDO-GROSS-WEIGHT-KG
           END-IF
           IF LEDO-GROSS-WEIGHT-KG < ZERO
              MOVE 'E264' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDO-GROSS-WEIGHT-KG > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-SUM-INSURED.
           IF LEDO-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO LEDO-SUM-INSURED
           END-IF
           IF LEDO-SUM-INSURED < ZERO
              MOVE 'E265' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDO-SUM-INSURED > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-TREATY-REF.
           IF LEDO-TREATY-REF = SPACES
              MOVE 'E515' TO WS-ERR-CODE
              MOVE 'TREATY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-INSURED-NAME.
           IF LEDO-INSURED-NAME = SPACES
              MOVE 'E622' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-LINE-COUNT.
           IF LEDO-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO LEDO-LINE-COUNT
           END-IF
           IF LEDO-LINE-COUNT < ZERO
              MOVE 'E326' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDO-LINE-COUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-PRIORITY.
           IF LEDO-PRIORITY NOT NUMERIC
              MOVE ZERO TO LEDO-PRIORITY
           END-IF
           IF LEDO-PRIORITY < ZERO
              MOVE 'E843' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDO-PRIORITY > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-CONTAINER-COUNT.
           IF LEDO-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO LEDO-CONTAINER-COUNT
           END-IF
           IF LEDO-CONTAINER-COUNT < ZERO
              MOVE 'E149' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDO-CONTAINER-COUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       4000-VALIDATE-LINE-COUNT.
           IF LEDO-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO LEDO-LINE-COUNT
           END-IF
           IF LEDO-LINE-COUNT < ZERO
              MOVE 'E376' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDO-LINE-COUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       4000-EXIT.
           EXIT.

       4010-COMPUTE-TAX3.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (LEDO-CONTAINER-COUNT * 1.0000) / 1000
               ON SIZE ERROR
                  MOVE 'E552' TO WS-ERR-CODE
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
       4010-EXIT.
           EXIT.

       4020-VALIDATE-CONTAINER-COUNT.
           IF LEDO-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO LEDO-CONTAINER-COUNT
           END-IF
           IF LEDO-CONTAINER-COUNT < ZERO
              MOVE 'E368' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDO-CONTAINER-COUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       4020-EXIT.
           EXIT.

       4030-VALIDATE-OFFSHORE-REF.
           IF LEDO-OFFSHORE-REF = SPACES
              MOVE 'E574' TO WS-ERR-CODE
              MOVE 'OFFSHORE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4030-EXIT.
           EXIT.

       4040-VALIDATE-TREATY-REF.
           IF LEDO-TREATY-REF = SPACES
              MOVE 'E498' TO WS-ERR-CODE
              MOVE 'TREATY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4040-EXIT.
           EXIT.

       4050-VALIDATE-SUM-INSURED.
           IF LEDO-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO LEDO-SUM-INSURED
           END-IF
           IF LEDO-SUM-INSURED < ZERO
              MOVE 'E418' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDO-SUM-INSURED > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4050-EXIT.
           EXIT.

       4060-VALIDATE-CONTAINER-COUNT.
           IF LEDO-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO LEDO-CONTAINER-COUNT
           END-IF
           IF LEDO-CONTAINER-COUNT < ZERO
              MOVE 'E228' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDO-CONTAINER-COUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       4060-EXIT.
           EXIT.

       4070-COMPUTE-TAX7.
      * APPLY TREATY SHARE TO GROSS
           COMPUTE WS-WORK-AMT ROUNDED =
               (LEDO-GROSS-WEIGHT-KG * WS-SHARE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E904' TO WS-ERR-CODE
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
       4070-EXIT.
           EXIT.

       4080-COMPUTE-TAX1.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (LEDO-CONTAINER-COUNT * WS-SHARE-PCT) / 10000
               ON SIZE ERROR
                  MOVE 'E610' TO WS-ERR-CODE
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
       4080-EXIT.
           EXIT.

       4090-VALIDATE-OFFSHORE-REF.
           IF LEDO-OFFSHORE-REF = SPACES
              MOVE 'E243' TO WS-ERR-CODE
              MOVE 'OFFSHORE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4090-EXIT.
           EXIT.

       4100-COMPUTE-SHARE6.
      * ROUND HALF UP PER FINANCE RULING
           COMPUTE WS-WORK-AMT ROUNDED =
               (LEDO-CONTAINER-COUNT * 1.0000) / 100
               ON SIZE ERROR
                  MOVE 'E164' TO WS-ERR-CODE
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
       4100-EXIT.
           EXIT.

       4110-VALIDATE-SUM-INSURED.
           IF LEDO-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO LEDO-SUM-INSURED
           END-IF
           IF LEDO-SUM-INSURED < ZERO
              MOVE 'E275' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDO-SUM-INSURED > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       4110-EXIT.
           EXIT.

       4120-VALIDATE-PRIORITY.
           IF LEDO-PRIORITY NOT NUMERIC
              MOVE ZERO TO LEDO-PRIORITY
           END-IF
           IF LEDO-PRIORITY < ZERO
              MOVE 'E873' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDO-PRIORITY > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4120-EXIT.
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
           DISPLAY 'LEDRP05N SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'LEDRP05N RECORDS READ    ' WS-READ-CNT
           DISPLAY 'LEDRP05N RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'LEDRP05N ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
