      * ==================================================================
      * PROGRAM  : HOLUP0LD
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM SCREENS THE IBERIA INLAND HOLD FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1995.02.13  PLN   QN75211  TUNE CURSOR FETCH
      * 2011.02.28  HLP   QN98023  ADD AUDIT TRAIL RECORD
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. HOLUP0LD.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2007-03-23.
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
           COPY HOLI02ZN.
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
       01  HV-HOLD-NO                  PIC X(12).
       01  HV-INLAND-REF               PIC X(12).
       01  HV-COUNTRY-CODE             PIC X(2).
       01  HV-VESSEL-NAME              PIC X(40).
       01  HV-RESERVE-AMOUNT           PIC S9(11)V99 COMP-3.
       01  HV-GROSS-AMOUNT             PIC S9(11)V99 COMP-3.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT HOLD_NO, INLAND_REF, COUNTRY_CODE, VESSEL_NAME
                FROM QNM.IBERIA_INLAND_HOLD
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
      * THIS STEP ALLOCATES THE IBERIA INLAND HOLD AHEAD OF THE AUDIT CUT-OFF
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'HOLUP0LD OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2200-VALIDATE-INLAND-REF
           PERFORM 2300-VALIDATE-COUNTRY-CODE
           PERFORM 2400-VALIDATE-VESSEL-NAME
           PERFORM 2500-VALIDATE-RESERVE-AMOUNT
           PERFORM 2600-VALIDATE-GROSS-AMOUNT
           PERFORM 2700-VALIDATE-CREATED-BY
           PERFORM 2800-VALIDATE-PORT-OF-DISCHARGE
           PERFORM 2900-VALIDATE-SETTLEMENT-DATE
           PERFORM 3000-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 3100-VALIDATE-LINE-COUNT
           PERFORM 3200-VALIDATE-CANCELLED-FLAG
           PERFORM 3300-VALIDATE-RATE-PCT
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE HOLI02ZN TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-HOLD-NO.
           IF HOLI-HOLD-NO = SPACES
              MOVE 'E159' TO WS-ERR-CODE
              MOVE 'HOLD NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-INLAND-REF.
           IF HOLI-INLAND-REF = SPACES
              MOVE 'E361' TO WS-ERR-CODE
              MOVE 'INLAND REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-COUNTRY-CODE.
           IF HOLI-COUNTRY-CODE = SPACES
              MOVE 'E516' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE HOLI-COUNTRY-CODE
              WHEN 'TRN' OR 'ABC' OR 'AAA'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E889' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2300-EXIT.
           EXIT.

       2400-VALIDATE-VESSEL-NAME.
           IF HOLI-VESSEL-NAME = SPACES
              MOVE 'E907' TO WS-ERR-CODE
              MOVE 'VESSEL NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-RESERVE-AMOUNT.
           IF HOLI-RESERVE-AMOUNT NOT NUMERIC
              MOVE ZERO TO HOLI-RESERVE-AMOUNT
           END-IF
           IF HOLI-RESERVE-AMOUNT < ZERO
              MOVE 'E439' TO WS-ERR-CODE
              MOVE 'RESERVE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF HOLI-RESERVE-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-GROSS-AMOUNT.
           IF HOLI-GROSS-AMOUNT NOT NUMERIC
              MOVE ZERO TO HOLI-GROSS-AMOUNT
           END-IF
           IF HOLI-GROSS-AMOUNT < ZERO
              MOVE 'E331' TO WS-ERR-CODE
              MOVE 'GROSS AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF HOLI-GROSS-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-CREATED-BY.
           IF HOLI-CREATED-BY = SPACES
              MOVE 'E523' TO WS-ERR-CODE
              MOVE 'CREATED BY IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-PORT-OF-DISCHARGE.
           IF HOLI-PORT-OF-DISCHARGE = SPACES
              MOVE 'E864' TO WS-ERR-CODE
              MOVE 'PORT OF DISCHARGE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-SETTLEMENT-DATE.
           MOVE HOLI-SETTLEMENT-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E361' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN SETTLEMENT DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-GROSS-WEIGHT-KG.
           IF HOLI-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO HOLI-GROSS-WEIGHT-KG
           END-IF
           IF HOLI-GROSS-WEIGHT-KG < ZERO
              MOVE 'E760' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF HOLI-GROSS-WEIGHT-KG > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-LINE-COUNT.
           IF HOLI-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO HOLI-LINE-COUNT
           END-IF
           IF HOLI-LINE-COUNT < ZERO
              MOVE 'E556' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF HOLI-LINE-COUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-CANCELLED-FLAG.
           IF HOLI-CANCELLED-FLAG NOT = 'Y' AND HOLI-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO HOLI-CANCELLED-FLAG
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-RATE-PCT.
           IF HOLI-RATE-PCT NOT NUMERIC
              MOVE ZERO TO HOLI-RATE-PCT
           END-IF
           IF HOLI-RATE-PCT < ZERO
              MOVE 'E499' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF HOLI-RATE-PCT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3300-EXIT.
           EXIT.

       4000-SQL-UPDATE.
           EXEC SQL
              UPDATE QNM.IBERIA_INLAND_HOLD
                 SET COUNTRY_CODE = :HV-COUNTRY-CODE,
                     UPDATED_TS = CURRENT TIMESTAMP
               WHERE HOLD_NO = :HV-HOLD-NO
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
              UPDATE QNM.IBERIA_INLAND_HOLD
                 SET COUNTRY_CODE = :HV-COUNTRY-CODE,
                     UPDATED_TS = CURRENT TIMESTAMP
               WHERE HOLD_NO = :HV-HOLD-NO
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

       4020-SQL-SELECT.
           EXEC SQL
              SELECT HOLD_NO, INLAND_REF, COUNTRY_CODE, VESSEL_NAME
                INTO :HV-HOLD-NO, :HV-INLAND-REF, :HV-COUNTRY-CODE, :HV-VESSEL-NAME
                FROM QNM.IBERIA_INLAND_HOLD
               WHERE HOLD_NO = :HV-HOLD-NO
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
       4020-EXIT.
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
           DISPLAY 'HOLUP0LD SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'HOLUP0LD RECORDS READ    ' WS-READ-CNT
           DISPLAY 'HOLUP0LD RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'HOLUP0LD ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
