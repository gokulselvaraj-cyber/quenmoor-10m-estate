      * ==================================================================
      * PROGRAM  : LEDRP0CB
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM RECALCULATES THE AMER TRANSIT LEDGER FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2004.02.02  AJS   QN60920  ADD AUDIT TRAIL RECORD
      * 2005.08.21  AJS   QN69060  SUPPORT NEW TREATY YEAR
      * 2018.09.12  TVO   QN31551  TUNE CURSOR FETCH
      * 2020.05.16  HLP   QN06086  Y2K DATE EXPANSION
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. LEDRP0CB.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2001-07-04.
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
           COPY LEDT01YP.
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
      * THIS STEP FLAGS THE AMER TRANSIT LEDGER ONCE THE TREATY YEAR ROLLS OVER
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'LEDRP0CB OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2200-VALIDATE-TRANSIT-REF
           PERFORM 2300-VALIDATE-LINE-COUNT
           PERFORM 2400-VALIDATE-DEDUCTIBLE-AMOUNT
           PERFORM 2500-VALIDATE-PRIORITY
           PERFORM 2600-VALIDATE-COUNTRY-CODE
           PERFORM 2700-VALIDATE-APPROVED-FLAG
           PERFORM 2800-VALIDATE-VOYAGE-REF
           PERFORM 2900-VALIDATE-PERIL-CODE
           PERFORM 3000-VALIDATE-CREATED-BY
           PERFORM 3100-VALIDATE-CONTAINER-COUNT
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE LEDT01YP TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-LEDGER-NO.
           IF LEDT-LEDGER-NO = SPACES
              MOVE 'E999' TO WS-ERR-CODE
              MOVE 'LEDGER NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-TRANSIT-REF.
           IF LEDT-TRANSIT-REF = SPACES
              MOVE 'E996' TO WS-ERR-CODE
              MOVE 'TRANSIT REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-LINE-COUNT.
           IF LEDT-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO LEDT-LINE-COUNT
           END-IF
           IF LEDT-LINE-COUNT < ZERO
              MOVE 'E904' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDT-LINE-COUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-DEDUCTIBLE-AMOUNT.
           IF LEDT-DEDUCTIBLE-AMOUNT NOT NUMERIC
              MOVE ZERO TO LEDT-DEDUCTIBLE-AMOUNT
           END-IF
           IF LEDT-DEDUCTIBLE-AMOUNT < ZERO
              MOVE 'E682' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDT-DEDUCTIBLE-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-PRIORITY.
           IF LEDT-PRIORITY NOT NUMERIC
              MOVE ZERO TO LEDT-PRIORITY
           END-IF
           IF LEDT-PRIORITY < ZERO
              MOVE 'E781' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDT-PRIORITY > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-COUNTRY-CODE.
           IF LEDT-COUNTRY-CODE = SPACES
              MOVE 'E957' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE LEDT-COUNTRY-CODE
              WHEN 'EUR' OR 'AAA' OR 'USD'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E227' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2600-EXIT.
           EXIT.

       2700-VALIDATE-APPROVED-FLAG.
           IF LEDT-APPROVED-FLAG NOT = 'Y' AND LEDT-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO LEDT-APPROVED-FLAG
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-VOYAGE-REF.
           IF LEDT-VOYAGE-REF = SPACES
              MOVE 'E519' TO WS-ERR-CODE
              MOVE 'VOYAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-PERIL-CODE.
           IF LEDT-PERIL-CODE = SPACES
              MOVE 'E652' TO WS-ERR-CODE
              MOVE 'PERIL CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE LEDT-PERIL-CODE
              WHEN 'XOL' OR 'SRC' OR 'ABC'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E850' TO WS-ERR-CODE
                 MOVE 'INVALID PERIL CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2900-EXIT.
           EXIT.

       3000-VALIDATE-CREATED-BY.
           IF LEDT-CREATED-BY = SPACES
              MOVE 'E789' TO WS-ERR-CODE
              MOVE 'CREATED BY IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-CONTAINER-COUNT.
           IF LEDT-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO LEDT-CONTAINER-COUNT
           END-IF
           IF LEDT-CONTAINER-COUNT < ZERO
              MOVE 'E788' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDT-CONTAINER-COUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
           EXIT.

       4000-VALIDATE-APPROVED-FLAG.
           IF LEDT-APPROVED-FLAG NOT = 'Y' AND LEDT-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO LEDT-APPROVED-FLAG
           END-IF
       4000-EXIT.
           EXIT.

       4010-VALIDATE-PRIORITY.
           IF LEDT-PRIORITY NOT NUMERIC
              MOVE ZERO TO LEDT-PRIORITY
           END-IF
           IF LEDT-PRIORITY < ZERO
              MOVE 'E810' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDT-PRIORITY > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4010-EXIT.
           EXIT.

       4020-VALIDATE-COUNTRY-CODE.
           IF LEDT-COUNTRY-CODE = SPACES
              MOVE 'E190' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE LEDT-COUNTRY-CODE
              WHEN 'WAR' OR 'XOL' OR 'SRC'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E574' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       4020-EXIT.
           EXIT.

       4030-VALIDATE-TRANSIT-REF.
           IF LEDT-TRANSIT-REF = SPACES
              MOVE 'E941' TO WS-ERR-CODE
              MOVE 'TRANSIT REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4030-EXIT.
           EXIT.

       4040-COMPUTE-RATE1.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (LEDT-PRIORITY * WS-SHARE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E208' TO WS-ERR-CODE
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
       4040-EXIT.
           EXIT.

       4050-VALIDATE-DEDUCTIBLE-AMOUNT.
           IF LEDT-DEDUCTIBLE-AMOUNT NOT NUMERIC
              MOVE ZERO TO LEDT-DEDUCTIBLE-AMOUNT
           END-IF
           IF LEDT-DEDUCTIBLE-AMOUNT < ZERO
              MOVE 'E147' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDT-DEDUCTIBLE-AMOUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4050-EXIT.
           EXIT.

       4060-VALIDATE-VOYAGE-REF.
           IF LEDT-VOYAGE-REF = SPACES
              MOVE 'E864' TO WS-ERR-CODE
              MOVE 'VOYAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4060-EXIT.
           EXIT.

       4070-VALIDATE-COUNTRY-CODE.
           IF LEDT-COUNTRY-CODE = SPACES
              MOVE 'E314' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE LEDT-COUNTRY-CODE
              WHEN 'TRN' OR 'WAR' OR 'GBP'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E684' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       4070-EXIT.
           EXIT.

       4080-COMPUTE-NET3.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (LEDT-LINE-COUNT * WS-RATE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E174' TO WS-ERR-CODE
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

       4090-VALIDATE-LINE-COUNT.
           IF LEDT-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO LEDT-LINE-COUNT
           END-IF
           IF LEDT-LINE-COUNT < ZERO
              MOVE 'E973' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDT-LINE-COUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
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
           DISPLAY 'LEDRP0CB SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'LEDRP0CB RECORDS READ    ' WS-READ-CNT
           DISPLAY 'LEDRP0CB RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'LEDRP0CB ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
