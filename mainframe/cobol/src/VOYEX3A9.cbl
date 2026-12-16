      * ==================================================================
      * PROGRAM  : VOYEX3A9
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM ENRICHES THE GULF1CARGO VOYAGE FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2016.10.21  RKM   QN16195  Y2K DATE EXPANSION
      * 2022.03.11  HLP   QN18118  FIX ROUNDING ON SPLIT
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. VOYEX3A9.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 1997-05-14.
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
           COPY VOYC07SC.
       FD  OUT-FILE
           RECORDING MODE IS F
           BLOCK CONTAINS 0 RECORDS.
       01  OUT-REC                    PIC X(256).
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
       01  HV-VOYAGE-NO                PIC X(12).
       01  HV-CARGO-REF                PIC X(16).
       01  HV-STATUS-CODE              PIC X(3).
       01  HV-BROKER-REF               PIC X(14).
       01  HV-CURRENCY-CODE            PIC X(3).
       01  HV-DEDUCTIBLE-AMOUNT        PIC S9(11)V99 COMP-3.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT VOYAGE_NO, CARGO_REF, STATUS_CODE, BROKER_REF
                FROM QNM.GULF1CARGO_VOYAGE
               WHERE STATUS_CODE = 'N'
               ORDER BY VOYAGE_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP ENRICHES THE GULF1CARGO VOYAGE AFTER THE BROKER AMENDS THE SLIP
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'VOYEX3A9 OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2200-VALIDATE-CARGO-REF
           PERFORM 2300-VALIDATE-STATUS-CODE
           PERFORM 2400-VALIDATE-BROKER-REF
           PERFORM 2500-VALIDATE-CURRENCY-CODE
           PERFORM 2600-VALIDATE-DEDUCTIBLE-AMOUNT
           PERFORM 2700-VALIDATE-SUM-INSURED
           PERFORM 2800-VALIDATE-EXPIRY-DATE
           PERFORM 2900-VALIDATE-CARGO-CLASS
           PERFORM 3000-VALIDATE-SURVEYOR-REF
           PERFORM 3100-VALIDATE-CANCELLED-FLAG
           PERFORM 3200-VALIDATE-COUNTRY-CODE
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE VOYC07SC TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-VOYAGE-NO.
           IF VOYC-VOYAGE-NO = SPACES
              MOVE 'E460' TO WS-ERR-CODE
              MOVE 'VOYAGE NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-CARGO-REF.
           IF VOYC-CARGO-REF = SPACES
              MOVE 'E939' TO WS-ERR-CODE
              MOVE 'CARGO REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-STATUS-CODE.
           IF VOYC-STATUS-CODE = SPACES
              MOVE 'E127' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE VOYC-STATUS-CODE
              WHEN 'ABC' OR 'AAA' OR 'NOR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E714' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2300-EXIT.
           EXIT.

       2400-VALIDATE-BROKER-REF.
           IF VOYC-BROKER-REF = SPACES
              MOVE 'E197' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-CURRENCY-CODE.
           IF VOYC-CURRENCY-CODE = SPACES
              MOVE 'E478' TO WS-ERR-CODE
              MOVE 'CURRENCY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE VOYC-CURRENCY-CODE
              WHEN 'NOR' OR 'XOL' OR 'WAR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E544' TO WS-ERR-CODE
                 MOVE 'INVALID CURRENCY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2500-EXIT.
           EXIT.

       2600-VALIDATE-DEDUCTIBLE-AMOUNT.
           IF VOYC-DEDUCTIBLE-AMOUNT NOT NUMERIC
              MOVE ZERO TO VOYC-DEDUCTIBLE-AMOUNT
           END-IF
           IF VOYC-DEDUCTIBLE-AMOUNT < ZERO
              MOVE 'E904' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF VOYC-DEDUCTIBLE-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-SUM-INSURED.
           IF VOYC-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO VOYC-SUM-INSURED
           END-IF
           IF VOYC-SUM-INSURED < ZERO
              MOVE 'E103' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF VOYC-SUM-INSURED > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-EXPIRY-DATE.
           MOVE VOYC-EXPIRY-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E122' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EXPIRY DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-CARGO-CLASS.
           IF VOYC-CARGO-CLASS = SPACES
              MOVE 'E984' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE VOYC-CARGO-CLASS
              WHEN 'NOR' OR 'AAA' OR 'XOL'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E543' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2900-EXIT.
           EXIT.

       3000-VALIDATE-SURVEYOR-REF.
           IF VOYC-SURVEYOR-REF = SPACES
              MOVE 'E418' TO WS-ERR-CODE
              MOVE 'SURVEYOR REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-CANCELLED-FLAG.
           IF VOYC-CANCELLED-FLAG NOT = 'Y' AND VOYC-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO VOYC-CANCELLED-FLAG
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-COUNTRY-CODE.
           IF VOYC-COUNTRY-CODE = SPACES
              MOVE 'E201' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE VOYC-COUNTRY-CODE
              WHEN 'AAA' OR 'WAR' OR 'TRN'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E902' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       3200-EXIT.
           EXIT.

       4000-VALIDATE-COUNTRY-CODE.
           IF VOYC-COUNTRY-CODE = SPACES
              MOVE 'E694' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE VOYC-COUNTRY-CODE
              WHEN 'TRN' OR 'AAA' OR 'NOR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E683' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       4000-EXIT.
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
           DISPLAY 'VOYEX3A9 SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'VOYEX3A9 RECORDS READ    ' WS-READ-CNT
           DISPLAY 'VOYEX3A9 RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'VOYEX3A9 ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
