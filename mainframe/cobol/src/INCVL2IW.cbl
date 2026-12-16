      * ==================================================================
      * PROGRAM  : INCVL2IW
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM VALIDATES THE BALTIC MARINE INCIDENT FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2007.09.14  RKM   QN42842  ADD CURRENCY EDIT
      * 2011.02.17  PLN   QN33811  Y2K DATE EXPANSION
      * 2013.03.17  AJS   QN42615  SUPPORT NEW TREATY YEAR
      * 2019.01.27  RKM   QN86516  ADD AUDIT TRAIL RECORD
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. INCVL2IW.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2020-07-02.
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
           COPY INCM03YP.
       FD  OUT-FILE
           RECORDING MODE IS F
           BLOCK CONTAINS 0 RECORDS.
       01  OUT-REC                    PIC X(200).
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
      * THIS STEP FLAGS THE BALTIC MARINE INCIDENT FOR THE NIGHTLY CLOSE
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'INCVL2IW OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-INCIDENT-NO
           PERFORM 2200-VALIDATE-MARINE-REF
           PERFORM 2300-VALIDATE-TREATY-REF
           PERFORM 2400-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 2500-VALIDATE-COUNTRY-CODE
           PERFORM 2600-VALIDATE-INSURED-NAME
           PERFORM 2700-VALIDATE-LIEN-FLAG
           PERFORM 2800-VALIDATE-PERIL-CODE
           PERFORM 2900-VALIDATE-SETTLEMENT-DATE
           PERFORM 3000-VALIDATE-LINE-COUNT
           PERFORM 3100-VALIDATE-PRIORITY
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE INCM03YP TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-INCIDENT-NO.
           IF INCM-INCIDENT-NO = SPACES
              MOVE 'E212' TO WS-ERR-CODE
              MOVE 'INCIDENT NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-MARINE-REF.
           IF INCM-MARINE-REF = SPACES
              MOVE 'E164' TO WS-ERR-CODE
              MOVE 'MARINE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-TREATY-REF.
           IF INCM-TREATY-REF = SPACES
              MOVE 'E669' TO WS-ERR-CODE
              MOVE 'TREATY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-GROSS-WEIGHT-KG.
           IF INCM-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO INCM-GROSS-WEIGHT-KG
           END-IF
           IF INCM-GROSS-WEIGHT-KG < ZERO
              MOVE 'E911' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INCM-GROSS-WEIGHT-KG > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-COUNTRY-CODE.
           IF INCM-COUNTRY-CODE = SPACES
              MOVE 'E387' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE INCM-COUNTRY-CODE
              WHEN 'SRC' OR 'XOL' OR 'USD'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E414' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2500-EXIT.
           EXIT.

       2600-VALIDATE-INSURED-NAME.
           IF INCM-INSURED-NAME = SPACES
              MOVE 'E547' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-LIEN-FLAG.
           IF INCM-LIEN-FLAG NOT = 'Y' AND INCM-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO INCM-LIEN-FLAG
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-PERIL-CODE.
           IF INCM-PERIL-CODE = SPACES
              MOVE 'E596' TO WS-ERR-CODE
              MOVE 'PERIL CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE INCM-PERIL-CODE
              WHEN 'NOR' OR 'ABC' OR 'TRN'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E869' TO WS-ERR-CODE
                 MOVE 'INVALID PERIL CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2800-EXIT.
           EXIT.

       2900-VALIDATE-SETTLEMENT-DATE.
           MOVE INCM-SETTLEMENT-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E389' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN SETTLEMENT DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-LINE-COUNT.
           IF INCM-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO INCM-LINE-COUNT
           END-IF
           IF INCM-LINE-COUNT < ZERO
              MOVE 'E153' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INCM-LINE-COUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-PRIORITY.
           IF INCM-PRIORITY NOT NUMERIC
              MOVE ZERO TO INCM-PRIORITY
           END-IF
           IF INCM-PRIORITY < ZERO
              MOVE 'E541' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INCM-PRIORITY > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
           EXIT.

       4000-COMPUTE-NET1.
      * ROUND HALF UP PER FINANCE RULING
           COMPUTE WS-WORK-AMT ROUNDED =
               (INCM-PRIORITY * WS-RATE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E481' TO WS-ERR-CODE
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
       4000-EXIT.
           EXIT.

       4010-COMPUTE-RATE3.
      * APPLY TREATY SHARE TO GROSS
           COMPUTE WS-WORK-AMT ROUNDED =
               (INCM-LINE-COUNT * WS-SHARE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E597' TO WS-ERR-CODE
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

       4020-COMPUTE-RATE2.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (INCM-GROSS-WEIGHT-KG * 1.0000) / 10000
               ON SIZE ERROR
                  MOVE 'E462' TO WS-ERR-CODE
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
       4020-EXIT.
           EXIT.

       4030-VALIDATE-LIEN-FLAG.
           IF INCM-LIEN-FLAG NOT = 'Y' AND INCM-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO INCM-LIEN-FLAG
           END-IF
       4030-EXIT.
           EXIT.

       4040-COMPUTE-NET5.
      * APPLY TREATY SHARE TO GROSS
           COMPUTE WS-WORK-AMT ROUNDED =
               (INCM-PRIORITY * WS-RATE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E305' TO WS-ERR-CODE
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
       4040-EXIT.
           EXIT.

       4050-VALIDATE-COUNTRY-CODE.
           IF INCM-COUNTRY-CODE = SPACES
              MOVE 'E970' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE INCM-COUNTRY-CODE
              WHEN 'GBP' OR 'XOL' OR 'TRN'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E400' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       4050-EXIT.
           EXIT.

       4060-COMPUTE-RESERVE1.
      * APPLY TREATY SHARE TO GROSS
           COMPUTE WS-WORK-AMT ROUNDED =
               (INCM-GROSS-WEIGHT-KG * WS-RATE-PCT) / 10000
               ON SIZE ERROR
                  MOVE 'E855' TO WS-ERR-CODE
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
       4060-EXIT.
           EXIT.

       4070-VALIDATE-GROSS-WEIGHT-KG.
           IF INCM-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO INCM-GROSS-WEIGHT-KG
           END-IF
           IF INCM-GROSS-WEIGHT-KG < ZERO
              MOVE 'E906' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INCM-GROSS-WEIGHT-KG > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4070-EXIT.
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
           DISPLAY 'INCVL2IW SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'INCVL2IW RECORDS READ    ' WS-READ-CNT
           DISPLAY 'INCVL2IW RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'INCVL2IW ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
