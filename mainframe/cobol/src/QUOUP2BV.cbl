      * ==================================================================
      * PROGRAM  : QUOUP2BV
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM REVERSES THE GULF CARGO QUOTE FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2006.07.23  MWC   QN43533  FIX ROUNDING ON SPLIT
      * 2012.02.17  MWC   QN52416  SUPPORT NEW TREATY YEAR
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. QUOUP2BV.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2011-12-08.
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
           COPY QUOC03SQ.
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
           EXEC SQL INCLUDE SQLCA END-EXEC.
       01  HV-RECORD-NO             PIC X(12).
       01  HV-REFERENCE             PIC X(16).
       01  HV-QUOTE-NO                 PIC X(12).
       01  HV-CARGO-REF                PIC X(10).
       01  HV-RATE-PCT                 PIC S9(11)V99 COMP-3.
       01  HV-PORT-OF-LOADING          PIC X(5).
       01  HV-CONTAINER-COUNT          PIC S9(9) COMP.
       01  HV-NET-AMOUNT               PIC S9(11)V99 COMP-3.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT QUOTE_NO, CARGO_REF, RATE_PCT, PORT_OF_LOADING
                FROM QNM.GULF_CARGO_QUOTE
               WHERE STATUS_CODE = 'N'
               ORDER BY QUOTE_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP RECALCULATES THE GULF CARGO QUOTE FOR THE QUARTER-END ACCRUAL
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'QUOUP2BV OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-QUOTE-NO
           PERFORM 2200-VALIDATE-CARGO-REF
           PERFORM 2300-VALIDATE-RATE-PCT
           PERFORM 2400-VALIDATE-PORT-OF-LOADING
           PERFORM 2500-VALIDATE-CONTAINER-COUNT
           PERFORM 2600-VALIDATE-NET-AMOUNT
           PERFORM 2700-VALIDATE-COUNTRY-CODE
           PERFORM 2800-VALIDATE-APPROVED-FLAG
           PERFORM 2900-VALIDATE-CARGO-CLASS
           PERFORM 3000-VALIDATE-VOYAGE-REF
           PERFORM 3100-VALIDATE-REMARKS
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE QUOC03SQ TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-QUOTE-NO.
           IF QUOC-QUOTE-NO = SPACES
              MOVE 'E554' TO WS-ERR-CODE
              MOVE 'QUOTE NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-CARGO-REF.
           IF QUOC-CARGO-REF = SPACES
              MOVE 'E153' TO WS-ERR-CODE
              MOVE 'CARGO REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-RATE-PCT.
           IF QUOC-RATE-PCT NOT NUMERIC
              MOVE ZERO TO QUOC-RATE-PCT
           END-IF
           IF QUOC-RATE-PCT < ZERO
              MOVE 'E749' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF QUOC-RATE-PCT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-PORT-OF-LOADING.
           IF QUOC-PORT-OF-LOADING = SPACES
              MOVE 'E716' TO WS-ERR-CODE
              MOVE 'PORT OF LOADING IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-CONTAINER-COUNT.
           IF QUOC-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO QUOC-CONTAINER-COUNT
           END-IF
           IF QUOC-CONTAINER-COUNT < ZERO
              MOVE 'E447' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF QUOC-CONTAINER-COUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-NET-AMOUNT.
           IF QUOC-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO QUOC-NET-AMOUNT
           END-IF
           IF QUOC-NET-AMOUNT < ZERO
              MOVE 'E844' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF QUOC-NET-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-COUNTRY-CODE.
           IF QUOC-COUNTRY-CODE = SPACES
              MOVE 'E766' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE QUOC-COUNTRY-CODE
              WHEN 'WAR' OR 'GBP' OR 'ABC'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E635' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2700-EXIT.
           EXIT.

       2800-VALIDATE-APPROVED-FLAG.
           IF QUOC-APPROVED-FLAG NOT = 'Y' AND QUOC-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO QUOC-APPROVED-FLAG
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-CARGO-CLASS.
           IF QUOC-CARGO-CLASS = SPACES
              MOVE 'E573' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE QUOC-CARGO-CLASS
              WHEN 'WAR' OR 'AAA' OR 'USD'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E876' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2900-EXIT.
           EXIT.

       3000-VALIDATE-VOYAGE-REF.
           IF QUOC-VOYAGE-REF = SPACES
              MOVE 'E772' TO WS-ERR-CODE
              MOVE 'VOYAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-REMARKS.
           IF QUOC-REMARKS = SPACES
              MOVE 'E228' TO WS-ERR-CODE
              MOVE 'REMARKS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3100-EXIT.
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
           DISPLAY 'QUOUP2BV SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'QUOUP2BV RECORDS READ    ' WS-READ-CNT
           DISPLAY 'QUOUP2BV RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'QUOUP2BV ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
