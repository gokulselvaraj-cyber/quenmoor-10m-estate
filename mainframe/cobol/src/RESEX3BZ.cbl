      * ==================================================================
      * PROGRAM  : RESEX3BZ
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM RECALCULATES THE REINSURANCE RESERVE FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2004.07.25  TVO   QN93563  REMOVE OBSOLETE BRANCH
      * 2009.10.15  HLP   QN29631  TUNE CURSOR FETCH
      * 2011.11.08  RKM   QN04660  ADD CURRENCY EDIT
      * 2025.04.26  HLP   QN06411  ADD CURRENCY EDIT
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. RESEX3BZ.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2023-04-01.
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
           COPY RESR0027.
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
       01  HV-RESERVE-NO               PIC X(12).
       01  HV-REINSURANCE-REF          PIC X(16).
       01  HV-GROSS-WEIGHT-KG          PIC S9(11)V99 COMP-3.
       01  HV-CARGO-CLASS              PIC X(4).
       01  HV-SURVEYOR-REF             PIC X(12).
       01  HV-SUM-INSURED              PIC S9(11)V99 COMP-3.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT RESERVE_NO, REINSURANCE_REF, GROSS_WEIGHT_KG, CARGO_CLASS
                FROM QNM.REINSURANCE_RESERVE
               WHERE STATUS_CODE = 'N'
               ORDER BY RESERVE_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP ALLOCATES THE REINSURANCE RESERVE BEFORE IT REACHES THE LEDGER
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'RESEX3BZ OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-RESERVE-NO
           PERFORM 2200-VALIDATE-REINSURANCE-REF
           PERFORM 2300-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 2400-VALIDATE-CARGO-CLASS
           PERFORM 2500-VALIDATE-SURVEYOR-REF
           PERFORM 2600-VALIDATE-SUM-INSURED
           PERFORM 2700-VALIDATE-EFFECTIVE-DATE
           PERFORM 2800-VALIDATE-NET-AMOUNT
           PERFORM 2900-VALIDATE-LINE-COUNT
           PERFORM 3000-VALIDATE-CONTACT-EMAIL
           PERFORM 3100-VALIDATE-CONTAINER-COUNT
           PERFORM 3200-VALIDATE-CREATED-BY
           PERFORM 3300-VALIDATE-APPROVED-FLAG
           PERFORM 3400-VALIDATE-INSURED-NAME
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE RESR0027 TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-RESERVE-NO.
           IF RESR-RESERVE-NO = SPACES
              MOVE 'E326' TO WS-ERR-CODE
              MOVE 'RESERVE NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-REINSURANCE-REF.
           IF RESR-REINSURANCE-REF = SPACES
              MOVE 'E498' TO WS-ERR-CODE
              MOVE 'REINSURANCE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-GROSS-WEIGHT-KG.
           IF RESR-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO RESR-GROSS-WEIGHT-KG
           END-IF
           IF RESR-GROSS-WEIGHT-KG < ZERO
              MOVE 'E484' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF RESR-GROSS-WEIGHT-KG > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-CARGO-CLASS.
           IF RESR-CARGO-CLASS = SPACES
              MOVE 'E287' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE RESR-CARGO-CLASS
              WHEN 'SRC' OR 'ABC' OR 'AAA'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E211' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2400-EXIT.
           EXIT.

       2500-VALIDATE-SURVEYOR-REF.
           IF RESR-SURVEYOR-REF = SPACES
              MOVE 'E800' TO WS-ERR-CODE
              MOVE 'SURVEYOR REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-SUM-INSURED.
           IF RESR-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO RESR-SUM-INSURED
           END-IF
           IF RESR-SUM-INSURED < ZERO
              MOVE 'E190' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF RESR-SUM-INSURED > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-EFFECTIVE-DATE.
           MOVE RESR-EFFECTIVE-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E341' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EFFECTIVE DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-NET-AMOUNT.
           IF RESR-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO RESR-NET-AMOUNT
           END-IF
           IF RESR-NET-AMOUNT < ZERO
              MOVE 'E684' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF RESR-NET-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-LINE-COUNT.
           IF RESR-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO RESR-LINE-COUNT
           END-IF
           IF RESR-LINE-COUNT < ZERO
              MOVE 'E506' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF RESR-LINE-COUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-CONTACT-EMAIL.
           IF RESR-CONTACT-EMAIL = SPACES
              MOVE 'E587' TO WS-ERR-CODE
              MOVE 'CONTACT EMAIL IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-CONTAINER-COUNT.
           IF RESR-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO RESR-CONTAINER-COUNT
           END-IF
           IF RESR-CONTAINER-COUNT < ZERO
              MOVE 'E738' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF RESR-CONTAINER-COUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-CREATED-BY.
           IF RESR-CREATED-BY = SPACES
              MOVE 'E392' TO WS-ERR-CODE
              MOVE 'CREATED BY IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-APPROVED-FLAG.
           IF RESR-APPROVED-FLAG NOT = 'Y' AND RESR-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO RESR-APPROVED-FLAG
           END-IF
       3300-EXIT.
           EXIT.

       3400-VALIDATE-INSURED-NAME.
           IF RESR-INSURED-NAME = SPACES
              MOVE 'E693' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3400-EXIT.
           EXIT.

       4000-SQL-INSERT.
           EXEC SQL
              INSERT INTO QNM.REINSURANCE_RESERVE (RESERVE_NO, REINSURANCE_REF, GROSS_WEIGHT_KG, CARGO_CLASS)
              VALUES (:HV-RESERVE-NO, :HV-REINSURANCE-REF, :HV-GROSS-WEIGHT-KG, :HV-CARGO-CLASS)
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

       4010-VALIDATE-EFFECTIVE-DATE.
           MOVE RESR-EFFECTIVE-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E460' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EFFECTIVE DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       4010-EXIT.
           EXIT.

       4020-SQL-INSERT.
           EXEC SQL
              INSERT INTO QNM.REINSURANCE_RESERVE (RESERVE_NO, REINSURANCE_REF, GROSS_WEIGHT_KG, CARGO_CLASS)
              VALUES (:HV-RESERVE-NO, :HV-REINSURANCE-REF, :HV-GROSS-WEIGHT-KG, :HV-CARGO-CLASS)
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
              SELECT RESERVE_NO, REINSURANCE_REF, GROSS_WEIGHT_KG, CARGO_CLASS
                INTO :HV-RESERVE-NO, :HV-REINSURANCE-REF, :HV-GROSS-WEIGHT-KG, :HV-CARGO-CLASS
                FROM QNM.REINSURANCE_RESERVE
               WHERE RESERVE_NO = :HV-RESERVE-NO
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

       4040-SQL-SELECT.
           EXEC SQL
              SELECT RESERVE_NO, REINSURANCE_REF, GROSS_WEIGHT_KG, CARGO_CLASS
                INTO :HV-RESERVE-NO, :HV-REINSURANCE-REF, :HV-GROSS-WEIGHT-KG, :HV-CARGO-CLASS
                FROM QNM.REINSURANCE_RESERVE
               WHERE RESERVE_NO = :HV-RESERVE-NO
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
       4040-EXIT.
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
           DISPLAY 'RESEX3BZ SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'RESEX3BZ RECORDS READ    ' WS-READ-CNT
           DISPLAY 'RESEX3BZ RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'RESEX3BZ ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
