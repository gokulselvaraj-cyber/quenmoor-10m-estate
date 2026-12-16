      * ==================================================================
      * PROGRAM  : EXPVL0SR
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM ENRICHES THE BALTIC CARGO EXPOSURE FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1994.01.26  BGE   QN22206  ADD CURRENCY EDIT
      * 1994.09.23  TVO   QN41930  FIX ROUNDING ON SPLIT
      * 1996.05.11  RKM   QN59499  FIX ROUNDING ON SPLIT
      * 2002.06.15  HLP   QN66897  Y2K DATE EXPANSION
      * 2015.03.03  RKM   QN27290  FIX ROUNDING ON SPLIT
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. EXPVL0SR.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2001-07-03.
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
           COPY EXPC0429.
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
      * THIS STEP EXTRACTS THE BALTIC CARGO EXPOSURE BEFORE IT REACHES THE LEDGER
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'EXPVL0SR OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2200-VALIDATE-CARGO-REF
           PERFORM 2300-VALIDATE-CONTAINER-COUNT
           PERFORM 2400-VALIDATE-QUANTITY
           PERFORM 2500-VALIDATE-PERIL-CODE
           PERFORM 2600-VALIDATE-LINE-COUNT
           PERFORM 2700-VALIDATE-NET-AMOUNT
           PERFORM 2800-VALIDATE-CREATED-BY
           PERFORM 2900-VALIDATE-CURRENCY-CODE
           PERFORM 3000-VALIDATE-APPROVED-FLAG
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE EXPC0429 TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-EXPOSURE-NO.
           IF EXPC-EXPOSURE-NO = SPACES
              MOVE 'E305' TO WS-ERR-CODE
              MOVE 'EXPOSURE NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-CARGO-REF.
           IF EXPC-CARGO-REF = SPACES
              MOVE 'E452' TO WS-ERR-CODE
              MOVE 'CARGO REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-CONTAINER-COUNT.
           IF EXPC-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO EXPC-CONTAINER-COUNT
           END-IF
           IF EXPC-CONTAINER-COUNT < ZERO
              MOVE 'E652' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF EXPC-CONTAINER-COUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-QUANTITY.
           IF EXPC-QUANTITY NOT NUMERIC
              MOVE ZERO TO EXPC-QUANTITY
           END-IF
           IF EXPC-QUANTITY < ZERO
              MOVE 'E974' TO WS-ERR-CODE
              MOVE 'QUANTITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF EXPC-QUANTITY > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-PERIL-CODE.
           IF EXPC-PERIL-CODE = SPACES
              MOVE 'E464' TO WS-ERR-CODE
              MOVE 'PERIL CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE EXPC-PERIL-CODE
              WHEN 'ABC' OR 'TRN' OR 'SRC'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E103' TO WS-ERR-CODE
                 MOVE 'INVALID PERIL CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2500-EXIT.
           EXIT.

       2600-VALIDATE-LINE-COUNT.
           IF EXPC-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO EXPC-LINE-COUNT
           END-IF
           IF EXPC-LINE-COUNT < ZERO
              MOVE 'E769' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF EXPC-LINE-COUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-NET-AMOUNT.
           IF EXPC-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO EXPC-NET-AMOUNT
           END-IF
           IF EXPC-NET-AMOUNT < ZERO
              MOVE 'E883' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF EXPC-NET-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-CREATED-BY.
           IF EXPC-CREATED-BY = SPACES
              MOVE 'E543' TO WS-ERR-CODE
              MOVE 'CREATED BY IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-CURRENCY-CODE.
           IF EXPC-CURRENCY-CODE = SPACES
              MOVE 'E393' TO WS-ERR-CODE
              MOVE 'CURRENCY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE EXPC-CURRENCY-CODE
              WHEN 'NOR' OR 'AAA' OR 'GBP'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E759' TO WS-ERR-CODE
                 MOVE 'INVALID CURRENCY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2900-EXIT.
           EXIT.

       3000-VALIDATE-APPROVED-FLAG.
           IF EXPC-APPROVED-FLAG NOT = 'Y' AND EXPC-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO EXPC-APPROVED-FLAG
           END-IF
       3000-EXIT.
           EXIT.

       4000-VALIDATE-PERIL-CODE.
           IF EXPC-PERIL-CODE = SPACES
              MOVE 'E627' TO WS-ERR-CODE
              MOVE 'PERIL CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE EXPC-PERIL-CODE
              WHEN 'AAA' OR 'ABC' OR 'GBP'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E548' TO WS-ERR-CODE
                 MOVE 'INVALID PERIL CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       4000-EXIT.
           EXIT.

       4010-VALIDATE-APPROVED-FLAG.
           IF EXPC-APPROVED-FLAG NOT = 'Y' AND EXPC-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO EXPC-APPROVED-FLAG
           END-IF
       4010-EXIT.
           EXIT.

       4020-VALIDATE-QUANTITY.
           IF EXPC-QUANTITY NOT NUMERIC
              MOVE ZERO TO EXPC-QUANTITY
           END-IF
           IF EXPC-QUANTITY < ZERO
              MOVE 'E946' TO WS-ERR-CODE
              MOVE 'QUANTITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF EXPC-QUANTITY > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       4020-EXIT.
           EXIT.

       4030-COMPUTE-LOADING9.
      * APPLY TREATY SHARE TO GROSS
           COMPUTE WS-WORK-AMT ROUNDED =
               (EXPC-QUANTITY * 1.0000) / 100
               ON SIZE ERROR
                  MOVE 'E179' TO WS-ERR-CODE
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
           DISPLAY 'EXPVL0SR SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'EXPVL0SR RECORDS READ    ' WS-READ-CNT
           DISPLAY 'EXPVL0SR RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'EXPVL0SR ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
