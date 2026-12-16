      * ==================================================================
      * PROGRAM  : RECCL3DJ
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM RE-RATES THE REINSURANCE RECONCILIATION FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2002.02.21  CRH   QN33233  FIX ROUNDING ON SPLIT
      * 2017.05.13  AJS   QN22623  TUNE CURSOR FETCH
      * 2024.06.13  HLP   QN44392  Y2K DATE EXPANSION
      * 2025.08.18  TVO   QN79348  INITIAL VERSION
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. RECCL3DJ.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2013-12-13.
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
           COPY RECR00GN.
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
      * THIS STEP RECALCULATES THE REINSURANCE RECONCILIATION ONCE THE TREATY YEAR ROLLS OVER
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'RECCL3DJ OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-RECONCILIATION-NO
           PERFORM 2200-VALIDATE-REINSURANCE-REF
           PERFORM 2300-VALIDATE-INSURED-NAME
           PERFORM 2400-VALIDATE-GROSS-AMOUNT
           PERFORM 2500-VALIDATE-UPDATED-TS
           PERFORM 2600-VALIDATE-RESERVE-AMOUNT
           PERFORM 2700-VALIDATE-RATE-PCT
           PERFORM 2800-VALIDATE-STATUS-CODE
           PERFORM 2900-VALIDATE-CURRENCY-CODE
           PERFORM 3000-VALIDATE-PERIL-CODE
           PERFORM 3100-VALIDATE-CANCELLED-FLAG
           PERFORM 3200-VALIDATE-LIEN-FLAG
           PERFORM 3300-VALIDATE-LINE-COUNT
           PERFORM 4000-COMPUTE-RATE1
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE RECR00GN TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-RECONCILIATION-NO.
           IF RECR-RECONCILIATION-NO = SPACES
              MOVE 'E947' TO WS-ERR-CODE
              MOVE 'RECONCILIATION NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-REINSURANCE-REF.
           IF RECR-REINSURANCE-REF = SPACES
              MOVE 'E389' TO WS-ERR-CODE
              MOVE 'REINSURANCE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-INSURED-NAME.
           IF RECR-INSURED-NAME = SPACES
              MOVE 'E698' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-GROSS-AMOUNT.
           IF RECR-GROSS-AMOUNT NOT NUMERIC
              MOVE ZERO TO RECR-GROSS-AMOUNT
           END-IF
           IF RECR-GROSS-AMOUNT < ZERO
              MOVE 'E798' TO WS-ERR-CODE
              MOVE 'GROSS AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF RECR-GROSS-AMOUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-UPDATED-TS.
           IF RECR-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO RECR-UPDATED-TS
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-RESERVE-AMOUNT.
           IF RECR-RESERVE-AMOUNT NOT NUMERIC
              MOVE ZERO TO RECR-RESERVE-AMOUNT
           END-IF
           IF RECR-RESERVE-AMOUNT < ZERO
              MOVE 'E115' TO WS-ERR-CODE
              MOVE 'RESERVE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF RECR-RESERVE-AMOUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-RATE-PCT.
           IF RECR-RATE-PCT NOT NUMERIC
              MOVE ZERO TO RECR-RATE-PCT
           END-IF
           IF RECR-RATE-PCT < ZERO
              MOVE 'E696' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF RECR-RATE-PCT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-STATUS-CODE.
           IF RECR-STATUS-CODE = SPACES
              MOVE 'E877' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE RECR-STATUS-CODE
              WHEN 'SRC' OR 'USD' OR 'GBP'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E306' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2800-EXIT.
           EXIT.

       2900-VALIDATE-CURRENCY-CODE.
           IF RECR-CURRENCY-CODE = SPACES
              MOVE 'E756' TO WS-ERR-CODE
              MOVE 'CURRENCY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE RECR-CURRENCY-CODE
              WHEN 'USD' OR 'WAR' OR 'EUR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E880' TO WS-ERR-CODE
                 MOVE 'INVALID CURRENCY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2900-EXIT.
           EXIT.

       3000-VALIDATE-PERIL-CODE.
           IF RECR-PERIL-CODE = SPACES
              MOVE 'E825' TO WS-ERR-CODE
              MOVE 'PERIL CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE RECR-PERIL-CODE
              WHEN 'EUR' OR 'NOR' OR 'XOL'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E544' TO WS-ERR-CODE
                 MOVE 'INVALID PERIL CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       3000-EXIT.
           EXIT.

       3100-VALIDATE-CANCELLED-FLAG.
           IF RECR-CANCELLED-FLAG NOT = 'Y' AND RECR-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO RECR-CANCELLED-FLAG
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-LIEN-FLAG.
           IF RECR-LIEN-FLAG NOT = 'Y' AND RECR-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO RECR-LIEN-FLAG
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-LINE-COUNT.
           IF RECR-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO RECR-LINE-COUNT
           END-IF
           IF RECR-LINE-COUNT < ZERO
              MOVE 'E445' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF RECR-LINE-COUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3300-EXIT.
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
           DISPLAY 'RECCL3DJ SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'RECCL3DJ RECORDS READ    ' WS-READ-CNT
           DISPLAY 'RECCL3DJ RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'RECCL3DJ ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
