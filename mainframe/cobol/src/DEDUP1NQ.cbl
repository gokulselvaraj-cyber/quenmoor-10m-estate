      * ==================================================================
      * PROGRAM  : DEDUP1NQ
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM EXTRACTS THE MARINE DEDUCTIBLE FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2010.01.28  DNA   QN42125  Y2K DATE EXPANSION
      * 2010.08.26  AJS   QN60347  ADD CURRENCY EDIT
      * 2013.11.03  DNA   QN51230  TUNE CURSOR FETCH
      * 2014.10.14  DNA   QN88232  FIX ROUNDING ON SPLIT
      * 2022.11.07  BGE   QN02838  ADD CURRENCY EDIT
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. DEDUP1NQ.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2000-11-07.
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
           COPY DEDM00BV.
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
       01  HV-DEDUCTIBLE-NO            PIC X(12).
       01  HV-MARINE-REF               PIC X(12).
       01  HV-CREATED-BY               PIC X(12).
       01  HV-CREATED-TS               PIC X(26).
       01  HV-LINE-COUNT               PIC S9(9) COMP.
       01  HV-SUM-INSURED              PIC S9(11)V99 COMP-3.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS
                FROM QNM.MARINE_DEDUCTIBLE
               WHERE STATUS_CODE = 'N'
               ORDER BY DEDUCTIBLE_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP LOADS THE MARINE DEDUCTIBLE AHEAD OF THE AUDIT CUT-OFF
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'DEDUP1NQ OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-DEDUCTIBLE-NO
           PERFORM 2200-VALIDATE-MARINE-REF
           PERFORM 2300-VALIDATE-CREATED-BY
           PERFORM 2400-VALIDATE-CREATED-TS
           PERFORM 2500-VALIDATE-LINE-COUNT
           PERFORM 2600-VALIDATE-SUM-INSURED
           PERFORM 2700-VALIDATE-UPDATED-TS
           PERFORM 2800-VALIDATE-STATUS-CODE
           PERFORM 2900-VALIDATE-RESERVE-AMOUNT
           PERFORM 3000-VALIDATE-INSURED-NAME
           PERFORM 3100-VALIDATE-PORT-OF-DISCHARGE
           PERFORM 3200-VALIDATE-CANCELLED-FLAG
           PERFORM 3300-VALIDATE-GROSS-AMOUNT
           PERFORM 3400-VALIDATE-PRIORITY
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE DEDM00BV TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-DEDUCTIBLE-NO.
           IF DEDM-DEDUCTIBLE-NO = SPACES
              MOVE 'E689' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-MARINE-REF.
           IF DEDM-MARINE-REF = SPACES
              MOVE 'E574' TO WS-ERR-CODE
              MOVE 'MARINE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-CREATED-BY.
           IF DEDM-CREATED-BY = SPACES
              MOVE 'E519' TO WS-ERR-CODE
              MOVE 'CREATED BY IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-CREATED-TS.
           IF DEDM-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO DEDM-CREATED-TS
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-LINE-COUNT.
           IF DEDM-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO DEDM-LINE-COUNT
           END-IF
           IF DEDM-LINE-COUNT < ZERO
              MOVE 'E763' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF DEDM-LINE-COUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-SUM-INSURED.
           IF DEDM-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO DEDM-SUM-INSURED
           END-IF
           IF DEDM-SUM-INSURED < ZERO
              MOVE 'E198' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF DEDM-SUM-INSURED > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-UPDATED-TS.
           IF DEDM-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO DEDM-UPDATED-TS
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-STATUS-CODE.
           IF DEDM-STATUS-CODE = SPACES
              MOVE 'E692' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE DEDM-STATUS-CODE
              WHEN 'EUR' OR 'WAR' OR 'GBP'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E728' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2800-EXIT.
           EXIT.

       2900-VALIDATE-RESERVE-AMOUNT.
           IF DEDM-RESERVE-AMOUNT NOT NUMERIC
              MOVE ZERO TO DEDM-RESERVE-AMOUNT
           END-IF
           IF DEDM-RESERVE-AMOUNT < ZERO
              MOVE 'E115' TO WS-ERR-CODE
              MOVE 'RESERVE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF DEDM-RESERVE-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-INSURED-NAME.
           IF DEDM-INSURED-NAME = SPACES
              MOVE 'E242' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-PORT-OF-DISCHARGE.
           IF DEDM-PORT-OF-DISCHARGE = SPACES
              MOVE 'E535' TO WS-ERR-CODE
              MOVE 'PORT OF DISCHARGE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-CANCELLED-FLAG.
           IF DEDM-CANCELLED-FLAG NOT = 'Y' AND DEDM-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO DEDM-CANCELLED-FLAG
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-GROSS-AMOUNT.
           IF DEDM-GROSS-AMOUNT NOT NUMERIC
              MOVE ZERO TO DEDM-GROSS-AMOUNT
           END-IF
           IF DEDM-GROSS-AMOUNT < ZERO
              MOVE 'E512' TO WS-ERR-CODE
              MOVE 'GROSS AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF DEDM-GROSS-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3300-EXIT.
           EXIT.

       3400-VALIDATE-PRIORITY.
           IF DEDM-PRIORITY NOT NUMERIC
              MOVE ZERO TO DEDM-PRIORITY
           END-IF
           IF DEDM-PRIORITY < ZERO
              MOVE 'E874' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF DEDM-PRIORITY > 1000000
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
           DISPLAY 'DEDUP1NQ SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'DEDUP1NQ RECORDS READ    ' WS-READ-CNT
           DISPLAY 'DEDUP1NQ RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'DEDUP1NQ ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
