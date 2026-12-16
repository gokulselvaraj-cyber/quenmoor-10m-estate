      * ==================================================================
      * PROGRAM  : EXPEX1D3
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM VALIDATES THE NORDIC1TRANSIT EXPOSURE FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1994.10.28  BGE   QN29003  TUNE CURSOR FETCH
      * 1996.08.10  AJS   QN87281  ADD AUDIT TRAIL RECORD
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. EXPEX1D3.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2017-01-04.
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
           COPY EXPT075X.
       FD  OUT-FILE
           RECORDING MODE IS F
           BLOCK CONTAINS 0 RECORDS.
       01  OUT-REC                    PIC X(400).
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
       01  HV-EXPOSURE-NO              PIC X(12).
       01  HV-TRANSIT-REF              PIC X(16).
       01  HV-DEDUCTIBLE-AMOUNT        PIC S9(11)V99 COMP-3.
       01  HV-CARGO-CLASS              PIC X(4).
       01  HV-RESERVE-AMOUNT           PIC S9(11)V99 COMP-3.
       01  HV-PRIORITY                 PIC S9(9) COMP.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT EXPOSURE_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS
                FROM QNM.NORDIC1TRANSIT_EXPOSURE
               WHERE STATUS_CODE = 'N'
               ORDER BY EXPOSURE_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP RECONCILES THE NORDIC1TRANSIT EXPOSURE FOR THE CLAIMS HANDLER QUEUE
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'EXPEX1D3 OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-EXPOSURE-NO
           PERFORM 2200-VALIDATE-TRANSIT-REF
           PERFORM 2300-VALIDATE-DEDUCTIBLE-AMOUNT
           PERFORM 2400-VALIDATE-CARGO-CLASS
           PERFORM 2500-VALIDATE-RESERVE-AMOUNT
           PERFORM 2600-VALIDATE-PRIORITY
           PERFORM 2700-VALIDATE-BROKER-REF
           PERFORM 2800-VALIDATE-CONTAINER-COUNT
           PERFORM 2900-VALIDATE-NET-AMOUNT
           PERFORM 3000-VALIDATE-RATE-PCT
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE EXPT075X TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-EXPOSURE-NO.
           IF EXPT-EXPOSURE-NO = SPACES
              MOVE 'E700' TO WS-ERR-CODE
              MOVE 'EXPOSURE NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-TRANSIT-REF.
           IF EXPT-TRANSIT-REF = SPACES
              MOVE 'E237' TO WS-ERR-CODE
              MOVE 'TRANSIT REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-DEDUCTIBLE-AMOUNT.
           IF EXPT-DEDUCTIBLE-AMOUNT NOT NUMERIC
              MOVE ZERO TO EXPT-DEDUCTIBLE-AMOUNT
           END-IF
           IF EXPT-DEDUCTIBLE-AMOUNT < ZERO
              MOVE 'E395' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF EXPT-DEDUCTIBLE-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-CARGO-CLASS.
           IF EXPT-CARGO-CLASS = SPACES
              MOVE 'E911' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE EXPT-CARGO-CLASS
              WHEN 'AAA' OR 'WAR' OR 'XOL'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E466' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2400-EXIT.
           EXIT.

       2500-VALIDATE-RESERVE-AMOUNT.
           IF EXPT-RESERVE-AMOUNT NOT NUMERIC
              MOVE ZERO TO EXPT-RESERVE-AMOUNT
           END-IF
           IF EXPT-RESERVE-AMOUNT < ZERO
              MOVE 'E626' TO WS-ERR-CODE
              MOVE 'RESERVE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF EXPT-RESERVE-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-PRIORITY.
           IF EXPT-PRIORITY NOT NUMERIC
              MOVE ZERO TO EXPT-PRIORITY
           END-IF
           IF EXPT-PRIORITY < ZERO
              MOVE 'E725' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF EXPT-PRIORITY > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-BROKER-REF.
           IF EXPT-BROKER-REF = SPACES
              MOVE 'E404' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-CONTAINER-COUNT.
           IF EXPT-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO EXPT-CONTAINER-COUNT
           END-IF
           IF EXPT-CONTAINER-COUNT < ZERO
              MOVE 'E384' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF EXPT-CONTAINER-COUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-NET-AMOUNT.
           IF EXPT-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO EXPT-NET-AMOUNT
           END-IF
           IF EXPT-NET-AMOUNT < ZERO
              MOVE 'E946' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF EXPT-NET-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-RATE-PCT.
           IF EXPT-RATE-PCT NOT NUMERIC
              MOVE ZERO TO EXPT-RATE-PCT
           END-IF
           IF EXPT-RATE-PCT < ZERO
              MOVE 'E849' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF EXPT-RATE-PCT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       4000-SQL-INSERT.
           EXEC SQL
              INSERT INTO QNM.NORDIC1TRANSIT_EXPOSURE (EXPOSURE_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS)
              VALUES (:HV-EXPOSURE-NO, :HV-TRANSIT-REF, :HV-DEDUCTIBLE-AMOUNT, :HV-CARGO-CLASS)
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
              UPDATE QNM.NORDIC1TRANSIT_EXPOSURE
                 SET DEDUCTIBLE_AMOUNT = :HV-DEDUCTIBLE-AMOUNT,
                     UPDATED_TS = CURRENT TIMESTAMP
               WHERE EXPOSURE_NO = :HV-EXPOSURE-NO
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

       4020-SQL-INSERT.
           EXEC SQL
              INSERT INTO QNM.NORDIC1TRANSIT_EXPOSURE (EXPOSURE_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS)
              VALUES (:HV-EXPOSURE-NO, :HV-TRANSIT-REF, :HV-DEDUCTIBLE-AMOUNT, :HV-CARGO-CLASS)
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

       4030-SQL-UPDATE.
           EXEC SQL
              UPDATE QNM.NORDIC1TRANSIT_EXPOSURE
                 SET DEDUCTIBLE_AMOUNT = :HV-DEDUCTIBLE-AMOUNT,
                     UPDATED_TS = CURRENT TIMESTAMP
               WHERE EXPOSURE_NO = :HV-EXPOSURE-NO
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

       4040-COMPUTE-TAX8.
      * APPLY TREATY SHARE TO GROSS
           COMPUTE WS-WORK-AMT ROUNDED =
               (EXPT-PRIORITY * WS-RATE-PCT) / 10000
               ON SIZE ERROR
                  MOVE 'E803' TO WS-ERR-CODE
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
       4040-EXIT.
           EXIT.

       4050-SQL-UPDATE.
           EXEC SQL
              UPDATE QNM.NORDIC1TRANSIT_EXPOSURE
                 SET DEDUCTIBLE_AMOUNT = :HV-DEDUCTIBLE-AMOUNT,
                     UPDATED_TS = CURRENT TIMESTAMP
               WHERE EXPOSURE_NO = :HV-EXPOSURE-NO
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

       4060-SQL-INSERT.
           EXEC SQL
              INSERT INTO QNM.NORDIC1TRANSIT_EXPOSURE (EXPOSURE_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS)
              VALUES (:HV-EXPOSURE-NO, :HV-TRANSIT-REF, :HV-DEDUCTIBLE-AMOUNT, :HV-CARGO-CLASS)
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

       4070-SQL-UPDATE.
           EXEC SQL
              UPDATE QNM.NORDIC1TRANSIT_EXPOSURE
                 SET DEDUCTIBLE_AMOUNT = :HV-DEDUCTIBLE-AMOUNT,
                     UPDATED_TS = CURRENT TIMESTAMP
               WHERE EXPOSURE_NO = :HV-EXPOSURE-NO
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

       4080-SQL-UPDATE.
           EXEC SQL
              UPDATE QNM.NORDIC1TRANSIT_EXPOSURE
                 SET DEDUCTIBLE_AMOUNT = :HV-DEDUCTIBLE-AMOUNT,
                     UPDATED_TS = CURRENT TIMESTAMP
               WHERE EXPOSURE_NO = :HV-EXPOSURE-NO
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
           DISPLAY 'EXPEX1D3 SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'EXPEX1D3 RECORDS READ    ' WS-READ-CNT
           DISPLAY 'EXPEX1D3 RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'EXPEX1D3 ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
