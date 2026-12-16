      * ==================================================================
      * PROGRAM  : INSEX15L
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM FLAGS THE APAC1CARGO INSURED FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1995.03.18  AJS   QN68518  ADD CURRENCY EDIT
      * 1995.08.13  AJS   QN97350  SUPPORT NEW TREATY YEAR
      * 2012.07.01  MWC   QN37593  TUNE CURSOR FETCH
      * 2020.12.10  SJT   QN69794  SUPPORT NEW TREATY YEAR
      * 2020.12.18  PLN   QN43102  ADD AUDIT TRAIL RECORD
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. INSEX15L.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2002-02-06.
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
           COPY INSC05ZF.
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
       01  HV-INSURED-NO               PIC X(12).
       01  HV-CARGO-REF                PIC X(10).
       01  HV-TREATY-REF               PIC X(12).
       01  HV-CONTAINER-COUNT          PIC S9(9) COMP.
       01  HV-COUNTRY-CODE             PIC X(2).
       01  HV-TAX-AMOUNT               PIC S9(11)V99 COMP-3.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT INSURED_NO, CARGO_REF, TREATY_REF, CONTAINER_COUNT
                FROM QNM.APAC1CARGO_INSURED
               WHERE STATUS_CODE = 'N'
               ORDER BY INSURED_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP APPROVES THE APAC1CARGO INSURED FOR THE NIGHTLY CLOSE
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'INSEX15L OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-INSURED-NO
           PERFORM 2200-VALIDATE-CARGO-REF
           PERFORM 2300-VALIDATE-TREATY-REF
           PERFORM 2400-VALIDATE-CONTAINER-COUNT
           PERFORM 2500-VALIDATE-COUNTRY-CODE
           PERFORM 2600-VALIDATE-TAX-AMOUNT
           PERFORM 2700-VALIDATE-PORT-OF-LOADING
           PERFORM 2800-VALIDATE-APPROVED-FLAG
           PERFORM 2900-VALIDATE-VOYAGE-REF
           PERFORM 3000-VALIDATE-NET-AMOUNT
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE INSC05ZF TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-INSURED-NO.
           IF INSC-INSURED-NO = SPACES
              MOVE 'E792' TO WS-ERR-CODE
              MOVE 'INSURED NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-CARGO-REF.
           IF INSC-CARGO-REF = SPACES
              MOVE 'E725' TO WS-ERR-CODE
              MOVE 'CARGO REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-TREATY-REF.
           IF INSC-TREATY-REF = SPACES
              MOVE 'E585' TO WS-ERR-CODE
              MOVE 'TREATY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-CONTAINER-COUNT.
           IF INSC-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO INSC-CONTAINER-COUNT
           END-IF
           IF INSC-CONTAINER-COUNT < ZERO
              MOVE 'E375' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INSC-CONTAINER-COUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-COUNTRY-CODE.
           IF INSC-COUNTRY-CODE = SPACES
              MOVE 'E770' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE INSC-COUNTRY-CODE
              WHEN 'AAA' OR 'SRC' OR 'XOL'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E684' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2500-EXIT.
           EXIT.

       2600-VALIDATE-TAX-AMOUNT.
           IF INSC-TAX-AMOUNT NOT NUMERIC
              MOVE ZERO TO INSC-TAX-AMOUNT
           END-IF
           IF INSC-TAX-AMOUNT < ZERO
              MOVE 'E200' TO WS-ERR-CODE
              MOVE 'TAX AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INSC-TAX-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-PORT-OF-LOADING.
           IF INSC-PORT-OF-LOADING = SPACES
              MOVE 'E490' TO WS-ERR-CODE
              MOVE 'PORT OF LOADING IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-APPROVED-FLAG.
           IF INSC-APPROVED-FLAG NOT = 'Y' AND INSC-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO INSC-APPROVED-FLAG
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-VOYAGE-REF.
           IF INSC-VOYAGE-REF = SPACES
              MOVE 'E611' TO WS-ERR-CODE
              MOVE 'VOYAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-NET-AMOUNT.
           IF INSC-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO INSC-NET-AMOUNT
           END-IF
           IF INSC-NET-AMOUNT < ZERO
              MOVE 'E659' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INSC-NET-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       4000-SQL-INSERT.
           EXEC SQL
              INSERT INTO QNM.APAC1CARGO_INSURED (INSURED_NO, CARGO_REF, TREATY_REF, CONTAINER_COUNT)
              VALUES (:HV-INSURED-NO, :HV-CARGO-REF, :HV-TREATY-REF, :HV-CONTAINER-COUNT)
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

       4010-COMPUTE-TAX4.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (INSC-TAX-AMOUNT * WS-SHARE-PCT) / 10000
               ON SIZE ERROR
                  MOVE 'E991' TO WS-ERR-CODE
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
       4010-EXIT.
           EXIT.

       4020-SQL-UPDATE.
           EXEC SQL
              UPDATE QNM.APAC1CARGO_INSURED
                 SET TREATY_REF = :HV-TREATY-REF,
                     UPDATED_TS = CURRENT TIMESTAMP
               WHERE INSURED_NO = :HV-INSURED-NO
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

       4030-SQL-SELECT.
           EXEC SQL
              SELECT INSURED_NO, CARGO_REF, TREATY_REF, CONTAINER_COUNT
                INTO :HV-INSURED-NO, :HV-CARGO-REF, :HV-TREATY-REF, :HV-CONTAINER-COUNT
                FROM QNM.APAC1CARGO_INSURED
               WHERE INSURED_NO = :HV-INSURED-NO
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

       4040-VALIDATE-PORT-OF-LOADING.
           IF INSC-PORT-OF-LOADING = SPACES
              MOVE 'E626' TO WS-ERR-CODE
              MOVE 'PORT OF LOADING IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4040-EXIT.
           EXIT.

       4050-VALIDATE-NET-AMOUNT.
           IF INSC-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO INSC-NET-AMOUNT
           END-IF
           IF INSC-NET-AMOUNT < ZERO
              MOVE 'E289' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INSC-NET-AMOUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4050-EXIT.
           EXIT.

       4060-VALIDATE-TAX-AMOUNT.
           IF INSC-TAX-AMOUNT NOT NUMERIC
              MOVE ZERO TO INSC-TAX-AMOUNT
           END-IF
           IF INSC-TAX-AMOUNT < ZERO
              MOVE 'E271' TO WS-ERR-CODE
              MOVE 'TAX AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INSC-TAX-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4060-EXIT.
           EXIT.

       4070-VALIDATE-CONTAINER-COUNT.
           IF INSC-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO INSC-CONTAINER-COUNT
           END-IF
           IF INSC-CONTAINER-COUNT < ZERO
              MOVE 'E333' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INSC-CONTAINER-COUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       4070-EXIT.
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
           DISPLAY 'INSEX15L SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'INSEX15L RECORDS READ    ' WS-READ-CNT
           DISPLAY 'INSEX15L RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'INSEX15L ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
