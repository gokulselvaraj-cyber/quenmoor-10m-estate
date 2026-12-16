      * ==================================================================
      * PROGRAM  : DEDUP2L2
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM VALIDATES THE LEVANT LIABILITY DEDUCTIBLE FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1997.06.18  CRH   QN79088  FIX ROUNDING ON SPLIT
      * 2000.08.16  HLP   QN50011  ADD AUDIT TRAIL RECORD
      * 2001.05.12  HLP   QN77332  ADD CURRENCY EDIT
      * 2023.09.10  PLN   QN48625  SUPPORT NEW TREATY YEAR
      * 2024.08.28  HLP   QN93173  REMOVE OBSOLETE BRANCH
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. DEDUP2L2.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2002-01-20.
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
           COPY DEDL04YJ.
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
       01  HV-LIABILITY-REF            PIC X(10).
       01  HV-CONTACT-EMAIL            PIC X(80).
       01  HV-DEDUCTIBLE-AMOUNT        PIC S9(11)V99 COMP-3.
       01  HV-EFFECTIVE-DATE           PIC 9(8).
       01  HV-UPDATED-TS               PIC X(26).
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT DEDUCTIBLE_NO, LIABILITY_REF, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT
                FROM QNM.LEVANT_LIABILITY_DEDUCTIBLE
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
      * THIS STEP LOADS THE LEVANT LIABILITY DEDUCTIBLE AHEAD OF THE AUDIT CUT-OFF
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'DEDUP2L2 OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2200-VALIDATE-LIABILITY-REF
           PERFORM 2300-VALIDATE-CONTACT-EMAIL
           PERFORM 2400-VALIDATE-DEDUCTIBLE-AMOUNT
           PERFORM 2500-VALIDATE-EFFECTIVE-DATE
           PERFORM 2600-VALIDATE-UPDATED-TS
           PERFORM 2700-VALIDATE-VESSEL-NAME
           PERFORM 2800-VALIDATE-SETTLEMENT-DATE
           PERFORM 2900-VALIDATE-CARGO-CLASS
           PERFORM 3000-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 3100-VALIDATE-STATUS-CODE
           PERFORM 3200-VALIDATE-PORT-OF-DISCHARGE
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE DEDL04YJ TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-DEDUCTIBLE-NO.
           IF DEDL-DEDUCTIBLE-NO = SPACES
              MOVE 'E961' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-LIABILITY-REF.
           IF DEDL-LIABILITY-REF = SPACES
              MOVE 'E227' TO WS-ERR-CODE
              MOVE 'LIABILITY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-CONTACT-EMAIL.
           IF DEDL-CONTACT-EMAIL = SPACES
              MOVE 'E302' TO WS-ERR-CODE
              MOVE 'CONTACT EMAIL IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-DEDUCTIBLE-AMOUNT.
           IF DEDL-DEDUCTIBLE-AMOUNT NOT NUMERIC
              MOVE ZERO TO DEDL-DEDUCTIBLE-AMOUNT
           END-IF
           IF DEDL-DEDUCTIBLE-AMOUNT < ZERO
              MOVE 'E448' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF DEDL-DEDUCTIBLE-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-EFFECTIVE-DATE.
           MOVE DEDL-EFFECTIVE-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E910' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EFFECTIVE DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-UPDATED-TS.
           IF DEDL-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO DEDL-UPDATED-TS
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-VESSEL-NAME.
           IF DEDL-VESSEL-NAME = SPACES
              MOVE 'E974' TO WS-ERR-CODE
              MOVE 'VESSEL NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-SETTLEMENT-DATE.
           MOVE DEDL-SETTLEMENT-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E777' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN SETTLEMENT DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-CARGO-CLASS.
           IF DEDL-CARGO-CLASS = SPACES
              MOVE 'E128' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE DEDL-CARGO-CLASS
              WHEN 'AAA' OR 'NOR' OR 'WAR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E666' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2900-EXIT.
           EXIT.

       3000-VALIDATE-GROSS-WEIGHT-KG.
           IF DEDL-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO DEDL-GROSS-WEIGHT-KG
           END-IF
           IF DEDL-GROSS-WEIGHT-KG < ZERO
              MOVE 'E590' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF DEDL-GROSS-WEIGHT-KG > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-STATUS-CODE.
           IF DEDL-STATUS-CODE = SPACES
              MOVE 'E258' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE DEDL-STATUS-CODE
              WHEN 'GBP' OR 'SRC' OR 'EUR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E930' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       3100-EXIT.
           EXIT.

       3200-VALIDATE-PORT-OF-DISCHARGE.
           IF DEDL-PORT-OF-DISCHARGE = SPACES
              MOVE 'E984' TO WS-ERR-CODE
              MOVE 'PORT OF DISCHARGE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3200-EXIT.
           EXIT.

       4000-COMPUTE-SPLIT2.
      * ROUND HALF UP PER FINANCE RULING
           COMPUTE WS-WORK-AMT ROUNDED =
               (DEDL-DEDUCTIBLE-AMOUNT * WS-RATE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E322' TO WS-ERR-CODE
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
       4000-EXIT.
           EXIT.

       4010-SQL-UPDATE.
           EXEC SQL
              UPDATE QNM.LEVANT_LIABILITY_DEDUCTIBLE
                 SET CONTACT_EMAIL = :HV-CONTACT-EMAIL,
                     UPDATED_TS = CURRENT TIMESTAMP
               WHERE DEDUCTIBLE_NO = :HV-DEDUCTIBLE-NO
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
              UPDATE QNM.LEVANT_LIABILITY_DEDUCTIBLE
                 SET CONTACT_EMAIL = :HV-CONTACT-EMAIL,
                     UPDATED_TS = CURRENT TIMESTAMP
               WHERE DEDUCTIBLE_NO = :HV-DEDUCTIBLE-NO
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

       4030-COMPUTE-SHARE8.
      * ROUND HALF UP PER FINANCE RULING
           COMPUTE WS-WORK-AMT ROUNDED =
               (DEDL-GROSS-WEIGHT-KG * WS-RATE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E440' TO WS-ERR-CODE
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
       4030-EXIT.
           EXIT.

       4040-COMPUTE-SPLIT6.
      * APPLY TREATY SHARE TO GROSS
           COMPUTE WS-WORK-AMT ROUNDED =
               (DEDL-GROSS-WEIGHT-KG * 1.0000) / 10000
               ON SIZE ERROR
                  MOVE 'E598' TO WS-ERR-CODE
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
       4040-EXIT.
           EXIT.

       4050-SQL-SELECT.
           EXEC SQL
              SELECT DEDUCTIBLE_NO, LIABILITY_REF, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT
                INTO :HV-DEDUCTIBLE-NO, :HV-LIABILITY-REF, :HV-CONTACT-EMAIL, :HV-DEDUCTIBLE-AMOUNT
                FROM QNM.LEVANT_LIABILITY_DEDUCTIBLE
               WHERE DEDUCTIBLE_NO = :HV-DEDUCTIBLE-NO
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

       4060-COMPUTE-SHARE6.
      * APPLY TREATY SHARE TO GROSS
           COMPUTE WS-WORK-AMT ROUNDED =
               (DEDL-GROSS-WEIGHT-KG * WS-RATE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E875' TO WS-ERR-CODE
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
           DISPLAY 'DEDUP2L2 SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'DEDUP2L2 RECORDS READ    ' WS-READ-CNT
           DISPLAY 'DEDUP2L2 RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'DEDUP2L2 ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
