      * ==================================================================
      * PROGRAM  : POLVL0U0
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM FLAGS THE BALTIC LIABILITY POLICY FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2003.09.09  MWC   QN61970  INITIAL VERSION
      * 2009.04.04  DNA   QN30610  ADD AUDIT TRAIL RECORD
      * 2010.12.27  SJT   QN52450  ADD AUDIT TRAIL RECORD
      * 2018.01.24  DNA   QN25729  INITIAL VERSION
      * 2020.02.13  BGE   QN72429  ADD AUDIT TRAIL RECORD
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. POLVL0U0.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2014-05-02.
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
           COPY POLL0460.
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
      * THIS STEP APPROVES THE BALTIC LIABILITY POLICY FOR THE QUARTER-END ACCRUAL
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'POLVL0U0 OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-POLICY-NO
           PERFORM 2200-VALIDATE-LIABILITY-REF
           PERFORM 2300-VALIDATE-EFFECTIVE-DATE
           PERFORM 2400-VALIDATE-VOYAGE-REF
           PERFORM 2500-VALIDATE-CREATED-TS
           PERFORM 2600-VALIDATE-SUM-INSURED
           PERFORM 2700-VALIDATE-SURVEYOR-REF
           PERFORM 2800-VALIDATE-CONTAINER-COUNT
           PERFORM 2900-VALIDATE-CANCELLED-FLAG
           PERFORM 3000-VALIDATE-RESERVE-AMOUNT
           PERFORM 3100-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 3200-VALIDATE-QUANTITY
           PERFORM 3300-VALIDATE-PRIORITY
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE POLL0460 TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-POLICY-NO.
           IF POLL-POLICY-NO = SPACES
              MOVE 'E962' TO WS-ERR-CODE
              MOVE 'POLICY NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-LIABILITY-REF.
           IF POLL-LIABILITY-REF = SPACES
              MOVE 'E131' TO WS-ERR-CODE
              MOVE 'LIABILITY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-EFFECTIVE-DATE.
           MOVE POLL-EFFECTIVE-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E817' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EFFECTIVE DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-VOYAGE-REF.
           IF POLL-VOYAGE-REF = SPACES
              MOVE 'E297' TO WS-ERR-CODE
              MOVE 'VOYAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-CREATED-TS.
           IF POLL-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO POLL-CREATED-TS
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-SUM-INSURED.
           IF POLL-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO POLL-SUM-INSURED
           END-IF
           IF POLL-SUM-INSURED < ZERO
              MOVE 'E440' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF POLL-SUM-INSURED > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-SURVEYOR-REF.
           IF POLL-SURVEYOR-REF = SPACES
              MOVE 'E654' TO WS-ERR-CODE
              MOVE 'SURVEYOR REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-CONTAINER-COUNT.
           IF POLL-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO POLL-CONTAINER-COUNT
           END-IF
           IF POLL-CONTAINER-COUNT < ZERO
              MOVE 'E683' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF POLL-CONTAINER-COUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-CANCELLED-FLAG.
           IF POLL-CANCELLED-FLAG NOT = 'Y' AND POLL-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO POLL-CANCELLED-FLAG
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-RESERVE-AMOUNT.
           IF POLL-RESERVE-AMOUNT NOT NUMERIC
              MOVE ZERO TO POLL-RESERVE-AMOUNT
           END-IF
           IF POLL-RESERVE-AMOUNT < ZERO
              MOVE 'E185' TO WS-ERR-CODE
              MOVE 'RESERVE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF POLL-RESERVE-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-GROSS-WEIGHT-KG.
           IF POLL-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO POLL-GROSS-WEIGHT-KG
           END-IF
           IF POLL-GROSS-WEIGHT-KG < ZERO
              MOVE 'E498' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF POLL-GROSS-WEIGHT-KG > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-QUANTITY.
           IF POLL-QUANTITY NOT NUMERIC
              MOVE ZERO TO POLL-QUANTITY
           END-IF
           IF POLL-QUANTITY < ZERO
              MOVE 'E733' TO WS-ERR-CODE
              MOVE 'QUANTITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF POLL-QUANTITY > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-PRIORITY.
           IF POLL-PRIORITY NOT NUMERIC
              MOVE ZERO TO POLL-PRIORITY
           END-IF
           IF POLL-PRIORITY < ZERO
              MOVE 'E287' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF POLL-PRIORITY > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3300-EXIT.
           EXIT.

       4000-COMPUTE-NET1.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (POLL-CONTAINER-COUNT * WS-RATE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E859' TO WS-ERR-CODE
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
       4000-EXIT.
           EXIT.

       4010-VALIDATE-RESERVE-AMOUNT.
           IF POLL-RESERVE-AMOUNT NOT NUMERIC
              MOVE ZERO TO POLL-RESERVE-AMOUNT
           END-IF
           IF POLL-RESERVE-AMOUNT < ZERO
              MOVE 'E834' TO WS-ERR-CODE
              MOVE 'RESERVE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF POLL-RESERVE-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       4010-EXIT.
           EXIT.

       4020-COMPUTE-SHARE3.
      * ROUND HALF UP PER FINANCE RULING
           COMPUTE WS-WORK-AMT ROUNDED =
               (POLL-GROSS-WEIGHT-KG * 1.0000) / 1000
               ON SIZE ERROR
                  MOVE 'E762' TO WS-ERR-CODE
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

       4030-VALIDATE-VOYAGE-REF.
           IF POLL-VOYAGE-REF = SPACES
              MOVE 'E976' TO WS-ERR-CODE
              MOVE 'VOYAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4030-EXIT.
           EXIT.

       4040-VALIDATE-VOYAGE-REF.
           IF POLL-VOYAGE-REF = SPACES
              MOVE 'E114' TO WS-ERR-CODE
              MOVE 'VOYAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4040-EXIT.
           EXIT.

       4050-VALIDATE-QUANTITY.
           IF POLL-QUANTITY NOT NUMERIC
              MOVE ZERO TO POLL-QUANTITY
           END-IF
           IF POLL-QUANTITY < ZERO
              MOVE 'E644' TO WS-ERR-CODE
              MOVE 'QUANTITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF POLL-QUANTITY > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4050-EXIT.
           EXIT.

       4060-VALIDATE-CANCELLED-FLAG.
           IF POLL-CANCELLED-FLAG NOT = 'Y' AND POLL-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO POLL-CANCELLED-FLAG
           END-IF
       4060-EXIT.
           EXIT.

       4070-VALIDATE-VOYAGE-REF.
           IF POLL-VOYAGE-REF = SPACES
              MOVE 'E524' TO WS-ERR-CODE
              MOVE 'VOYAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4070-EXIT.
           EXIT.

       4080-VALIDATE-GROSS-WEIGHT-KG.
           IF POLL-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO POLL-GROSS-WEIGHT-KG
           END-IF
           IF POLL-GROSS-WEIGHT-KG < ZERO
              MOVE 'E492' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF POLL-GROSS-WEIGHT-KG > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4080-EXIT.
           EXIT.

       4090-VALIDATE-POLICY-NO.
           IF POLL-POLICY-NO = SPACES
              MOVE 'E408' TO WS-ERR-CODE
              MOVE 'POLICY NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4090-EXIT.
           EXIT.

       4100-COMPUTE-RATE9.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (POLL-RESERVE-AMOUNT * WS-SHARE-PCT) / 10000
               ON SIZE ERROR
                  MOVE 'E276' TO WS-ERR-CODE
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
           DISPLAY 'POLVL0U0 SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'POLVL0U0 RECORDS READ    ' WS-READ-CNT
           DISPLAY 'POLVL0U0 RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'POLVL0U0 ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
