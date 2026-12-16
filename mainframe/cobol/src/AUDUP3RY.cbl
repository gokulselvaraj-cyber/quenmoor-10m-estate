      * ==================================================================
      * PROGRAM  : AUDUP3RY
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM RECALCULATES THE NORDIC REINSURANCE AUDIT FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2002.12.04  DNA   QN15296  Y2K DATE EXPANSION
      * 2005.09.02  HLP   QN26904  Y2K DATE EXPANSION
      * 2016.01.05  DNA   QN12748  FIX ROUNDING ON SPLIT
      * 2025.08.13  TVO   QN93955  INITIAL VERSION
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. AUDUP3RY.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2008-01-23.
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
           COPY AUDR0298.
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
       01  HV-AUDIT-NO                 PIC X(12).
       01  HV-REINSURANCE-REF          PIC X(16).
       01  HV-REMARKS                  PIC X(120).
       01  HV-GROSS-AMOUNT             PIC S9(11)V99 COMP-3.
       01  HV-CREATED-TS               PIC X(26).
       01  HV-GROSS-WEIGHT-KG          PIC S9(11)V99 COMP-3.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT AUDIT_NO, REINSURANCE_REF, REMARKS, GROSS_AMOUNT
                FROM QNM.NORDIC_REINSURANCE_AUDIT
               WHERE STATUS_CODE = 'N'
               ORDER BY AUDIT_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP POSTS THE NORDIC REINSURANCE AUDIT FOR THE QUARTER-END ACCRUAL
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'AUDUP3RY OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-AUDIT-NO
           PERFORM 2200-VALIDATE-REINSURANCE-REF
           PERFORM 2300-VALIDATE-REMARKS
           PERFORM 2400-VALIDATE-GROSS-AMOUNT
           PERFORM 2500-VALIDATE-CREATED-TS
           PERFORM 2600-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 2700-VALIDATE-INSURED-NAME
           PERFORM 2800-VALIDATE-SURVEYOR-REF
           PERFORM 2900-VALIDATE-APPROVED-FLAG
           PERFORM 3000-VALIDATE-RESERVE-AMOUNT
           PERFORM 3100-VALIDATE-UPDATED-TS
           PERFORM 3200-VALIDATE-EXPIRY-DATE
           PERFORM 3300-VALIDATE-VOYAGE-REF
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE AUDR0298 TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-AUDIT-NO.
           IF AUDR-AUDIT-NO = SPACES
              MOVE 'E644' TO WS-ERR-CODE
              MOVE 'AUDIT NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-REINSURANCE-REF.
           IF AUDR-REINSURANCE-REF = SPACES
              MOVE 'E887' TO WS-ERR-CODE
              MOVE 'REINSURANCE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-REMARKS.
           IF AUDR-REMARKS = SPACES
              MOVE 'E192' TO WS-ERR-CODE
              MOVE 'REMARKS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-GROSS-AMOUNT.
           IF AUDR-GROSS-AMOUNT NOT NUMERIC
              MOVE ZERO TO AUDR-GROSS-AMOUNT
           END-IF
           IF AUDR-GROSS-AMOUNT < ZERO
              MOVE 'E958' TO WS-ERR-CODE
              MOVE 'GROSS AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF AUDR-GROSS-AMOUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-CREATED-TS.
           IF AUDR-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO AUDR-CREATED-TS
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-GROSS-WEIGHT-KG.
           IF AUDR-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO AUDR-GROSS-WEIGHT-KG
           END-IF
           IF AUDR-GROSS-WEIGHT-KG < ZERO
              MOVE 'E975' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF AUDR-GROSS-WEIGHT-KG > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-INSURED-NAME.
           IF AUDR-INSURED-NAME = SPACES
              MOVE 'E428' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-SURVEYOR-REF.
           IF AUDR-SURVEYOR-REF = SPACES
              MOVE 'E740' TO WS-ERR-CODE
              MOVE 'SURVEYOR REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-APPROVED-FLAG.
           IF AUDR-APPROVED-FLAG NOT = 'Y' AND AUDR-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO AUDR-APPROVED-FLAG
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-RESERVE-AMOUNT.
           IF AUDR-RESERVE-AMOUNT NOT NUMERIC
              MOVE ZERO TO AUDR-RESERVE-AMOUNT
           END-IF
           IF AUDR-RESERVE-AMOUNT < ZERO
              MOVE 'E325' TO WS-ERR-CODE
              MOVE 'RESERVE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF AUDR-RESERVE-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-UPDATED-TS.
           IF AUDR-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO AUDR-UPDATED-TS
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-EXPIRY-DATE.
           MOVE AUDR-EXPIRY-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E652' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EXPIRY DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-VOYAGE-REF.
           IF AUDR-VOYAGE-REF = SPACES
              MOVE 'E741' TO WS-ERR-CODE
              MOVE 'VOYAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3300-EXIT.
           EXIT.

       4000-SQL-SELECT.
           EXEC SQL
              SELECT AUDIT_NO, REINSURANCE_REF, REMARKS, GROSS_AMOUNT
                INTO :HV-AUDIT-NO, :HV-REINSURANCE-REF, :HV-REMARKS, :HV-GROSS-AMOUNT
                FROM QNM.NORDIC_REINSURANCE_AUDIT
               WHERE AUDIT_NO = :HV-AUDIT-NO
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

       4010-SQL-UPDATE.
           EXEC SQL
              UPDATE QNM.NORDIC_REINSURANCE_AUDIT
                 SET REMARKS = :HV-REMARKS,
                     UPDATED_TS = CURRENT TIMESTAMP
               WHERE AUDIT_NO = :HV-AUDIT-NO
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

       4020-COMPUTE-RATE8.
      * ROUND HALF UP PER FINANCE RULING
           COMPUTE WS-WORK-AMT ROUNDED =
               (AUDR-RESERVE-AMOUNT * WS-SHARE-PCT) / 10000
               ON SIZE ERROR
                  MOVE 'E934' TO WS-ERR-CODE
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
       4020-EXIT.
           EXIT.

       4030-SQL-SELECT.
           EXEC SQL
              SELECT AUDIT_NO, REINSURANCE_REF, REMARKS, GROSS_AMOUNT
                INTO :HV-AUDIT-NO, :HV-REINSURANCE-REF, :HV-REMARKS, :HV-GROSS-AMOUNT
                FROM QNM.NORDIC_REINSURANCE_AUDIT
               WHERE AUDIT_NO = :HV-AUDIT-NO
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
       4030-EXIT.
           EXIT.

       4040-SQL-SELECT.
           EXEC SQL
              SELECT AUDIT_NO, REINSURANCE_REF, REMARKS, GROSS_AMOUNT
                INTO :HV-AUDIT-NO, :HV-REINSURANCE-REF, :HV-REMARKS, :HV-GROSS-AMOUNT
                FROM QNM.NORDIC_REINSURANCE_AUDIT
               WHERE AUDIT_NO = :HV-AUDIT-NO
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
       4040-EXIT.
           EXIT.

       4050-COMPUTE-RATE3.
      * APPLY TREATY SHARE TO GROSS
           COMPUTE WS-WORK-AMT ROUNDED =
               (AUDR-GROSS-AMOUNT * WS-RATE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E645' TO WS-ERR-CODE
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
       4050-EXIT.
           EXIT.

       4060-COMPUTE-LOADING1.
      * ROUND HALF UP PER FINANCE RULING
           COMPUTE WS-WORK-AMT ROUNDED =
               (AUDR-RESERVE-AMOUNT * 1.0000) / 100
               ON SIZE ERROR
                  MOVE 'E830' TO WS-ERR-CODE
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

       4070-SQL-SELECT.
           EXEC SQL
              SELECT AUDIT_NO, REINSURANCE_REF, REMARKS, GROSS_AMOUNT
                INTO :HV-AUDIT-NO, :HV-REINSURANCE-REF, :HV-REMARKS, :HV-GROSS-AMOUNT
                FROM QNM.NORDIC_REINSURANCE_AUDIT
               WHERE AUDIT_NO = :HV-AUDIT-NO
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
       4070-EXIT.
           EXIT.

       4080-VALIDATE-EXPIRY-DATE.
           MOVE AUDR-EXPIRY-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E284' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EXPIRY DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       4080-EXIT.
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
           DISPLAY 'AUDUP3RY SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'AUDUP3RY RECORDS READ    ' WS-READ-CNT
           DISPLAY 'AUDUP3RY RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'AUDUP3RY ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
