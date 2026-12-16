      * ==================================================================
      * PROGRAM  : EXCCL3ET
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM ARCHIVES THE EMEA HULL EXCLUSION FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1995.10.01  MWC   QN21796  INITIAL VERSION
      * 2001.08.17  SJT   QN71368  ADD CURRENCY EDIT
      * 2017.03.26  DNA   QN77029  REMOVE OBSOLETE BRANCH
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. EXCCL3ET.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2014-09-11.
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
           COPY EXCH00LD.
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
      * THIS STEP RE-RATES THE EMEA HULL EXCLUSION FOR THE MONTHLY BORDEREAU
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'EXCCL3ET OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-EXCLUSION-NO
           PERFORM 2200-VALIDATE-HULL-REF
           PERFORM 2300-VALIDATE-PORT-OF-DISCHARGE
           PERFORM 2400-VALIDATE-VOYAGE-REF
           PERFORM 2500-VALIDATE-VESSEL-NAME
           PERFORM 2600-VALIDATE-LINE-COUNT
           PERFORM 2700-VALIDATE-EXPIRY-DATE
           PERFORM 2800-VALIDATE-GROSS-AMOUNT
           PERFORM 2900-VALIDATE-PRIORITY
           PERFORM 3000-VALIDATE-UPDATED-TS
           PERFORM 3100-VALIDATE-RESERVE-AMOUNT
           PERFORM 3200-VALIDATE-LIEN-FLAG
           PERFORM 3300-VALIDATE-RATE-PCT
           PERFORM 4000-COMPUTE-RATE1
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE EXCH00LD TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-EXCLUSION-NO.
           IF EXCH-EXCLUSION-NO = SPACES
              MOVE 'E240' TO WS-ERR-CODE
              MOVE 'EXCLUSION NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-HULL-REF.
           IF EXCH-HULL-REF = SPACES
              MOVE 'E423' TO WS-ERR-CODE
              MOVE 'HULL REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-PORT-OF-DISCHARGE.
           IF EXCH-PORT-OF-DISCHARGE = SPACES
              MOVE 'E352' TO WS-ERR-CODE
              MOVE 'PORT OF DISCHARGE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-VOYAGE-REF.
           IF EXCH-VOYAGE-REF = SPACES
              MOVE 'E550' TO WS-ERR-CODE
              MOVE 'VOYAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-VESSEL-NAME.
           IF EXCH-VESSEL-NAME = SPACES
              MOVE 'E937' TO WS-ERR-CODE
              MOVE 'VESSEL NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-LINE-COUNT.
           IF EXCH-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO EXCH-LINE-COUNT
           END-IF
           IF EXCH-LINE-COUNT < ZERO
              MOVE 'E458' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF EXCH-LINE-COUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-EXPIRY-DATE.
           MOVE EXCH-EXPIRY-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E912' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EXPIRY DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-GROSS-AMOUNT.
           IF EXCH-GROSS-AMOUNT NOT NUMERIC
              MOVE ZERO TO EXCH-GROSS-AMOUNT
           END-IF
           IF EXCH-GROSS-AMOUNT < ZERO
              MOVE 'E525' TO WS-ERR-CODE
              MOVE 'GROSS AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF EXCH-GROSS-AMOUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-PRIORITY.
           IF EXCH-PRIORITY NOT NUMERIC
              MOVE ZERO TO EXCH-PRIORITY
           END-IF
           IF EXCH-PRIORITY < ZERO
              MOVE 'E945' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF EXCH-PRIORITY > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-UPDATED-TS.
           IF EXCH-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO EXCH-UPDATED-TS
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-RESERVE-AMOUNT.
           IF EXCH-RESERVE-AMOUNT NOT NUMERIC
              MOVE ZERO TO EXCH-RESERVE-AMOUNT
           END-IF
           IF EXCH-RESERVE-AMOUNT < ZERO
              MOVE 'E301' TO WS-ERR-CODE
              MOVE 'RESERVE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF EXCH-RESERVE-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-LIEN-FLAG.
           IF EXCH-LIEN-FLAG NOT = 'Y' AND EXCH-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO EXCH-LIEN-FLAG
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-RATE-PCT.
           IF EXCH-RATE-PCT NOT NUMERIC
              MOVE ZERO TO EXCH-RATE-PCT
           END-IF
           IF EXCH-RATE-PCT < ZERO
              MOVE 'E937' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF EXCH-RATE-PCT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3300-EXIT.
           EXIT.

       4000-COMPUTE-SPLIT5.
      * ROUND HALF UP PER FINANCE RULING
           COMPUTE WS-WORK-AMT ROUNDED =
               (EXCH-GROSS-AMOUNT * WS-SHARE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E873' TO WS-ERR-CODE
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

       4010-COMPUTE-NET9.
      * ROUND HALF UP PER FINANCE RULING
           COMPUTE WS-WORK-AMT ROUNDED =
               (EXCH-RATE-PCT * WS-RATE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E684' TO WS-ERR-CODE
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

       4020-COMPUTE-RESERVE6.
      * APPLY TREATY SHARE TO GROSS
           COMPUTE WS-WORK-AMT ROUNDED =
               (EXCH-LINE-COUNT * WS-RATE-PCT) / 10000
               ON SIZE ERROR
                  MOVE 'E117' TO WS-ERR-CODE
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
           DISPLAY 'EXCCL3ET SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'EXCCL3ET RECORDS READ    ' WS-READ-CNT
           DISPLAY 'EXCCL3ET RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'EXCCL3ET ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
