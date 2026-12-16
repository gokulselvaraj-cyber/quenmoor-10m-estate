      * ==================================================================
      * PROGRAM  : HOLEX1ED
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM SCREENS THE NORDIC1CARGO HOLD FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2002.10.13  RKM   QN34375  INITIAL VERSION
      * 2012.12.01  PLN   QN52734  REMOVE OBSOLETE BRANCH
      * 2019.07.24  DNA   QN88196  INITIAL VERSION
      * 2023.04.13  HLP   QN76568  FIX ROUNDING ON SPLIT
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. HOLEX1ED.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2001-06-13.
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
           COPY HOLC06QN.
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
       01  HV-HOLD-NO                  PIC X(12).
       01  HV-CARGO-REF                PIC X(12).
       01  HV-PERIL-CODE               PIC X(4).
       01  HV-STATUS-CODE              PIC X(3).
       01  HV-QUANTITY                 PIC S9(9) COMP.
       01  HV-INSURED-NAME             PIC X(60).
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT HOLD_NO, CARGO_REF, PERIL_CODE, STATUS_CODE
                FROM QNM.NORDIC1CARGO_HOLD
               WHERE STATUS_CODE = 'N'
               ORDER BY HOLD_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP POSTS THE NORDIC1CARGO HOLD FOR THE MONTHLY BORDEREAU
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'HOLEX1ED OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-HOLD-NO
           PERFORM 2200-VALIDATE-CARGO-REF
           PERFORM 2300-VALIDATE-PERIL-CODE
           PERFORM 2400-VALIDATE-STATUS-CODE
           PERFORM 2500-VALIDATE-QUANTITY
           PERFORM 2600-VALIDATE-INSURED-NAME
           PERFORM 2700-VALIDATE-CURRENCY-CODE
           PERFORM 2800-VALIDATE-BROKER-REF
           PERFORM 2900-VALIDATE-RESERVE-AMOUNT
           PERFORM 3000-VALIDATE-CANCELLED-FLAG
           PERFORM 3100-VALIDATE-NET-AMOUNT
           PERFORM 3200-VALIDATE-UPDATED-TS
           PERFORM 3300-VALIDATE-PRIORITY
           PERFORM 3400-VALIDATE-EXPIRY-DATE
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE HOLC06QN TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-HOLD-NO.
           IF HOLC-HOLD-NO = SPACES
              MOVE 'E886' TO WS-ERR-CODE
              MOVE 'HOLD NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-CARGO-REF.
           IF HOLC-CARGO-REF = SPACES
              MOVE 'E668' TO WS-ERR-CODE
              MOVE 'CARGO REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-PERIL-CODE.
           IF HOLC-PERIL-CODE = SPACES
              MOVE 'E194' TO WS-ERR-CODE
              MOVE 'PERIL CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE HOLC-PERIL-CODE
              WHEN 'EUR' OR 'GBP' OR 'USD'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E890' TO WS-ERR-CODE
                 MOVE 'INVALID PERIL CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2300-EXIT.
           EXIT.

       2400-VALIDATE-STATUS-CODE.
           IF HOLC-STATUS-CODE = SPACES
              MOVE 'E729' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE HOLC-STATUS-CODE
              WHEN 'TRN' OR 'EUR' OR 'SRC'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E695' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2400-EXIT.
           EXIT.

       2500-VALIDATE-QUANTITY.
           IF HOLC-QUANTITY NOT NUMERIC
              MOVE ZERO TO HOLC-QUANTITY
           END-IF
           IF HOLC-QUANTITY < ZERO
              MOVE 'E423' TO WS-ERR-CODE
              MOVE 'QUANTITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF HOLC-QUANTITY > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-INSURED-NAME.
           IF HOLC-INSURED-NAME = SPACES
              MOVE 'E439' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-CURRENCY-CODE.
           IF HOLC-CURRENCY-CODE = SPACES
              MOVE 'E906' TO WS-ERR-CODE
              MOVE 'CURRENCY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE HOLC-CURRENCY-CODE
              WHEN 'USD' OR 'NOR' OR 'TRN'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E903' TO WS-ERR-CODE
                 MOVE 'INVALID CURRENCY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2700-EXIT.
           EXIT.

       2800-VALIDATE-BROKER-REF.
           IF HOLC-BROKER-REF = SPACES
              MOVE 'E265' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-RESERVE-AMOUNT.
           IF HOLC-RESERVE-AMOUNT NOT NUMERIC
              MOVE ZERO TO HOLC-RESERVE-AMOUNT
           END-IF
           IF HOLC-RESERVE-AMOUNT < ZERO
              MOVE 'E233' TO WS-ERR-CODE
              MOVE 'RESERVE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF HOLC-RESERVE-AMOUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-CANCELLED-FLAG.
           IF HOLC-CANCELLED-FLAG NOT = 'Y' AND HOLC-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO HOLC-CANCELLED-FLAG
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-NET-AMOUNT.
           IF HOLC-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO HOLC-NET-AMOUNT
           END-IF
           IF HOLC-NET-AMOUNT < ZERO
              MOVE 'E810' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF HOLC-NET-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-UPDATED-TS.
           IF HOLC-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO HOLC-UPDATED-TS
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-PRIORITY.
           IF HOLC-PRIORITY NOT NUMERIC
              MOVE ZERO TO HOLC-PRIORITY
           END-IF
           IF HOLC-PRIORITY < ZERO
              MOVE 'E526' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF HOLC-PRIORITY > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3300-EXIT.
           EXIT.

       3400-VALIDATE-EXPIRY-DATE.
           MOVE HOLC-EXPIRY-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E693' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EXPIRY DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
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
           DISPLAY 'HOLEX1ED SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'HOLEX1ED RECORDS READ    ' WS-READ-CNT
           DISPLAY 'HOLEX1ED RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'HOLEX1ED ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
