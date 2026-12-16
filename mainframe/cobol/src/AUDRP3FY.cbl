      * ==================================================================
      * PROGRAM  : AUDRP3FY
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM EXTRACTS THE EMEA REINSURANCE AUDIT FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1998.06.12  PLN   QN84416  INITIAL VERSION
      * 2013.12.10  RKM   QN55158  TUNE CURSOR FETCH
      * 2015.01.15  BGE   QN93645  Y2K DATE EXPANSION
      * 2016.02.06  RKM   QN04219  ADD AUDIT TRAIL RECORD
      * 2018.01.10  SJT   QN27962  TUNE CURSOR FETCH
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. AUDRP3FY.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2000-03-13.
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
           COPY AUDR00L8.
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
      * THIS STEP POSTS THE EMEA REINSURANCE AUDIT ONCE THE TREATY YEAR ROLLS OVER
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'AUDRP3FY OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-AUDIT-NO
           PERFORM 2200-VALIDATE-REINSURANCE-REF
           PERFORM 2300-VALIDATE-RATE-PCT
           PERFORM 2400-VALIDATE-GROSS-AMOUNT
           PERFORM 2500-VALIDATE-SUM-INSURED
           PERFORM 2600-VALIDATE-DEDUCTIBLE-AMOUNT
           PERFORM 2700-VALIDATE-PORT-OF-DISCHARGE
           PERFORM 2800-VALIDATE-SETTLEMENT-DATE
           PERFORM 2900-VALIDATE-NET-AMOUNT
           PERFORM 3000-VALIDATE-BROKER-REF
           PERFORM 3100-VALIDATE-CONTAINER-COUNT
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE AUDR00L8 TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-AUDIT-NO.
           IF AUDR-AUDIT-NO = SPACES
              MOVE 'E111' TO WS-ERR-CODE
              MOVE 'AUDIT NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-REINSURANCE-REF.
           IF AUDR-REINSURANCE-REF = SPACES
              MOVE 'E763' TO WS-ERR-CODE
              MOVE 'REINSURANCE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-RATE-PCT.
           IF AUDR-RATE-PCT NOT NUMERIC
              MOVE ZERO TO AUDR-RATE-PCT
           END-IF
           IF AUDR-RATE-PCT < ZERO
              MOVE 'E334' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF AUDR-RATE-PCT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-GROSS-AMOUNT.
           IF AUDR-GROSS-AMOUNT NOT NUMERIC
              MOVE ZERO TO AUDR-GROSS-AMOUNT
           END-IF
           IF AUDR-GROSS-AMOUNT < ZERO
              MOVE 'E682' TO WS-ERR-CODE
              MOVE 'GROSS AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF AUDR-GROSS-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-SUM-INSURED.
           IF AUDR-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO AUDR-SUM-INSURED
           END-IF
           IF AUDR-SUM-INSURED < ZERO
              MOVE 'E480' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF AUDR-SUM-INSURED > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-DEDUCTIBLE-AMOUNT.
           IF AUDR-DEDUCTIBLE-AMOUNT NOT NUMERIC
              MOVE ZERO TO AUDR-DEDUCTIBLE-AMOUNT
           END-IF
           IF AUDR-DEDUCTIBLE-AMOUNT < ZERO
              MOVE 'E409' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF AUDR-DEDUCTIBLE-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-PORT-OF-DISCHARGE.
           IF AUDR-PORT-OF-DISCHARGE = SPACES
              MOVE 'E791' TO WS-ERR-CODE
              MOVE 'PORT OF DISCHARGE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-SETTLEMENT-DATE.
           MOVE AUDR-SETTLEMENT-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E996' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN SETTLEMENT DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-NET-AMOUNT.
           IF AUDR-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO AUDR-NET-AMOUNT
           END-IF
           IF AUDR-NET-AMOUNT < ZERO
              MOVE 'E714' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF AUDR-NET-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-BROKER-REF.
           IF AUDR-BROKER-REF = SPACES
              MOVE 'E456' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-CONTAINER-COUNT.
           IF AUDR-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO AUDR-CONTAINER-COUNT
           END-IF
           IF AUDR-CONTAINER-COUNT < ZERO
              MOVE 'E509' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF AUDR-CONTAINER-COUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
           EXIT.

       4000-VALIDATE-DEDUCTIBLE-AMOUNT.
           IF AUDR-DEDUCTIBLE-AMOUNT NOT NUMERIC
              MOVE ZERO TO AUDR-DEDUCTIBLE-AMOUNT
           END-IF
           IF AUDR-DEDUCTIBLE-AMOUNT < ZERO
              MOVE 'E741' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF AUDR-DEDUCTIBLE-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       4000-EXIT.
           EXIT.

       4010-VALIDATE-DEDUCTIBLE-AMOUNT.
           IF AUDR-DEDUCTIBLE-AMOUNT NOT NUMERIC
              MOVE ZERO TO AUDR-DEDUCTIBLE-AMOUNT
           END-IF
           IF AUDR-DEDUCTIBLE-AMOUNT < ZERO
              MOVE 'E948' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF AUDR-DEDUCTIBLE-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4010-EXIT.
           EXIT.

       4020-VALIDATE-AUDIT-NO.
           IF AUDR-AUDIT-NO = SPACES
              MOVE 'E119' TO WS-ERR-CODE
              MOVE 'AUDIT NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4020-EXIT.
           EXIT.

       4030-COMPUTE-RESERVE6.
      * ROUND HALF UP PER FINANCE RULING
           COMPUTE WS-WORK-AMT ROUNDED =
               (AUDR-RATE-PCT * WS-RATE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E569' TO WS-ERR-CODE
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
       4030-EXIT.
           EXIT.

       4040-VALIDATE-NET-AMOUNT.
           IF AUDR-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO AUDR-NET-AMOUNT
           END-IF
           IF AUDR-NET-AMOUNT < ZERO
              MOVE 'E658' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF AUDR-NET-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       4040-EXIT.
           EXIT.

       4050-COMPUTE-LOADING5.
      * APPLY TREATY SHARE TO GROSS
           COMPUTE WS-WORK-AMT ROUNDED =
               (AUDR-RATE-PCT * WS-RATE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E934' TO WS-ERR-CODE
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
       4050-EXIT.
           EXIT.

       4060-VALIDATE-DEDUCTIBLE-AMOUNT.
           IF AUDR-DEDUCTIBLE-AMOUNT NOT NUMERIC
              MOVE ZERO TO AUDR-DEDUCTIBLE-AMOUNT
           END-IF
           IF AUDR-DEDUCTIBLE-AMOUNT < ZERO
              MOVE 'E231' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF AUDR-DEDUCTIBLE-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4060-EXIT.
           EXIT.

       4070-VALIDATE-AUDIT-NO.
           IF AUDR-AUDIT-NO = SPACES
              MOVE 'E978' TO WS-ERR-CODE
              MOVE 'AUDIT NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4070-EXIT.
           EXIT.

       4080-COMPUTE-TAX1.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (AUDR-NET-AMOUNT * 1.0000) / 10000
               ON SIZE ERROR
                  MOVE 'E200' TO WS-ERR-CODE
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
           DISPLAY 'AUDRP3FY SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'AUDRP3FY RECORDS READ    ' WS-READ-CNT
           DISPLAY 'AUDRP3FY RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'AUDRP3FY ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
