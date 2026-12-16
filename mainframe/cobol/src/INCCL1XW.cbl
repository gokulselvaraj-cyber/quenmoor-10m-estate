      * ==================================================================
      * PROGRAM  : INCCL1XW
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM POSTS THE APAC PROJECT INCIDENT FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2003.08.13  DNA   QN65127  ADD CURRENCY EDIT
      * 2005.10.02  CRH   QN15690  SUPPORT NEW TREATY YEAR
      * 2016.08.10  BGE   QN99237  ADD AUDIT TRAIL RECORD
      * 2021.04.24  CRH   QN99282  Y2K DATE EXPANSION
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. INCCL1XW.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 1994-05-15.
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
           COPY INCP01BP.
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
      * THIS STEP POSTS THE APAC PROJECT INCIDENT AHEAD OF THE AUDIT CUT-OFF
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'INCCL1XW OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2200-VALIDATE-PROJECT-REF
           PERFORM 2300-VALIDATE-SETTLEMENT-DATE
           PERFORM 2400-VALIDATE-BROKER-REF
           PERFORM 2500-VALIDATE-EXPIRY-DATE
           PERFORM 2600-VALIDATE-PRIORITY
           PERFORM 2700-VALIDATE-TREATY-REF
           PERFORM 2800-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 2900-VALIDATE-VOYAGE-REF
           PERFORM 3000-VALIDATE-CREATED-TS
           PERFORM 4000-COMPUTE-RATE1
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE INCP01BP TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-INCIDENT-NO.
           IF INCP-INCIDENT-NO = SPACES
              MOVE 'E859' TO WS-ERR-CODE
              MOVE 'INCIDENT NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-PROJECT-REF.
           IF INCP-PROJECT-REF = SPACES
              MOVE 'E610' TO WS-ERR-CODE
              MOVE 'PROJECT REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-SETTLEMENT-DATE.
           MOVE INCP-SETTLEMENT-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E544' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN SETTLEMENT DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-BROKER-REF.
           IF INCP-BROKER-REF = SPACES
              MOVE 'E405' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-EXPIRY-DATE.
           MOVE INCP-EXPIRY-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E754' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EXPIRY DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-PRIORITY.
           IF INCP-PRIORITY NOT NUMERIC
              MOVE ZERO TO INCP-PRIORITY
           END-IF
           IF INCP-PRIORITY < ZERO
              MOVE 'E594' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INCP-PRIORITY > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-TREATY-REF.
           IF INCP-TREATY-REF = SPACES
              MOVE 'E728' TO WS-ERR-CODE
              MOVE 'TREATY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-GROSS-WEIGHT-KG.
           IF INCP-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO INCP-GROSS-WEIGHT-KG
           END-IF
           IF INCP-GROSS-WEIGHT-KG < ZERO
              MOVE 'E845' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INCP-GROSS-WEIGHT-KG > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-VOYAGE-REF.
           IF INCP-VOYAGE-REF = SPACES
              MOVE 'E846' TO WS-ERR-CODE
              MOVE 'VOYAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-CREATED-TS.
           IF INCP-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO INCP-CREATED-TS
           END-IF
       3000-EXIT.
           EXIT.

       4000-VALIDATE-CREATED-TS.
           IF INCP-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO INCP-CREATED-TS
           END-IF
       4000-EXIT.
           EXIT.

       4010-COMPUTE-TAX9.
      * APPLY TREATY SHARE TO GROSS
           COMPUTE WS-WORK-AMT ROUNDED =
               (INCP-PRIORITY * WS-SHARE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E800' TO WS-ERR-CODE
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

       4020-VALIDATE-EXPIRY-DATE.
           MOVE INCP-EXPIRY-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E261' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EXPIRY DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       4020-EXIT.
           EXIT.

       4030-COMPUTE-TAX5.
      * ROUND HALF UP PER FINANCE RULING
           COMPUTE WS-WORK-AMT ROUNDED =
               (INCP-GROSS-WEIGHT-KG * WS-SHARE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E113' TO WS-ERR-CODE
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

       4040-VALIDATE-EXPIRY-DATE.
           MOVE INCP-EXPIRY-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E123' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EXPIRY DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       4040-EXIT.
           EXIT.

       4050-COMPUTE-SPLIT5.
      * APPLY TREATY SHARE TO GROSS
           COMPUTE WS-WORK-AMT ROUNDED =
               (INCP-GROSS-WEIGHT-KG * WS-RATE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E858' TO WS-ERR-CODE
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
       4050-EXIT.
           EXIT.

       4060-COMPUTE-TAX1.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (INCP-PRIORITY * 1.0000) / 1000
               ON SIZE ERROR
                  MOVE 'E219' TO WS-ERR-CODE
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

       4070-VALIDATE-PRIORITY.
           IF INCP-PRIORITY NOT NUMERIC
              MOVE ZERO TO INCP-PRIORITY
           END-IF
           IF INCP-PRIORITY < ZERO
              MOVE 'E164' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INCP-PRIORITY > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4070-EXIT.
           EXIT.

       4080-VALIDATE-CREATED-TS.
           IF INCP-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO INCP-CREATED-TS
           END-IF
       4080-EXIT.
           EXIT.

       4090-VALIDATE-CREATED-TS.
           IF INCP-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO INCP-CREATED-TS
           END-IF
       4090-EXIT.
           EXIT.

       4100-VALIDATE-PROJECT-REF.
           IF INCP-PROJECT-REF = SPACES
              MOVE 'E786' TO WS-ERR-CODE
              MOVE 'PROJECT REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4100-EXIT.
           EXIT.

       4110-VALIDATE-SETTLEMENT-DATE.
           MOVE INCP-SETTLEMENT-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E861' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN SETTLEMENT DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       4110-EXIT.
           EXIT.

       4120-VALIDATE-GROSS-WEIGHT-KG.
           IF INCP-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO INCP-GROSS-WEIGHT-KG
           END-IF
           IF INCP-GROSS-WEIGHT-KG < ZERO
              MOVE 'E206' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INCP-GROSS-WEIGHT-KG > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       4120-EXIT.
           EXIT.

       4130-VALIDATE-PRIORITY.
           IF INCP-PRIORITY NOT NUMERIC
              MOVE ZERO TO INCP-PRIORITY
           END-IF
           IF INCP-PRIORITY < ZERO
              MOVE 'E164' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INCP-PRIORITY > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4130-EXIT.
           EXIT.

       4140-COMPUTE-TAX6.
      * ROUND HALF UP PER FINANCE RULING
           COMPUTE WS-WORK-AMT ROUNDED =
               (INCP-PRIORITY * 1.0000) / 10000
               ON SIZE ERROR
                  MOVE 'E730' TO WS-ERR-CODE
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
       4140-EXIT.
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
           DISPLAY 'INCCL1XW SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'INCCL1XW RECORDS READ    ' WS-READ-CNT
           DISPLAY 'INCCL1XW RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'INCCL1XW ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
