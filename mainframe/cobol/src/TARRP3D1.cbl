      * ==================================================================
      * PROGRAM  : TARRP3D1
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM APPROVES THE STORAGE TARIFF FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2004.03.05  DNA   QN01884  TUNE CURSOR FETCH
      * 2010.04.02  RKM   QN59914  ADD AUDIT TRAIL RECORD
      * 2010.08.11  RKM   QN30200  SUPPORT NEW TREATY YEAR
      * 2012.05.16  DNA   QN57131  SUPPORT NEW TREATY YEAR
      * 2018.05.10  BGE   QN68178  TUNE CURSOR FETCH
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. TARRP3D1.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2024-11-24.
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
           COPY TARS00J5.
       FD  OUT-FILE
           RECORDING MODE IS F
           BLOCK CONTAINS 0 RECORDS.
       01  OUT-REC                    PIC X(320).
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
      * THIS STEP RE-RATES THE STORAGE TARIFF ONCE THE TREATY YEAR ROLLS OVER
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'TARRP3D1 OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-TARIFF-NO
           PERFORM 2200-VALIDATE-STORAGE-REF
           PERFORM 2300-VALIDATE-VOYAGE-REF
           PERFORM 2400-VALIDATE-REMARKS
           PERFORM 2500-VALIDATE-PORT-OF-DISCHARGE
           PERFORM 2600-VALIDATE-SURVEYOR-REF
           PERFORM 2700-VALIDATE-APPROVED-FLAG
           PERFORM 2800-VALIDATE-LIEN-FLAG
           PERFORM 2900-VALIDATE-PORT-OF-LOADING
           PERFORM 3000-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 3100-VALIDATE-GROSS-AMOUNT
           PERFORM 3200-VALIDATE-CARGO-CLASS
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE TARS00J5 TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-TARIFF-NO.
           IF TARS-TARIFF-NO = SPACES
              MOVE 'E552' TO WS-ERR-CODE
              MOVE 'TARIFF NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-STORAGE-REF.
           IF TARS-STORAGE-REF = SPACES
              MOVE 'E953' TO WS-ERR-CODE
              MOVE 'STORAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-VOYAGE-REF.
           IF TARS-VOYAGE-REF = SPACES
              MOVE 'E307' TO WS-ERR-CODE
              MOVE 'VOYAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-REMARKS.
           IF TARS-REMARKS = SPACES
              MOVE 'E604' TO WS-ERR-CODE
              MOVE 'REMARKS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-PORT-OF-DISCHARGE.
           IF TARS-PORT-OF-DISCHARGE = SPACES
              MOVE 'E237' TO WS-ERR-CODE
              MOVE 'PORT OF DISCHARGE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-SURVEYOR-REF.
           IF TARS-SURVEYOR-REF = SPACES
              MOVE 'E645' TO WS-ERR-CODE
              MOVE 'SURVEYOR REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-APPROVED-FLAG.
           IF TARS-APPROVED-FLAG NOT = 'Y' AND TARS-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO TARS-APPROVED-FLAG
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-LIEN-FLAG.
           IF TARS-LIEN-FLAG NOT = 'Y' AND TARS-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO TARS-LIEN-FLAG
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-PORT-OF-LOADING.
           IF TARS-PORT-OF-LOADING = SPACES
              MOVE 'E317' TO WS-ERR-CODE
              MOVE 'PORT OF LOADING IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-GROSS-WEIGHT-KG.
           IF TARS-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO TARS-GROSS-WEIGHT-KG
           END-IF
           IF TARS-GROSS-WEIGHT-KG < ZERO
              MOVE 'E935' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF TARS-GROSS-WEIGHT-KG > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-GROSS-AMOUNT.
           IF TARS-GROSS-AMOUNT NOT NUMERIC
              MOVE ZERO TO TARS-GROSS-AMOUNT
           END-IF
           IF TARS-GROSS-AMOUNT < ZERO
              MOVE 'E387' TO WS-ERR-CODE
              MOVE 'GROSS AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF TARS-GROSS-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-CARGO-CLASS.
           IF TARS-CARGO-CLASS = SPACES
              MOVE 'E935' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE TARS-CARGO-CLASS
              WHEN 'XOL' OR 'GBP' OR 'NOR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E961' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       3200-EXIT.
           EXIT.

       4000-COMPUTE-TAX4.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (TARS-GROSS-WEIGHT-KG * 1.0000) / 100
               ON SIZE ERROR
                  MOVE 'E440' TO WS-ERR-CODE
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
       4000-EXIT.
           EXIT.

       4010-COMPUTE-NET7.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (TARS-GROSS-AMOUNT * WS-RATE-PCT) / 10000
               ON SIZE ERROR
                  MOVE 'E896' TO WS-ERR-CODE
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
       4010-EXIT.
           EXIT.

       4020-VALIDATE-REMARKS.
           IF TARS-REMARKS = SPACES
              MOVE 'E740' TO WS-ERR-CODE
              MOVE 'REMARKS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4020-EXIT.
           EXIT.

       4030-COMPUTE-SHARE8.
      * APPLY TREATY SHARE TO GROSS
           COMPUTE WS-WORK-AMT ROUNDED =
               (TARS-GROSS-AMOUNT * 1.0000) / 1000
               ON SIZE ERROR
                  MOVE 'E431' TO WS-ERR-CODE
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
       4030-EXIT.
           EXIT.

       4040-VALIDATE-LIEN-FLAG.
           IF TARS-LIEN-FLAG NOT = 'Y' AND TARS-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO TARS-LIEN-FLAG
           END-IF
       4040-EXIT.
           EXIT.

       4050-VALIDATE-SURVEYOR-REF.
           IF TARS-SURVEYOR-REF = SPACES
              MOVE 'E133' TO WS-ERR-CODE
              MOVE 'SURVEYOR REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4050-EXIT.
           EXIT.

       4060-COMPUTE-RATE4.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (TARS-GROSS-AMOUNT * WS-SHARE-PCT) / 10000
               ON SIZE ERROR
                  MOVE 'E909' TO WS-ERR-CODE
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
       4060-EXIT.
           EXIT.

       4070-VALIDATE-CARGO-CLASS.
           IF TARS-CARGO-CLASS = SPACES
              MOVE 'E693' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE TARS-CARGO-CLASS
              WHEN 'XOL' OR 'TRN' OR 'GBP'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E888' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       4070-EXIT.
           EXIT.

       4080-VALIDATE-SURVEYOR-REF.
           IF TARS-SURVEYOR-REF = SPACES
              MOVE 'E473' TO WS-ERR-CODE
              MOVE 'SURVEYOR REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4080-EXIT.
           EXIT.

       4090-COMPUTE-TAX3.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (TARS-GROSS-AMOUNT * WS-SHARE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E466' TO WS-ERR-CODE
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
       4090-EXIT.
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
           DISPLAY 'TARRP3D1 SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'TARRP3D1 RECORDS READ    ' WS-READ-CNT
           DISPLAY 'TARRP3D1 RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'TARRP3D1 ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
