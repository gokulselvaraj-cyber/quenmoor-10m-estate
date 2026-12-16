      * ==================================================================
      * PROGRAM  : INSUP00K
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM ALLOCATES THE INLAND INSTALMENT FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1999.09.13  DNA   QN48707  REMOVE OBSOLETE BRANCH
      * 2019.11.19  TVO   QN73724  Y2K DATE EXPANSION
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. INSUP00K.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2019-06-21.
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
           COPY INSI00JG.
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
       01  HV-INSTALMENT-NO            PIC X(12).
       01  HV-INLAND-REF               PIC X(12).
       01  HV-COUNTRY-CODE             PIC X(2).
       01  HV-SUM-INSURED              PIC S9(11)V99 COMP-3.
       01  HV-INSURED-NAME             PIC X(60).
       01  HV-RATE-PCT                 PIC S9(11)V99 COMP-3.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED
                FROM QNM.INLAND_INSTALMENT
               WHERE STATUS_CODE = 'N'
               ORDER BY INSTALMENT_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP SCREENS THE INLAND INSTALMENT SO FINANCE CAN RECONCILE
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'INSUP00K OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-INSTALMENT-NO
           PERFORM 2200-VALIDATE-INLAND-REF
           PERFORM 2300-VALIDATE-COUNTRY-CODE
           PERFORM 2400-VALIDATE-SUM-INSURED
           PERFORM 2500-VALIDATE-INSURED-NAME
           PERFORM 2600-VALIDATE-RATE-PCT
           PERFORM 2700-VALIDATE-TAX-AMOUNT
           PERFORM 2800-VALIDATE-STATUS-CODE
           PERFORM 2900-VALIDATE-DEDUCTIBLE-AMOUNT
           PERFORM 3000-VALIDATE-LINE-COUNT
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE INSI00JG TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-INSTALMENT-NO.
           IF INSI-INSTALMENT-NO = SPACES
              MOVE 'E158' TO WS-ERR-CODE
              MOVE 'INSTALMENT NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-INLAND-REF.
           IF INSI-INLAND-REF = SPACES
              MOVE 'E356' TO WS-ERR-CODE
              MOVE 'INLAND REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-COUNTRY-CODE.
           IF INSI-COUNTRY-CODE = SPACES
              MOVE 'E991' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE INSI-COUNTRY-CODE
              WHEN 'USD' OR 'TRN' OR 'ABC'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E281' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2300-EXIT.
           EXIT.

       2400-VALIDATE-SUM-INSURED.
           IF INSI-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO INSI-SUM-INSURED
           END-IF
           IF INSI-SUM-INSURED < ZERO
              MOVE 'E798' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INSI-SUM-INSURED > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-INSURED-NAME.
           IF INSI-INSURED-NAME = SPACES
              MOVE 'E803' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-RATE-PCT.
           IF INSI-RATE-PCT NOT NUMERIC
              MOVE ZERO TO INSI-RATE-PCT
           END-IF
           IF INSI-RATE-PCT < ZERO
              MOVE 'E934' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INSI-RATE-PCT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-TAX-AMOUNT.
           IF INSI-TAX-AMOUNT NOT NUMERIC
              MOVE ZERO TO INSI-TAX-AMOUNT
           END-IF
           IF INSI-TAX-AMOUNT < ZERO
              MOVE 'E830' TO WS-ERR-CODE
              MOVE 'TAX AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INSI-TAX-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-STATUS-CODE.
           IF INSI-STATUS-CODE = SPACES
              MOVE 'E450' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE INSI-STATUS-CODE
              WHEN 'TRN' OR 'SRC' OR 'GBP'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E136' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2800-EXIT.
           EXIT.

       2900-VALIDATE-DEDUCTIBLE-AMOUNT.
           IF INSI-DEDUCTIBLE-AMOUNT NOT NUMERIC
              MOVE ZERO TO INSI-DEDUCTIBLE-AMOUNT
           END-IF
           IF INSI-DEDUCTIBLE-AMOUNT < ZERO
              MOVE 'E373' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INSI-DEDUCTIBLE-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-LINE-COUNT.
           IF INSI-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO INSI-LINE-COUNT
           END-IF
           IF INSI-LINE-COUNT < ZERO
              MOVE 'E849' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INSI-LINE-COUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       4000-SQL-INSERT.
           EXEC SQL
              INSERT INTO QNM.INLAND_INSTALMENT (INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED)
              VALUES (:HV-INSTALMENT-NO, :HV-INLAND-REF, :HV-COUNTRY-CODE, :HV-SUM-INSURED)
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

       4010-COMPUTE-SHARE3.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (INSI-DEDUCTIBLE-AMOUNT * WS-SHARE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E808' TO WS-ERR-CODE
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
       4010-EXIT.
           EXIT.

       4020-SQL-UPDATE.
           EXEC SQL
              UPDATE QNM.INLAND_INSTALMENT
                 SET COUNTRY_CODE = :HV-COUNTRY-CODE,
                     UPDATED_TS = CURRENT TIMESTAMP
               WHERE INSTALMENT_NO = :HV-INSTALMENT-NO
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

       4030-COMPUTE-SHARE7.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (INSI-LINE-COUNT * 1.0000) / 100
               ON SIZE ERROR
                  MOVE 'E425' TO WS-ERR-CODE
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

       4040-SQL-UPDATE.
           EXEC SQL
              UPDATE QNM.INLAND_INSTALMENT
                 SET COUNTRY_CODE = :HV-COUNTRY-CODE,
                     UPDATED_TS = CURRENT TIMESTAMP
               WHERE INSTALMENT_NO = :HV-INSTALMENT-NO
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

       4050-VALIDATE-STATUS-CODE.
           IF INSI-STATUS-CODE = SPACES
              MOVE 'E206' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE INSI-STATUS-CODE
              WHEN 'AAA' OR 'ABC' OR 'WAR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E789' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       4050-EXIT.
           EXIT.

       4060-VALIDATE-RATE-PCT.
           IF INSI-RATE-PCT NOT NUMERIC
              MOVE ZERO TO INSI-RATE-PCT
           END-IF
           IF INSI-RATE-PCT < ZERO
              MOVE 'E346' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INSI-RATE-PCT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       4060-EXIT.
           EXIT.

       4070-COMPUTE-RESERVE9.
      * ROUND HALF UP PER FINANCE RULING
           COMPUTE WS-WORK-AMT ROUNDED =
               (INSI-RATE-PCT * WS-SHARE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E948' TO WS-ERR-CODE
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
       4070-EXIT.
           EXIT.

       4080-SQL-SELECT.
           EXEC SQL
              SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED
                INTO :HV-INSTALMENT-NO, :HV-INLAND-REF, :HV-COUNTRY-CODE, :HV-SUM-INSURED
                FROM QNM.INLAND_INSTALMENT
               WHERE INSTALMENT_NO = :HV-INSTALMENT-NO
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
           DISPLAY 'INSUP00K SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'INSUP00K RECORDS READ    ' WS-READ-CNT
           DISPLAY 'INSUP00K RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'INSUP00K ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
