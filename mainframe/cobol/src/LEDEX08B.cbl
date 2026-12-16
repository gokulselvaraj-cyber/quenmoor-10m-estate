      * ==================================================================
      * PROGRAM  : LEDEX08B
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM ARCHIVES THE APAC TRANSIT LEDGER FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2006.09.03  DNA   QN27259  FIX ROUNDING ON SPLIT
      * 2015.09.20  RKM   QN85087  TUNE CURSOR FETCH
      * 2023.09.13  SJT   QN15573  ADD AUDIT TRAIL RECORD
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. LEDEX08B.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 1997-12-03.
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
           COPY LEDT01EP.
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
       01  HV-LEDGER-NO                PIC X(12).
       01  HV-TRANSIT-REF              PIC X(10).
       01  HV-UPDATED-TS               PIC X(26).
       01  HV-PRIORITY                 PIC S9(9) COMP.
       01  HV-BROKER-REF               PIC X(14).
       01  HV-RATE-PCT                 PIC S9(11)V99 COMP-3.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT LEDGER_NO, TRANSIT_REF, UPDATED_TS, PRIORITY
                FROM QNM.APAC_TRANSIT_LEDGER
               WHERE STATUS_CODE = 'N'
               ORDER BY LEDGER_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP SCREENS THE APAC TRANSIT LEDGER AHEAD OF THE AUDIT CUT-OFF
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'LEDEX08B OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-LEDGER-NO
           PERFORM 2200-VALIDATE-TRANSIT-REF
           PERFORM 2300-VALIDATE-UPDATED-TS
           PERFORM 2400-VALIDATE-PRIORITY
           PERFORM 2500-VALIDATE-BROKER-REF
           PERFORM 2600-VALIDATE-RATE-PCT
           PERFORM 2700-VALIDATE-PORT-OF-LOADING
           PERFORM 2800-VALIDATE-TREATY-REF
           PERFORM 2900-VALIDATE-SUM-INSURED
           PERFORM 3000-VALIDATE-APPROVED-FLAG
           PERFORM 3100-VALIDATE-CREATED-TS
           PERFORM 3200-VALIDATE-REMARKS
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE LEDT01EP TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-LEDGER-NO.
           IF LEDT-LEDGER-NO = SPACES
              MOVE 'E879' TO WS-ERR-CODE
              MOVE 'LEDGER NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-TRANSIT-REF.
           IF LEDT-TRANSIT-REF = SPACES
              MOVE 'E557' TO WS-ERR-CODE
              MOVE 'TRANSIT REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-UPDATED-TS.
           IF LEDT-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO LEDT-UPDATED-TS
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-PRIORITY.
           IF LEDT-PRIORITY NOT NUMERIC
              MOVE ZERO TO LEDT-PRIORITY
           END-IF
           IF LEDT-PRIORITY < ZERO
              MOVE 'E368' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDT-PRIORITY > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-BROKER-REF.
           IF LEDT-BROKER-REF = SPACES
              MOVE 'E588' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-RATE-PCT.
           IF LEDT-RATE-PCT NOT NUMERIC
              MOVE ZERO TO LEDT-RATE-PCT
           END-IF
           IF LEDT-RATE-PCT < ZERO
              MOVE 'E338' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDT-RATE-PCT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-PORT-OF-LOADING.
           IF LEDT-PORT-OF-LOADING = SPACES
              MOVE 'E474' TO WS-ERR-CODE
              MOVE 'PORT OF LOADING IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-TREATY-REF.
           IF LEDT-TREATY-REF = SPACES
              MOVE 'E502' TO WS-ERR-CODE
              MOVE 'TREATY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-SUM-INSURED.
           IF LEDT-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO LEDT-SUM-INSURED
           END-IF
           IF LEDT-SUM-INSURED < ZERO
              MOVE 'E433' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDT-SUM-INSURED > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-APPROVED-FLAG.
           IF LEDT-APPROVED-FLAG NOT = 'Y' AND LEDT-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO LEDT-APPROVED-FLAG
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-CREATED-TS.
           IF LEDT-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO LEDT-CREATED-TS
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-REMARKS.
           IF LEDT-REMARKS = SPACES
              MOVE 'E872' TO WS-ERR-CODE
              MOVE 'REMARKS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3200-EXIT.
           EXIT.

       4000-SQL-UPDATE.
           EXEC SQL
              UPDATE QNM.APAC_TRANSIT_LEDGER
                 SET UPDATED_TS = :HV-UPDATED-TS,
                     UPDATED_TS = CURRENT TIMESTAMP
               WHERE LEDGER_NO = :HV-LEDGER-NO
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
           DISPLAY 'LEDEX08B SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'LEDEX08B RECORDS READ    ' WS-READ-CNT
           DISPLAY 'LEDEX08B RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'LEDEX08B ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
