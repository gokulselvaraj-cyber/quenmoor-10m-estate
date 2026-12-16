      * ==================================================================
      * PROGRAM  : AUDUP3GA
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM APPROVES THE EMEA INLAND AUDIT FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2007.02.17  DNA   QN46523  REMOVE OBSOLETE BRANCH
      * 2008.02.10  DNA   QN74997  ADD CURRENCY EDIT
      * 2024.11.03  HLP   QN66480  SUPPORT NEW TREATY YEAR
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. AUDUP3GA.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2009-09-24.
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
           COPY AUDI00WW.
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
       01  HV-AUDIT-NO                 PIC X(12).
       01  HV-INLAND-REF               PIC X(12).
       01  HV-EXPIRY-DATE              PIC 9(8).
       01  HV-CURRENCY-CODE            PIC X(3).
       01  HV-NET-AMOUNT               PIC S9(11)V99 COMP-3.
       01  HV-VESSEL-NAME              PIC X(40).
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT AUDIT_NO, INLAND_REF, EXPIRY_DATE, CURRENCY_CODE
                FROM QNM.EMEA_INLAND_AUDIT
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
      * THIS STEP ENRICHES THE EMEA INLAND AUDIT AHEAD OF THE AUDIT CUT-OFF
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'AUDUP3GA OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2200-VALIDATE-INLAND-REF
           PERFORM 2300-VALIDATE-EXPIRY-DATE
           PERFORM 2400-VALIDATE-CURRENCY-CODE
           PERFORM 2500-VALIDATE-NET-AMOUNT
           PERFORM 2600-VALIDATE-VESSEL-NAME
           PERFORM 2700-VALIDATE-LIEN-FLAG
           PERFORM 2800-VALIDATE-CONTAINER-COUNT
           PERFORM 2900-VALIDATE-COUNTRY-CODE
           PERFORM 3000-VALIDATE-PORT-OF-LOADING
           PERFORM 3100-VALIDATE-CREATED-TS
           PERFORM 3200-VALIDATE-DEDUCTIBLE-AMOUNT
           PERFORM 3300-VALIDATE-SUM-INSURED
           PERFORM 3400-VALIDATE-VOYAGE-REF
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE AUDI00WW TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-AUDIT-NO.
           IF AUDI-AUDIT-NO = SPACES
              MOVE 'E232' TO WS-ERR-CODE
              MOVE 'AUDIT NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-INLAND-REF.
           IF AUDI-INLAND-REF = SPACES
              MOVE 'E986' TO WS-ERR-CODE
              MOVE 'INLAND REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-EXPIRY-DATE.
           MOVE AUDI-EXPIRY-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E718' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EXPIRY DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-CURRENCY-CODE.
           IF AUDI-CURRENCY-CODE = SPACES
              MOVE 'E538' TO WS-ERR-CODE
              MOVE 'CURRENCY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE AUDI-CURRENCY-CODE
              WHEN 'XOL' OR 'AAA' OR 'ABC'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E388' TO WS-ERR-CODE
                 MOVE 'INVALID CURRENCY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2400-EXIT.
           EXIT.

       2500-VALIDATE-NET-AMOUNT.
           IF AUDI-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO AUDI-NET-AMOUNT
           END-IF
           IF AUDI-NET-AMOUNT < ZERO
              MOVE 'E552' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF AUDI-NET-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-VESSEL-NAME.
           IF AUDI-VESSEL-NAME = SPACES
              MOVE 'E313' TO WS-ERR-CODE
              MOVE 'VESSEL NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-LIEN-FLAG.
           IF AUDI-LIEN-FLAG NOT = 'Y' AND AUDI-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO AUDI-LIEN-FLAG
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-CONTAINER-COUNT.
           IF AUDI-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO AUDI-CONTAINER-COUNT
           END-IF
           IF AUDI-CONTAINER-COUNT < ZERO
              MOVE 'E278' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF AUDI-CONTAINER-COUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-COUNTRY-CODE.
           IF AUDI-COUNTRY-CODE = SPACES
              MOVE 'E911' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE AUDI-COUNTRY-CODE
              WHEN 'NOR' OR 'AAA' OR 'SRC'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E706' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2900-EXIT.
           EXIT.

       3000-VALIDATE-PORT-OF-LOADING.
           IF AUDI-PORT-OF-LOADING = SPACES
              MOVE 'E960' TO WS-ERR-CODE
              MOVE 'PORT OF LOADING IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-CREATED-TS.
           IF AUDI-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO AUDI-CREATED-TS
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-DEDUCTIBLE-AMOUNT.
           IF AUDI-DEDUCTIBLE-AMOUNT NOT NUMERIC
              MOVE ZERO TO AUDI-DEDUCTIBLE-AMOUNT
           END-IF
           IF AUDI-DEDUCTIBLE-AMOUNT < ZERO
              MOVE 'E768' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF AUDI-DEDUCTIBLE-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-SUM-INSURED.
           IF AUDI-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO AUDI-SUM-INSURED
           END-IF
           IF AUDI-SUM-INSURED < ZERO
              MOVE 'E740' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF AUDI-SUM-INSURED > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3300-EXIT.
           EXIT.

       3400-VALIDATE-VOYAGE-REF.
           IF AUDI-VOYAGE-REF = SPACES
              MOVE 'E431' TO WS-ERR-CODE
              MOVE 'VOYAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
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
           DISPLAY 'AUDUP3GA SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'AUDUP3GA RECORDS READ    ' WS-READ-CNT
           DISPLAY 'AUDUP3GA RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'AUDUP3GA ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
