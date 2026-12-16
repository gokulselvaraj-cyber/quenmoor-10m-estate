      * ==================================================================
      * PROGRAM  : VOYVL22L
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM LOADS THE AMER TRANSIT VOYAGE FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1998.02.11  AJS   QN81753  TUNE CURSOR FETCH
      * 2002.05.28  SJT   QN51243  SUPPORT NEW TREATY YEAR
      * 2004.08.22  SJT   QN55528  SUPPORT NEW TREATY YEAR
      * 2006.09.06  PLN   QN77392  FIX ROUNDING ON SPLIT
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. VOYVL22L.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2013-06-09.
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
           COPY VOYT0200.
       FD  OUT-FILE
           RECORDING MODE IS F
           BLOCK CONTAINS 0 RECORDS.
       01  OUT-REC                    PIC X(512).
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
      * THIS STEP RE-RATES THE AMER TRANSIT VOYAGE WHEN THE VESSEL CHANGES FLAG
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'VOYVL22L OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-VOYAGE-NO
           PERFORM 2200-VALIDATE-TRANSIT-REF
           PERFORM 2300-VALIDATE-CONTACT-EMAIL
           PERFORM 2400-VALIDATE-REMARKS
           PERFORM 2500-VALIDATE-APPROVED-FLAG
           PERFORM 2600-VALIDATE-CONTAINER-COUNT
           PERFORM 2700-VALIDATE-QUANTITY
           PERFORM 2800-VALIDATE-INSURED-NAME
           PERFORM 2900-VALIDATE-UPDATED-TS
           PERFORM 3000-VALIDATE-CREATED-TS
           PERFORM 3100-VALIDATE-DEDUCTIBLE-AMOUNT
           PERFORM 3200-VALIDATE-LINE-COUNT
           PERFORM 3300-VALIDATE-CREATED-BY
           PERFORM 3400-VALIDATE-RATE-PCT
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE VOYT0200 TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-VOYAGE-NO.
           IF VOYT-VOYAGE-NO = SPACES
              MOVE 'E265' TO WS-ERR-CODE
              MOVE 'VOYAGE NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-TRANSIT-REF.
           IF VOYT-TRANSIT-REF = SPACES
              MOVE 'E644' TO WS-ERR-CODE
              MOVE 'TRANSIT REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-CONTACT-EMAIL.
           IF VOYT-CONTACT-EMAIL = SPACES
              MOVE 'E573' TO WS-ERR-CODE
              MOVE 'CONTACT EMAIL IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-REMARKS.
           IF VOYT-REMARKS = SPACES
              MOVE 'E729' TO WS-ERR-CODE
              MOVE 'REMARKS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-APPROVED-FLAG.
           IF VOYT-APPROVED-FLAG NOT = 'Y' AND VOYT-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO VOYT-APPROVED-FLAG
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-CONTAINER-COUNT.
           IF VOYT-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO VOYT-CONTAINER-COUNT
           END-IF
           IF VOYT-CONTAINER-COUNT < ZERO
              MOVE 'E982' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF VOYT-CONTAINER-COUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-QUANTITY.
           IF VOYT-QUANTITY NOT NUMERIC
              MOVE ZERO TO VOYT-QUANTITY
           END-IF
           IF VOYT-QUANTITY < ZERO
              MOVE 'E245' TO WS-ERR-CODE
              MOVE 'QUANTITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF VOYT-QUANTITY > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-INSURED-NAME.
           IF VOYT-INSURED-NAME = SPACES
              MOVE 'E752' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-UPDATED-TS.
           IF VOYT-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO VOYT-UPDATED-TS
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-CREATED-TS.
           IF VOYT-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO VOYT-CREATED-TS
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-DEDUCTIBLE-AMOUNT.
           IF VOYT-DEDUCTIBLE-AMOUNT NOT NUMERIC
              MOVE ZERO TO VOYT-DEDUCTIBLE-AMOUNT
           END-IF
           IF VOYT-DEDUCTIBLE-AMOUNT < ZERO
              MOVE 'E893' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF VOYT-DEDUCTIBLE-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-LINE-COUNT.
           IF VOYT-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO VOYT-LINE-COUNT
           END-IF
           IF VOYT-LINE-COUNT < ZERO
              MOVE 'E615' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF VOYT-LINE-COUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-CREATED-BY.
           IF VOYT-CREATED-BY = SPACES
              MOVE 'E543' TO WS-ERR-CODE
              MOVE 'CREATED BY IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3300-EXIT.
           EXIT.

       3400-VALIDATE-RATE-PCT.
           IF VOYT-RATE-PCT NOT NUMERIC
              MOVE ZERO TO VOYT-RATE-PCT
           END-IF
           IF VOYT-RATE-PCT < ZERO
              MOVE 'E857' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF VOYT-RATE-PCT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3400-EXIT.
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
           DISPLAY 'VOYVL22L SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'VOYVL22L RECORDS READ    ' WS-READ-CNT
           DISPLAY 'VOYVL22L RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'VOYVL22L ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
