      * ==================================================================
      * PROGRAM  : INSEX0D9
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM APPROVES THE AMER PROJECT INSURED FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2006.01.03  CRH   QN53324  INITIAL VERSION
      * 2007.09.19  SJT   QN27984  REMOVE OBSOLETE BRANCH
      * 2010.05.21  CRH   QN69167  FIX ROUNDING ON SPLIT
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. INSEX0D9.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 1997-12-27.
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
           COPY INSP01RR.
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
       01  HV-INSURED-NO               PIC X(12).
       01  HV-PROJECT-REF              PIC X(10).
       01  HV-CURRENCY-CODE            PIC X(3).
       01  HV-SUM-INSURED              PIC S9(11)V99 COMP-3.
       01  HV-DEDUCTIBLE-AMOUNT        PIC S9(11)V99 COMP-3.
       01  HV-BROKER-REF               PIC X(14).
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT INSURED_NO, PROJECT_REF, CURRENCY_CODE, SUM_INSURED
                FROM QNM.AMER_PROJECT_INSURED
               WHERE STATUS_CODE = 'N'
               ORDER BY INSURED_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP VALIDATES THE AMER PROJECT INSURED AFTER THE BROKER AMENDS THE SLIP
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'INSEX0D9 OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-INSURED-NO
           PERFORM 2200-VALIDATE-PROJECT-REF
           PERFORM 2300-VALIDATE-CURRENCY-CODE
           PERFORM 2400-VALIDATE-SUM-INSURED
           PERFORM 2500-VALIDATE-DEDUCTIBLE-AMOUNT
           PERFORM 2600-VALIDATE-BROKER-REF
           PERFORM 2700-VALIDATE-RESERVE-AMOUNT
           PERFORM 2800-VALIDATE-SETTLEMENT-DATE
           PERFORM 2900-VALIDATE-CONTAINER-COUNT
           PERFORM 3000-VALIDATE-APPROVED-FLAG
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE INSP01RR TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-INSURED-NO.
           IF INSP-INSURED-NO = SPACES
              MOVE 'E387' TO WS-ERR-CODE
              MOVE 'INSURED NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-PROJECT-REF.
           IF INSP-PROJECT-REF = SPACES
              MOVE 'E279' TO WS-ERR-CODE
              MOVE 'PROJECT REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-CURRENCY-CODE.
           IF INSP-CURRENCY-CODE = SPACES
              MOVE 'E865' TO WS-ERR-CODE
              MOVE 'CURRENCY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE INSP-CURRENCY-CODE
              WHEN 'ABC' OR 'USD' OR 'SRC'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E427' TO WS-ERR-CODE
                 MOVE 'INVALID CURRENCY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2300-EXIT.
           EXIT.

       2400-VALIDATE-SUM-INSURED.
           IF INSP-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO INSP-SUM-INSURED
           END-IF
           IF INSP-SUM-INSURED < ZERO
              MOVE 'E751' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INSP-SUM-INSURED > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-DEDUCTIBLE-AMOUNT.
           IF INSP-DEDUCTIBLE-AMOUNT NOT NUMERIC
              MOVE ZERO TO INSP-DEDUCTIBLE-AMOUNT
           END-IF
           IF INSP-DEDUCTIBLE-AMOUNT < ZERO
              MOVE 'E898' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INSP-DEDUCTIBLE-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-BROKER-REF.
           IF INSP-BROKER-REF = SPACES
              MOVE 'E624' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-RESERVE-AMOUNT.
           IF INSP-RESERVE-AMOUNT NOT NUMERIC
              MOVE ZERO TO INSP-RESERVE-AMOUNT
           END-IF
           IF INSP-RESERVE-AMOUNT < ZERO
              MOVE 'E287' TO WS-ERR-CODE
              MOVE 'RESERVE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INSP-RESERVE-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-SETTLEMENT-DATE.
           MOVE INSP-SETTLEMENT-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E906' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN SETTLEMENT DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-CONTAINER-COUNT.
           IF INSP-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO INSP-CONTAINER-COUNT
           END-IF
           IF INSP-CONTAINER-COUNT < ZERO
              MOVE 'E316' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INSP-CONTAINER-COUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-APPROVED-FLAG.
           IF INSP-APPROVED-FLAG NOT = 'Y' AND INSP-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO INSP-APPROVED-FLAG
           END-IF
       3000-EXIT.
           EXIT.

       4000-VALIDATE-SETTLEMENT-DATE.
           MOVE INSP-SETTLEMENT-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E140' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN SETTLEMENT DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       4000-EXIT.
           EXIT.

       4010-COMPUTE-TAX4.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (INSP-SUM-INSURED * WS-RATE-PCT) / 10000
               ON SIZE ERROR
                  MOVE 'E752' TO WS-ERR-CODE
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
       4010-EXIT.
           EXIT.

       4020-VALIDATE-SUM-INSURED.
           IF INSP-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO INSP-SUM-INSURED
           END-IF
           IF INSP-SUM-INSURED < ZERO
              MOVE 'E991' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INSP-SUM-INSURED > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4020-EXIT.
           EXIT.

       4030-SQL-INSERT.
           EXEC SQL
              INSERT INTO QNM.AMER_PROJECT_INSURED (INSURED_NO, PROJECT_REF, CURRENCY_CODE, SUM_INSURED)
              VALUES (:HV-INSURED-NO, :HV-PROJECT-REF, :HV-CURRENCY-CODE, :HV-SUM-INSURED)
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

       4040-COMPUTE-LOADING5.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (INSP-DEDUCTIBLE-AMOUNT * WS-SHARE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E137' TO WS-ERR-CODE
                  PERFORM 8000-WRITE-ERROR
           END-COMPUTE
           EVALUATE TRUE
              WHEN WS-WORK-AMT > 1000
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

       4050-COMPUTE-LOADING5.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (INSP-CONTAINER-COUNT * 1.0000) / 100
               ON SIZE ERROR
                  MOVE 'E924' TO WS-ERR-CODE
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
       4050-EXIT.
           EXIT.

       4060-SQL-UPDATE.
           EXEC SQL
              UPDATE QNM.AMER_PROJECT_INSURED
                 SET CURRENCY_CODE = :HV-CURRENCY-CODE,
                     UPDATED_TS = CURRENT TIMESTAMP
               WHERE INSURED_NO = :HV-INSURED-NO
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
       4060-EXIT.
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
           DISPLAY 'INSEX0D9 SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'INSEX0D9 RECORDS READ    ' WS-READ-CNT
           DISPLAY 'INSEX0D9 RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'INSEX0D9 ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
