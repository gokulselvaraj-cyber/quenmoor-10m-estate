      * ==================================================================
      * PROGRAM  : RECUP0SG
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM APPROVES THE BALTIC PROJECT RECOVERY FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1996.10.23  RKM   QN67476  REMOVE OBSOLETE BRANCH
      * 2014.03.20  HLP   QN37177  SUPPORT NEW TREATY YEAR
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. RECUP0SG.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2021-01-24.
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
           COPY RECP04BK.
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
       01  HV-RECOVERY-NO              PIC X(12).
       01  HV-PROJECT-REF              PIC X(16).
       01  HV-GROSS-WEIGHT-KG          PIC S9(11)V99 COMP-3.
       01  HV-SURVEYOR-REF             PIC X(12).
       01  HV-APPROVED-FLAG            PIC X.
       01  HV-QUANTITY                 PIC S9(9) COMP.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT RECOVERY_NO, PROJECT_REF, GROSS_WEIGHT_KG, SURVEYOR_REF
                FROM QNM.BALTIC_PROJECT_RECOVERY
               WHERE STATUS_CODE = 'N'
               ORDER BY RECOVERY_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP LOADS THE BALTIC PROJECT RECOVERY ONCE THE TREATY YEAR ROLLS OVER
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'RECUP0SG OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-RECOVERY-NO
           PERFORM 2200-VALIDATE-PROJECT-REF
           PERFORM 2300-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 2400-VALIDATE-SURVEYOR-REF
           PERFORM 2500-VALIDATE-APPROVED-FLAG
           PERFORM 2600-VALIDATE-QUANTITY
           PERFORM 2700-VALIDATE-TAX-AMOUNT
           PERFORM 2800-VALIDATE-UPDATED-TS
           PERFORM 2900-VALIDATE-EXPIRY-DATE
           PERFORM 3000-VALIDATE-INSURED-NAME
           PERFORM 3100-VALIDATE-SUM-INSURED
           PERFORM 3200-VALIDATE-CURRENCY-CODE
           PERFORM 3300-VALIDATE-COUNTRY-CODE
           PERFORM 3400-VALIDATE-CANCELLED-FLAG
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE RECP04BK TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-RECOVERY-NO.
           IF RECP-RECOVERY-NO = SPACES
              MOVE 'E282' TO WS-ERR-CODE
              MOVE 'RECOVERY NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-PROJECT-REF.
           IF RECP-PROJECT-REF = SPACES
              MOVE 'E706' TO WS-ERR-CODE
              MOVE 'PROJECT REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-GROSS-WEIGHT-KG.
           IF RECP-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO RECP-GROSS-WEIGHT-KG
           END-IF
           IF RECP-GROSS-WEIGHT-KG < ZERO
              MOVE 'E728' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF RECP-GROSS-WEIGHT-KG > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-SURVEYOR-REF.
           IF RECP-SURVEYOR-REF = SPACES
              MOVE 'E792' TO WS-ERR-CODE
              MOVE 'SURVEYOR REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-APPROVED-FLAG.
           IF RECP-APPROVED-FLAG NOT = 'Y' AND RECP-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO RECP-APPROVED-FLAG
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-QUANTITY.
           IF RECP-QUANTITY NOT NUMERIC
              MOVE ZERO TO RECP-QUANTITY
           END-IF
           IF RECP-QUANTITY < ZERO
              MOVE 'E839' TO WS-ERR-CODE
              MOVE 'QUANTITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF RECP-QUANTITY > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-TAX-AMOUNT.
           IF RECP-TAX-AMOUNT NOT NUMERIC
              MOVE ZERO TO RECP-TAX-AMOUNT
           END-IF
           IF RECP-TAX-AMOUNT < ZERO
              MOVE 'E358' TO WS-ERR-CODE
              MOVE 'TAX AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF RECP-TAX-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-UPDATED-TS.
           IF RECP-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO RECP-UPDATED-TS
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-EXPIRY-DATE.
           MOVE RECP-EXPIRY-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E197' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EXPIRY DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-INSURED-NAME.
           IF RECP-INSURED-NAME = SPACES
              MOVE 'E153' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-SUM-INSURED.
           IF RECP-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO RECP-SUM-INSURED
           END-IF
           IF RECP-SUM-INSURED < ZERO
              MOVE 'E416' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF RECP-SUM-INSURED > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-CURRENCY-CODE.
           IF RECP-CURRENCY-CODE = SPACES
              MOVE 'E946' TO WS-ERR-CODE
              MOVE 'CURRENCY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE RECP-CURRENCY-CODE
              WHEN 'GBP' OR 'EUR' OR 'USD'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E725' TO WS-ERR-CODE
                 MOVE 'INVALID CURRENCY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       3200-EXIT.
           EXIT.

       3300-VALIDATE-COUNTRY-CODE.
           IF RECP-COUNTRY-CODE = SPACES
              MOVE 'E943' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE RECP-COUNTRY-CODE
              WHEN 'NOR' OR 'TRN' OR 'XOL'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E829' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       3300-EXIT.
           EXIT.

       3400-VALIDATE-CANCELLED-FLAG.
           IF RECP-CANCELLED-FLAG NOT = 'Y' AND RECP-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO RECP-CANCELLED-FLAG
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
           DISPLAY 'RECUP0SG SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'RECUP0SG RECORDS READ    ' WS-READ-CNT
           DISPLAY 'RECUP0SG RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'RECUP0SG ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
