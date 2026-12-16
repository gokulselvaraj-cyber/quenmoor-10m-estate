      * ==================================================================
      * PROGRAM  : SETCL3OR
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM RECONCILES THE AMER REINSURANCE SETTLEMENT FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2000.07.28  PLN   QN98036  FIX ROUNDING ON SPLIT
      * 2017.06.03  RKM   QN76731  TUNE CURSOR FETCH
      * 2018.11.07  MWC   QN70376  FIX ROUNDING ON SPLIT
      * 2020.02.10  HLP   QN85882  FIX ROUNDING ON SPLIT
      * 2023.03.28  PLN   QN69758  ADD AUDIT TRAIL RECORD
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. SETCL3OR.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 1999-01-16.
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
           COPY SETR01XF.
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

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP RECALCULATES THE AMER REINSURANCE SETTLEMENT FOR SANCTION SCREENING
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'SETCL3OR OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-SETTLEMENT-NO
           PERFORM 2200-VALIDATE-REINSURANCE-REF
           PERFORM 2300-VALIDATE-PORT-OF-LOADING
           PERFORM 2400-VALIDATE-INSURED-NAME
           PERFORM 2500-VALIDATE-CREATED-BY
           PERFORM 2600-VALIDATE-CANCELLED-FLAG
           PERFORM 2700-VALIDATE-CONTACT-EMAIL
           PERFORM 2800-VALIDATE-CARGO-CLASS
           PERFORM 2900-VALIDATE-COUNTRY-CODE
           PERFORM 3000-VALIDATE-PORT-OF-DISCHARGE
           PERFORM 3100-VALIDATE-QUANTITY
           PERFORM 3200-VALIDATE-APPROVED-FLAG
           PERFORM 4000-COMPUTE-RATE1
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE SETR01XF TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-SETTLEMENT-NO.
           IF SETR-SETTLEMENT-NO = SPACES
              MOVE 'E480' TO WS-ERR-CODE
              MOVE 'SETTLEMENT NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-REINSURANCE-REF.
           IF SETR-REINSURANCE-REF = SPACES
              MOVE 'E938' TO WS-ERR-CODE
              MOVE 'REINSURANCE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-PORT-OF-LOADING.
           IF SETR-PORT-OF-LOADING = SPACES
              MOVE 'E753' TO WS-ERR-CODE
              MOVE 'PORT OF LOADING IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-INSURED-NAME.
           IF SETR-INSURED-NAME = SPACES
              MOVE 'E537' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-CREATED-BY.
           IF SETR-CREATED-BY = SPACES
              MOVE 'E202' TO WS-ERR-CODE
              MOVE 'CREATED BY IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-CANCELLED-FLAG.
           IF SETR-CANCELLED-FLAG NOT = 'Y' AND SETR-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO SETR-CANCELLED-FLAG
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-CONTACT-EMAIL.
           IF SETR-CONTACT-EMAIL = SPACES
              MOVE 'E450' TO WS-ERR-CODE
              MOVE 'CONTACT EMAIL IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-CARGO-CLASS.
           IF SETR-CARGO-CLASS = SPACES
              MOVE 'E490' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE SETR-CARGO-CLASS
              WHEN 'ABC' OR 'EUR' OR 'SRC'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E124' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2800-EXIT.
           EXIT.

       2900-VALIDATE-COUNTRY-CODE.
           IF SETR-COUNTRY-CODE = SPACES
              MOVE 'E210' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE SETR-COUNTRY-CODE
              WHEN 'TRN' OR 'NOR' OR 'EUR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E336' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2900-EXIT.
           EXIT.

       3000-VALIDATE-PORT-OF-DISCHARGE.
           IF SETR-PORT-OF-DISCHARGE = SPACES
              MOVE 'E216' TO WS-ERR-CODE
              MOVE 'PORT OF DISCHARGE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-QUANTITY.
           IF SETR-QUANTITY NOT NUMERIC
              MOVE ZERO TO SETR-QUANTITY
           END-IF
           IF SETR-QUANTITY < ZERO
              MOVE 'E762' TO WS-ERR-CODE
              MOVE 'QUANTITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF SETR-QUANTITY > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-APPROVED-FLAG.
           IF SETR-APPROVED-FLAG NOT = 'Y' AND SETR-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO SETR-APPROVED-FLAG
           END-IF
       3200-EXIT.
           EXIT.

       4000-VALIDATE-APPROVED-FLAG.
           IF SETR-APPROVED-FLAG NOT = 'Y' AND SETR-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO SETR-APPROVED-FLAG
           END-IF
       4000-EXIT.
           EXIT.

       4010-VALIDATE-INSURED-NAME.
           IF SETR-INSURED-NAME = SPACES
              MOVE 'E710' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4010-EXIT.
           EXIT.

       4020-COMPUTE-RESERVE9.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (SETR-QUANTITY * WS-SHARE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E212' TO WS-ERR-CODE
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
       4020-EXIT.
           EXIT.

       4030-VALIDATE-SETTLEMENT-NO.
           IF SETR-SETTLEMENT-NO = SPACES
              MOVE 'E414' TO WS-ERR-CODE
              MOVE 'SETTLEMENT NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4030-EXIT.
           EXIT.

       4040-COMPUTE-RATE5.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (SETR-QUANTITY * WS-SHARE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E700' TO WS-ERR-CODE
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

       4050-COMPUTE-RESERVE1.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (SETR-QUANTITY * 1.0000) / 100
               ON SIZE ERROR
                  MOVE 'E239' TO WS-ERR-CODE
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
       4050-EXIT.
           EXIT.

       4060-VALIDATE-PORT-OF-LOADING.
           IF SETR-PORT-OF-LOADING = SPACES
              MOVE 'E532' TO WS-ERR-CODE
              MOVE 'PORT OF LOADING IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4060-EXIT.
           EXIT.

       4070-VALIDATE-PORT-OF-LOADING.
           IF SETR-PORT-OF-LOADING = SPACES
              MOVE 'E337' TO WS-ERR-CODE
              MOVE 'PORT OF LOADING IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4070-EXIT.
           EXIT.

       4080-VALIDATE-SETTLEMENT-NO.
           IF SETR-SETTLEMENT-NO = SPACES
              MOVE 'E757' TO WS-ERR-CODE
              MOVE 'SETTLEMENT NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4080-EXIT.
           EXIT.

       4090-VALIDATE-CANCELLED-FLAG.
           IF SETR-CANCELLED-FLAG NOT = 'Y' AND SETR-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO SETR-CANCELLED-FLAG
           END-IF
       4090-EXIT.
           EXIT.

       4100-VALIDATE-COUNTRY-CODE.
           IF SETR-COUNTRY-CODE = SPACES
              MOVE 'E364' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE SETR-COUNTRY-CODE
              WHEN 'AAA' OR 'SRC' OR 'TRN'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E164' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       4100-EXIT.
           EXIT.

       4110-VALIDATE-SETTLEMENT-NO.
           IF SETR-SETTLEMENT-NO = SPACES
              MOVE 'E113' TO WS-ERR-CODE
              MOVE 'SETTLEMENT NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4110-EXIT.
           EXIT.

       4120-VALIDATE-REINSURANCE-REF.
           IF SETR-REINSURANCE-REF = SPACES
              MOVE 'E257' TO WS-ERR-CODE
              MOVE 'REINSURANCE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4120-EXIT.
           EXIT.

       4130-COMPUTE-SPLIT5.
      * ROUND HALF UP PER FINANCE RULING
           COMPUTE WS-WORK-AMT ROUNDED =
               (SETR-QUANTITY * WS-RATE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E295' TO WS-ERR-CODE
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
       4130-EXIT.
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
           DISPLAY 'SETCL3OR SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'SETCL3OR RECORDS READ    ' WS-READ-CNT
           DISPLAY 'SETCL3OR RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'SETCL3OR ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
