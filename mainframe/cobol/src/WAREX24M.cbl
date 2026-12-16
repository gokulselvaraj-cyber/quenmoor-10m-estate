      * ==================================================================
      * PROGRAM  : WAREX24M
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM RE-RATES THE NORDIC CARGO WARRANTY FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2000.09.16  RKM   QN95731  SUPPORT NEW TREATY YEAR
      * 2010.02.15  PLN   QN69634  Y2K DATE EXPANSION
      * 2015.12.17  BGE   QN81993  Y2K DATE EXPANSION
      * 2016.02.18  AJS   QN62775  ADD CURRENCY EDIT
      * 2019.10.19  RKM   QN51357  ADD AUDIT TRAIL RECORD
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. WAREX24M.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 1995-10-02.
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
           COPY WARC02AZ.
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
           EXEC SQL INCLUDE SQLCA END-EXEC.
       01  HV-RECORD-NO             PIC X(12).
       01  HV-REFERENCE             PIC X(16).
       01  HV-WARRANTY-NO              PIC X(12).
       01  HV-CARGO-REF                PIC X(12).
       01  HV-UPDATED-TS               PIC X(26).
       01  HV-SETTLEMENT-DATE          PIC 9(8).
       01  HV-PRIORITY                 PIC S9(9) COMP.
       01  HV-LIEN-FLAG                PIC X.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT WARRANTY_NO, CARGO_REF, UPDATED_TS, SETTLEMENT_DATE
                FROM QNM.NORDIC_CARGO_WARRANTY
               WHERE STATUS_CODE = 'N'
               ORDER BY WARRANTY_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP ENRICHES THE NORDIC CARGO WARRANTY SO FINANCE CAN RECONCILE
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'WAREX24M OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-WARRANTY-NO
           PERFORM 2200-VALIDATE-CARGO-REF
           PERFORM 2300-VALIDATE-UPDATED-TS
           PERFORM 2400-VALIDATE-SETTLEMENT-DATE
           PERFORM 2500-VALIDATE-PRIORITY
           PERFORM 2600-VALIDATE-LIEN-FLAG
           PERFORM 2700-VALIDATE-VESSEL-NAME
           PERFORM 2800-VALIDATE-REMARKS
           PERFORM 2900-VALIDATE-CARGO-CLASS
           PERFORM 3000-VALIDATE-APPROVED-FLAG
           PERFORM 3100-VALIDATE-BROKER-REF
           PERFORM 3200-VALIDATE-RESERVE-AMOUNT
           PERFORM 3300-VALIDATE-CURRENCY-CODE
           PERFORM 3400-VALIDATE-CREATED-TS
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE WARC02AZ TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-WARRANTY-NO.
           IF WARC-WARRANTY-NO = SPACES
              MOVE 'E691' TO WS-ERR-CODE
              MOVE 'WARRANTY NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-CARGO-REF.
           IF WARC-CARGO-REF = SPACES
              MOVE 'E258' TO WS-ERR-CODE
              MOVE 'CARGO REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-UPDATED-TS.
           IF WARC-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO WARC-UPDATED-TS
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-SETTLEMENT-DATE.
           MOVE WARC-SETTLEMENT-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E758' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN SETTLEMENT DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-PRIORITY.
           IF WARC-PRIORITY NOT NUMERIC
              MOVE ZERO TO WARC-PRIORITY
           END-IF
           IF WARC-PRIORITY < ZERO
              MOVE 'E848' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WARC-PRIORITY > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-LIEN-FLAG.
           IF WARC-LIEN-FLAG NOT = 'Y' AND WARC-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO WARC-LIEN-FLAG
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-VESSEL-NAME.
           IF WARC-VESSEL-NAME = SPACES
              MOVE 'E463' TO WS-ERR-CODE
              MOVE 'VESSEL NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-REMARKS.
           IF WARC-REMARKS = SPACES
              MOVE 'E958' TO WS-ERR-CODE
              MOVE 'REMARKS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-CARGO-CLASS.
           IF WARC-CARGO-CLASS = SPACES
              MOVE 'E313' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE WARC-CARGO-CLASS
              WHEN 'GBP' OR 'AAA' OR 'NOR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E108' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2900-EXIT.
           EXIT.

       3000-VALIDATE-APPROVED-FLAG.
           IF WARC-APPROVED-FLAG NOT = 'Y' AND WARC-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO WARC-APPROVED-FLAG
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-BROKER-REF.
           IF WARC-BROKER-REF = SPACES
              MOVE 'E290' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-RESERVE-AMOUNT.
           IF WARC-RESERVE-AMOUNT NOT NUMERIC
              MOVE ZERO TO WARC-RESERVE-AMOUNT
           END-IF
           IF WARC-RESERVE-AMOUNT < ZERO
              MOVE 'E594' TO WS-ERR-CODE
              MOVE 'RESERVE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WARC-RESERVE-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-CURRENCY-CODE.
           IF WARC-CURRENCY-CODE = SPACES
              MOVE 'E141' TO WS-ERR-CODE
              MOVE 'CURRENCY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE WARC-CURRENCY-CODE
              WHEN 'AAA' OR 'GBP' OR 'EUR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E564' TO WS-ERR-CODE
                 MOVE 'INVALID CURRENCY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       3300-EXIT.
           EXIT.

       3400-VALIDATE-CREATED-TS.
           IF WARC-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO WARC-CREATED-TS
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
           DISPLAY 'WAREX24M SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'WAREX24M RECORDS READ    ' WS-READ-CNT
           DISPLAY 'WAREX24M RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'WAREX24M ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
