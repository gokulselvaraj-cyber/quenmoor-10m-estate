      * ==================================================================
      * PROGRAM  : DEDEX1OE
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM RE-RATES THE STORAGE DEDUCTIBLE FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1995.10.18  CRH   QN27972  Y2K DATE EXPANSION
      * 2001.08.28  PLN   QN35992  Y2K DATE EXPANSION
      * 2003.10.11  TVO   QN99841  INITIAL VERSION
      * 2016.05.11  RKM   QN70510  ADD AUDIT TRAIL RECORD
      * 2022.09.28  CRH   QN60116  TUNE CURSOR FETCH
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. DEDEX1OE.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2012-03-07.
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
           COPY DEDS00F7.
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
       01  HV-DEDUCTIBLE-NO            PIC X(12).
       01  HV-STORAGE-REF              PIC X(12).
       01  HV-CARGO-CLASS              PIC X(4).
       01  HV-UPDATED-TS               PIC X(26).
       01  HV-LIEN-FLAG                PIC X.
       01  HV-RESERVE-AMOUNT           PIC S9(11)V99 COMP-3.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT DEDUCTIBLE_NO, STORAGE_REF, CARGO_CLASS, UPDATED_TS
                FROM QNM.STORAGE_DEDUCTIBLE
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
      * THIS STEP POSTS THE STORAGE DEDUCTIBLE FOR THE NIGHTLY CLOSE
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'DEDEX1OE OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2200-VALIDATE-STORAGE-REF
           PERFORM 2300-VALIDATE-CARGO-CLASS
           PERFORM 2400-VALIDATE-UPDATED-TS
           PERFORM 2500-VALIDATE-LIEN-FLAG
           PERFORM 2600-VALIDATE-RESERVE-AMOUNT
           PERFORM 2700-VALIDATE-LINE-COUNT
           PERFORM 2800-VALIDATE-TREATY-REF
           PERFORM 2900-VALIDATE-VESSEL-NAME
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE DEDS00F7 TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-DEDUCTIBLE-NO.
           IF DEDS-DEDUCTIBLE-NO = SPACES
              MOVE 'E794' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-STORAGE-REF.
           IF DEDS-STORAGE-REF = SPACES
              MOVE 'E632' TO WS-ERR-CODE
              MOVE 'STORAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-CARGO-CLASS.
           IF DEDS-CARGO-CLASS = SPACES
              MOVE 'E672' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE DEDS-CARGO-CLASS
              WHEN 'TRN' OR 'AAA' OR 'XOL'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E395' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2300-EXIT.
           EXIT.

       2400-VALIDATE-UPDATED-TS.
           IF DEDS-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO DEDS-UPDATED-TS
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-LIEN-FLAG.
           IF DEDS-LIEN-FLAG NOT = 'Y' AND DEDS-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO DEDS-LIEN-FLAG
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-RESERVE-AMOUNT.
           IF DEDS-RESERVE-AMOUNT NOT NUMERIC
              MOVE ZERO TO DEDS-RESERVE-AMOUNT
           END-IF
           IF DEDS-RESERVE-AMOUNT < ZERO
              MOVE 'E197' TO WS-ERR-CODE
              MOVE 'RESERVE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF DEDS-RESERVE-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-LINE-COUNT.
           IF DEDS-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO DEDS-LINE-COUNT
           END-IF
           IF DEDS-LINE-COUNT < ZERO
              MOVE 'E973' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF DEDS-LINE-COUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-TREATY-REF.
           IF DEDS-TREATY-REF = SPACES
              MOVE 'E543' TO WS-ERR-CODE
              MOVE 'TREATY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-VESSEL-NAME.
           IF DEDS-VESSEL-NAME = SPACES
              MOVE 'E986' TO WS-ERR-CODE
              MOVE 'VESSEL NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       4000-COMPUTE-SPLIT5.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (DEDS-LINE-COUNT * WS-SHARE-PCT) / 10000
               ON SIZE ERROR
                  MOVE 'E392' TO WS-ERR-CODE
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
       4000-EXIT.
           EXIT.

       4010-VALIDATE-DEDUCTIBLE-NO.
           IF DEDS-DEDUCTIBLE-NO = SPACES
              MOVE 'E824' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4010-EXIT.
           EXIT.

       4020-SQL-INSERT.
           EXEC SQL
              INSERT INTO QNM.STORAGE_DEDUCTIBLE (DEDUCTIBLE_NO, STORAGE_REF, CARGO_CLASS, UPDATED_TS)
              VALUES (:HV-DEDUCTIBLE-NO, :HV-STORAGE-REF, :HV-CARGO-CLASS, :HV-UPDATED-TS)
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

       4030-SQL-INSERT.
           EXEC SQL
              INSERT INTO QNM.STORAGE_DEDUCTIBLE (DEDUCTIBLE_NO, STORAGE_REF, CARGO_CLASS, UPDATED_TS)
              VALUES (:HV-DEDUCTIBLE-NO, :HV-STORAGE-REF, :HV-CARGO-CLASS, :HV-UPDATED-TS)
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
       4030-EXIT.
           EXIT.

       4040-COMPUTE-LOADING6.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (DEDS-LINE-COUNT * 1.0000) / 100
               ON SIZE ERROR
                  MOVE 'E100' TO WS-ERR-CODE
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
       4040-EXIT.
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
           DISPLAY 'DEDEX1OE SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'DEDEX1OE RECORDS READ    ' WS-READ-CNT
           DISPLAY 'DEDEX1OE RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'DEDEX1OE ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
