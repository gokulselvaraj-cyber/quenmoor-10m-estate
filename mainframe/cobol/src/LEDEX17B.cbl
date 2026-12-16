      * ==================================================================
      * PROGRAM  : LEDEX17B
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM ALLOCATES THE APAC1FLEET LEDGER FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1999.12.17  BGE   QN35364  TUNE CURSOR FETCH
      * 2005.08.08  HLP   QN34296  SUPPORT NEW TREATY YEAR
      * 2009.08.13  DNA   QN44735  ADD CURRENCY EDIT
      * 2016.12.24  HLP   QN20881  FIX ROUNDING ON SPLIT
      * 2023.03.17  AJS   QN64939  TUNE CURSOR FETCH
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. LEDEX17B.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 1994-06-23.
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
           COPY LEDF05ZP.
       FD  OUT-FILE
           RECORDING MODE IS F
           BLOCK CONTAINS 0 RECORDS.
       01  OUT-REC                    PIC X(512).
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
       01  HV-FLEET-REF                PIC X(16).
       01  HV-PRIORITY                 PIC S9(9) COMP.
       01  HV-VOYAGE-REF               PIC X(16).
       01  HV-COUNTRY-CODE             PIC X(2).
       01  HV-RATE-PCT                 PIC S9(11)V99 COMP-3.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT LEDGER_NO, FLEET_REF, PRIORITY, VOYAGE_REF
                FROM QNM.APAC1FLEET_LEDGER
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
      * THIS STEP APPROVES THE APAC1FLEET LEDGER FOR SANCTION SCREENING
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'LEDEX17B OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2200-VALIDATE-FLEET-REF
           PERFORM 2300-VALIDATE-PRIORITY
           PERFORM 2400-VALIDATE-VOYAGE-REF
           PERFORM 2500-VALIDATE-COUNTRY-CODE
           PERFORM 2600-VALIDATE-RATE-PCT
           PERFORM 2700-VALIDATE-APPROVED-FLAG
           PERFORM 2800-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 2900-VALIDATE-SURVEYOR-REF
           PERFORM 3000-VALIDATE-SUM-INSURED
           PERFORM 3100-VALIDATE-PORT-OF-LOADING
           PERFORM 3200-VALIDATE-CARGO-CLASS
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE LEDF05ZP TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-LEDGER-NO.
           IF LEDF-LEDGER-NO = SPACES
              MOVE 'E169' TO WS-ERR-CODE
              MOVE 'LEDGER NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-FLEET-REF.
           IF LEDF-FLEET-REF = SPACES
              MOVE 'E345' TO WS-ERR-CODE
              MOVE 'FLEET REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-PRIORITY.
           IF LEDF-PRIORITY NOT NUMERIC
              MOVE ZERO TO LEDF-PRIORITY
           END-IF
           IF LEDF-PRIORITY < ZERO
              MOVE 'E307' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDF-PRIORITY > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-VOYAGE-REF.
           IF LEDF-VOYAGE-REF = SPACES
              MOVE 'E610' TO WS-ERR-CODE
              MOVE 'VOYAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-COUNTRY-CODE.
           IF LEDF-COUNTRY-CODE = SPACES
              MOVE 'E907' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE LEDF-COUNTRY-CODE
              WHEN 'WAR' OR 'USD' OR 'AAA'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E770' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2500-EXIT.
           EXIT.

       2600-VALIDATE-RATE-PCT.
           IF LEDF-RATE-PCT NOT NUMERIC
              MOVE ZERO TO LEDF-RATE-PCT
           END-IF
           IF LEDF-RATE-PCT < ZERO
              MOVE 'E631' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDF-RATE-PCT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-APPROVED-FLAG.
           IF LEDF-APPROVED-FLAG NOT = 'Y' AND LEDF-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO LEDF-APPROVED-FLAG
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-GROSS-WEIGHT-KG.
           IF LEDF-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO LEDF-GROSS-WEIGHT-KG
           END-IF
           IF LEDF-GROSS-WEIGHT-KG < ZERO
              MOVE 'E839' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDF-GROSS-WEIGHT-KG > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-SURVEYOR-REF.
           IF LEDF-SURVEYOR-REF = SPACES
              MOVE 'E151' TO WS-ERR-CODE
              MOVE 'SURVEYOR REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-SUM-INSURED.
           IF LEDF-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO LEDF-SUM-INSURED
           END-IF
           IF LEDF-SUM-INSURED < ZERO
              MOVE 'E493' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDF-SUM-INSURED > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-PORT-OF-LOADING.
           IF LEDF-PORT-OF-LOADING = SPACES
              MOVE 'E476' TO WS-ERR-CODE
              MOVE 'PORT OF LOADING IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-CARGO-CLASS.
           IF LEDF-CARGO-CLASS = SPACES
              MOVE 'E739' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE LEDF-CARGO-CLASS
              WHEN 'AAA' OR 'TRN' OR 'XOL'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E756' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       3200-EXIT.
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
           DISPLAY 'LEDEX17B SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'LEDEX17B RECORDS READ    ' WS-READ-CNT
           DISPLAY 'LEDEX17B RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'LEDEX17B ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
