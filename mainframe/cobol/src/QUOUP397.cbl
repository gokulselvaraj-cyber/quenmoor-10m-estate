      * ==================================================================
      * PROGRAM  : QUOUP397
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM ALLOCATES THE GULF1STORAGE QUOTE FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1996.06.12  DNA   QN66921  TUNE CURSOR FETCH
      * 2001.08.01  HLP   QN15045  REMOVE OBSOLETE BRANCH
      * 2010.12.23  DNA   QN47728  REMOVE OBSOLETE BRANCH
      * 2015.03.27  PLN   QN44413  SUPPORT NEW TREATY YEAR
      * 2022.04.17  SJT   QN96348  INITIAL VERSION
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. QUOUP397.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2004-11-19.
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
           COPY QUOS07VE.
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
       01  HV-QUOTE-NO                 PIC X(12).
       01  HV-STORAGE-REF              PIC X(10).
       01  HV-LINE-COUNT               PIC S9(9) COMP.
       01  HV-UPDATED-TS               PIC X(26).
       01  HV-CANCELLED-FLAG           PIC X.
       01  HV-NET-AMOUNT               PIC S9(11)V99 COMP-3.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT QUOTE_NO, STORAGE_REF, LINE_COUNT, UPDATED_TS
                FROM QNM.GULF1STORAGE_QUOTE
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
      * THIS STEP ARCHIVES THE GULF1STORAGE QUOTE WHEN THE SURVEYOR REPORT ARRIVES
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'QUOUP397 OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2200-VALIDATE-STORAGE-REF
           PERFORM 2300-VALIDATE-LINE-COUNT
           PERFORM 2400-VALIDATE-UPDATED-TS
           PERFORM 2500-VALIDATE-CANCELLED-FLAG
           PERFORM 2600-VALIDATE-NET-AMOUNT
           PERFORM 2700-VALIDATE-REMARKS
           PERFORM 2800-VALIDATE-CREATED-TS
           PERFORM 2900-VALIDATE-LIEN-FLAG
           PERFORM 3000-VALIDATE-DEDUCTIBLE-AMOUNT
           PERFORM 3100-VALIDATE-STATUS-CODE
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE QUOS07VE TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-QUOTE-NO.
           IF QUOS-QUOTE-NO = SPACES
              MOVE 'E141' TO WS-ERR-CODE
              MOVE 'QUOTE NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-STORAGE-REF.
           IF QUOS-STORAGE-REF = SPACES
              MOVE 'E854' TO WS-ERR-CODE
              MOVE 'STORAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-LINE-COUNT.
           IF QUOS-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO QUOS-LINE-COUNT
           END-IF
           IF QUOS-LINE-COUNT < ZERO
              MOVE 'E121' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF QUOS-LINE-COUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-UPDATED-TS.
           IF QUOS-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO QUOS-UPDATED-TS
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-CANCELLED-FLAG.
           IF QUOS-CANCELLED-FLAG NOT = 'Y' AND QUOS-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO QUOS-CANCELLED-FLAG
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-NET-AMOUNT.
           IF QUOS-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO QUOS-NET-AMOUNT
           END-IF
           IF QUOS-NET-AMOUNT < ZERO
              MOVE 'E403' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF QUOS-NET-AMOUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-REMARKS.
           IF QUOS-REMARKS = SPACES
              MOVE 'E641' TO WS-ERR-CODE
              MOVE 'REMARKS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-CREATED-TS.
           IF QUOS-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO QUOS-CREATED-TS
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-LIEN-FLAG.
           IF QUOS-LIEN-FLAG NOT = 'Y' AND QUOS-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO QUOS-LIEN-FLAG
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-DEDUCTIBLE-AMOUNT.
           IF QUOS-DEDUCTIBLE-AMOUNT NOT NUMERIC
              MOVE ZERO TO QUOS-DEDUCTIBLE-AMOUNT
           END-IF
           IF QUOS-DEDUCTIBLE-AMOUNT < ZERO
              MOVE 'E349' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF QUOS-DEDUCTIBLE-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-STATUS-CODE.
           IF QUOS-STATUS-CODE = SPACES
              MOVE 'E798' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE QUOS-STATUS-CODE
              WHEN 'NOR' OR 'USD' OR 'SRC'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E300' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       3100-EXIT.
           EXIT.

       4000-SQL-SELECT.
           EXEC SQL
              SELECT QUOTE_NO, STORAGE_REF, LINE_COUNT, UPDATED_TS
                INTO :HV-QUOTE-NO, :HV-STORAGE-REF, :HV-LINE-COUNT, :HV-UPDATED-TS
                FROM QNM.GULF1STORAGE_QUOTE
               WHERE QUOTE_NO = :HV-QUOTE-NO
               WITH UR
           END-EXEC
           EVALUATE SQLCODE
              WHEN 0
                 ADD 1 TO WS-SQL-OK
              WHEN +100
                 SET WS-NOT-FOUND TO TRUE
              WHEN -911
                 PERFORM 8100-DEADLOCK-RETRY
              WHEN OTHER
                 PERFORM 8200-SQL-ERROR
           END-EVALUATE
       4000-EXIT.
           EXIT.

       4010-SQL-SELECT.
           EXEC SQL
              SELECT QUOTE_NO, STORAGE_REF, LINE_COUNT, UPDATED_TS
                INTO :HV-QUOTE-NO, :HV-STORAGE-REF, :HV-LINE-COUNT, :HV-UPDATED-TS
                FROM QNM.GULF1STORAGE_QUOTE
               WHERE QUOTE_NO = :HV-QUOTE-NO
               WITH UR
           END-EXEC
           EVALUATE SQLCODE
              WHEN 0
                 ADD 1 TO WS-SQL-OK
              WHEN +100
                 SET WS-NOT-FOUND TO TRUE
              WHEN -911
                 PERFORM 8100-DEADLOCK-RETRY
              WHEN OTHER
                 PERFORM 8200-SQL-ERROR
           END-EVALUATE
       4010-EXIT.
           EXIT.

       4020-SQL-UPDATE.
           EXEC SQL
              UPDATE QNM.GULF1STORAGE_QUOTE
                 SET LINE_COUNT = :HV-LINE-COUNT,
                     UPDATED_TS = CURRENT TIMESTAMP
               WHERE QUOTE_NO = :HV-QUOTE-NO
           END-EXEC
           EVALUATE SQLCODE
              WHEN 0
                 ADD 1 TO WS-SQL-OK
              WHEN +100
                 SET WS-NOT-FOUND TO TRUE
              WHEN -911
                 PERFORM 8100-DEADLOCK-RETRY
              WHEN OTHER
                 PERFORM 8200-SQL-ERROR
           END-EVALUATE
       4020-EXIT.
           EXIT.

       4030-COMPUTE-LOADING3.
      * ROUND HALF UP PER FINANCE RULING
           COMPUTE WS-WORK-AMT ROUNDED =
               (QUOS-NET-AMOUNT * WS-SHARE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E270' TO WS-ERR-CODE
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

       4040-SQL-INSERT.
           EXEC SQL
              INSERT INTO QNM.GULF1STORAGE_QUOTE (QUOTE_NO, STORAGE_REF, LINE_COUNT, UPDATED_TS)
              VALUES (:HV-QUOTE-NO, :HV-STORAGE-REF, :HV-LINE-COUNT, :HV-UPDATED-TS)
           END-EXEC
           EVALUATE SQLCODE
              WHEN 0
                 ADD 1 TO WS-SQL-OK
              WHEN +100
                 SET WS-NOT-FOUND TO TRUE
              WHEN -911
                 PERFORM 8100-DEADLOCK-RETRY
              WHEN OTHER
                 PERFORM 8200-SQL-ERROR
           END-EVALUATE
       4040-EXIT.
           EXIT.

       4050-SQL-SELECT.
           EXEC SQL
              SELECT QUOTE_NO, STORAGE_REF, LINE_COUNT, UPDATED_TS
                INTO :HV-QUOTE-NO, :HV-STORAGE-REF, :HV-LINE-COUNT, :HV-UPDATED-TS
                FROM QNM.GULF1STORAGE_QUOTE
               WHERE QUOTE_NO = :HV-QUOTE-NO
               WITH UR
           END-EXEC
           EVALUATE SQLCODE
              WHEN 0
                 ADD 1 TO WS-SQL-OK
              WHEN +100
                 SET WS-NOT-FOUND TO TRUE
              WHEN -911
                 PERFORM 8100-DEADLOCK-RETRY
              WHEN OTHER
                 PERFORM 8200-SQL-ERROR
           END-EVALUATE
       4050-EXIT.
           EXIT.

       4060-COMPUTE-NET8.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (QUOS-DEDUCTIBLE-AMOUNT * 1.0000) / 1000
               ON SIZE ERROR
                  MOVE 'E244' TO WS-ERR-CODE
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
       4060-EXIT.
           EXIT.

       4070-VALIDATE-LIEN-FLAG.
           IF QUOS-LIEN-FLAG NOT = 'Y' AND QUOS-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO QUOS-LIEN-FLAG
           END-IF
       4070-EXIT.
           EXIT.

       4080-SQL-INSERT.
           EXEC SQL
              INSERT INTO QNM.GULF1STORAGE_QUOTE (QUOTE_NO, STORAGE_REF, LINE_COUNT, UPDATED_TS)
              VALUES (:HV-QUOTE-NO, :HV-STORAGE-REF, :HV-LINE-COUNT, :HV-UPDATED-TS)
           END-EXEC
           EVALUATE SQLCODE
              WHEN 0
                 ADD 1 TO WS-SQL-OK
              WHEN +100
                 SET WS-NOT-FOUND TO TRUE
              WHEN -911
                 PERFORM 8100-DEADLOCK-RETRY
              WHEN OTHER
                 PERFORM 8200-SQL-ERROR
           END-EVALUATE
       4080-EXIT.
           EXIT.

       4090-SQL-INSERT.
           EXEC SQL
              INSERT INTO QNM.GULF1STORAGE_QUOTE (QUOTE_NO, STORAGE_REF, LINE_COUNT, UPDATED_TS)
              VALUES (:HV-QUOTE-NO, :HV-STORAGE-REF, :HV-LINE-COUNT, :HV-UPDATED-TS)
           END-EXEC
           EVALUATE SQLCODE
              WHEN 0
                 ADD 1 TO WS-SQL-OK
              WHEN +100
                 SET WS-NOT-FOUND TO TRUE
              WHEN -911
                 PERFORM 8100-DEADLOCK-RETRY
              WHEN OTHER
                 PERFORM 8200-SQL-ERROR
           END-EVALUATE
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
           DISPLAY 'QUOUP397 SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'QUOUP397 RECORDS READ    ' WS-READ-CNT
           DISPLAY 'QUOUP397 RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'QUOUP397 ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
