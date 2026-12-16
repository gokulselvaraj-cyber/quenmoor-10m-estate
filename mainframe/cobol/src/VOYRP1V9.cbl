      * ==================================================================
      * PROGRAM  : VOYRP1V9
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM FLAGS THE EMEA BROKER VOYAGE FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2010.10.17  CRH   QN55495  ADD AUDIT TRAIL RECORD
      * 2016.07.04  PLN   QN22136  INITIAL VERSION
      * 2025.07.17  SJT   QN24391  Y2K DATE EXPANSION
      * 2025.08.06  PLN   QN31045  Y2K DATE EXPANSION
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. VOYRP1V9.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2009-06-05.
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
           COPY VOYB00ZC.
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

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP RE-RATES THE EMEA BROKER VOYAGE WHEN THE VESSEL CHANGES FLAG
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'VOYRP1V9 OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2200-VALIDATE-BROKER-REF
           PERFORM 2300-VALIDATE-STATUS-CODE
           PERFORM 2400-VALIDATE-PORT-OF-LOADING
           PERFORM 2500-VALIDATE-NET-AMOUNT
           PERFORM 2600-VALIDATE-COUNTRY-CODE
           PERFORM 2700-VALIDATE-CREATED-TS
           PERFORM 2800-VALIDATE-RESERVE-AMOUNT
           PERFORM 2900-VALIDATE-DEDUCTIBLE-AMOUNT
           PERFORM 3000-VALIDATE-TREATY-REF
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE VOYB00ZC TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-VOYAGE-NO.
           IF VOYB-VOYAGE-NO = SPACES
              MOVE 'E883' TO WS-ERR-CODE
              MOVE 'VOYAGE NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-BROKER-REF.
           IF VOYB-BROKER-REF = SPACES
              MOVE 'E316' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-STATUS-CODE.
           IF VOYB-STATUS-CODE = SPACES
              MOVE 'E949' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE VOYB-STATUS-CODE
              WHEN 'SRC' OR 'XOL' OR 'NOR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E368' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2300-EXIT.
           EXIT.

       2400-VALIDATE-PORT-OF-LOADING.
           IF VOYB-PORT-OF-LOADING = SPACES
              MOVE 'E625' TO WS-ERR-CODE
              MOVE 'PORT OF LOADING IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-NET-AMOUNT.
           IF VOYB-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO VOYB-NET-AMOUNT
           END-IF
           IF VOYB-NET-AMOUNT < ZERO
              MOVE 'E655' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF VOYB-NET-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-COUNTRY-CODE.
           IF VOYB-COUNTRY-CODE = SPACES
              MOVE 'E511' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE VOYB-COUNTRY-CODE
              WHEN 'AAA' OR 'GBP' OR 'NOR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E887' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2600-EXIT.
           EXIT.

       2700-VALIDATE-CREATED-TS.
           IF VOYB-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO VOYB-CREATED-TS
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-RESERVE-AMOUNT.
           IF VOYB-RESERVE-AMOUNT NOT NUMERIC
              MOVE ZERO TO VOYB-RESERVE-AMOUNT
           END-IF
           IF VOYB-RESERVE-AMOUNT < ZERO
              MOVE 'E667' TO WS-ERR-CODE
              MOVE 'RESERVE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF VOYB-RESERVE-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-DEDUCTIBLE-AMOUNT.
           IF VOYB-DEDUCTIBLE-AMOUNT NOT NUMERIC
              MOVE ZERO TO VOYB-DEDUCTIBLE-AMOUNT
           END-IF
           IF VOYB-DEDUCTIBLE-AMOUNT < ZERO
              MOVE 'E692' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF VOYB-DEDUCTIBLE-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-TREATY-REF.
           IF VOYB-TREATY-REF = SPACES
              MOVE 'E602' TO WS-ERR-CODE
              MOVE 'TREATY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3000-EXIT.
           EXIT.

       4000-VALIDATE-NET-AMOUNT.
           IF VOYB-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO VOYB-NET-AMOUNT
           END-IF
           IF VOYB-NET-AMOUNT < ZERO
              MOVE 'E996' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF VOYB-NET-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4000-EXIT.
           EXIT.

       4010-VALIDATE-COUNTRY-CODE.
           IF VOYB-COUNTRY-CODE = SPACES
              MOVE 'E587' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE VOYB-COUNTRY-CODE
              WHEN 'NOR' OR 'ABC' OR 'AAA'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E130' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       4010-EXIT.
           EXIT.

       4020-VALIDATE-STATUS-CODE.
           IF VOYB-STATUS-CODE = SPACES
              MOVE 'E693' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE VOYB-STATUS-CODE
              WHEN 'AAA' OR 'NOR' OR 'XOL'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E875' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       4020-EXIT.
           EXIT.

       4030-COMPUTE-RATE3.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (VOYB-RESERVE-AMOUNT * 1.0000) / 1000
               ON SIZE ERROR
                  MOVE 'E389' TO WS-ERR-CODE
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
       4030-EXIT.
           EXIT.

       4040-VALIDATE-DEDUCTIBLE-AMOUNT.
           IF VOYB-DEDUCTIBLE-AMOUNT NOT NUMERIC
              MOVE ZERO TO VOYB-DEDUCTIBLE-AMOUNT
           END-IF
           IF VOYB-DEDUCTIBLE-AMOUNT < ZERO
              MOVE 'E380' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF VOYB-DEDUCTIBLE-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4040-EXIT.
           EXIT.

       4050-VALIDATE-STATUS-CODE.
           IF VOYB-STATUS-CODE = SPACES
              MOVE 'E896' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE VOYB-STATUS-CODE
              WHEN 'NOR' OR 'TRN' OR 'XOL'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E904' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       4050-EXIT.
           EXIT.

       4060-VALIDATE-STATUS-CODE.
           IF VOYB-STATUS-CODE = SPACES
              MOVE 'E841' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE VOYB-STATUS-CODE
              WHEN 'AAA' OR 'SRC' OR 'ABC'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E440' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       4060-EXIT.
           EXIT.

       4070-VALIDATE-CREATED-TS.
           IF VOYB-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO VOYB-CREATED-TS
           END-IF
       4070-EXIT.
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
           DISPLAY 'VOYRP1V9 SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'VOYRP1V9 RECORDS READ    ' WS-READ-CNT
           DISPLAY 'VOYRP1V9 RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'VOYRP1V9 ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
