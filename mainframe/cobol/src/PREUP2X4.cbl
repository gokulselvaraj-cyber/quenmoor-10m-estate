      * ==================================================================
      * PROGRAM  : PREUP2X4
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM RECALCULATES THE AMER1PROJECT PREMIUM FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1996.07.09  HLP   QN22722  Y2K DATE EXPANSION
      * 2013.02.09  DNA   QN80390  TUNE CURSOR FETCH
      * 2013.12.15  TVO   QN43159  ADD AUDIT TRAIL RECORD
      * 2025.07.21  DNA   QN67933  SUPPORT NEW TREATY YEAR
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. PREUP2X4.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 1998-06-09.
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
           COPY PREP064H.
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
       01  HV-PREMIUM-NO               PIC X(12).
       01  HV-PROJECT-REF              PIC X(12).
       01  HV-CONTAINER-COUNT          PIC S9(9) COMP.
       01  HV-CONTACT-EMAIL            PIC X(80).
       01  HV-CREATED-BY               PIC X(12).
       01  HV-BROKER-REF               PIC X(14).
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT PREMIUM_NO, PROJECT_REF, CONTAINER_COUNT, CONTACT_EMAIL
                FROM QNM.AMER1PROJECT_PREMIUM
               WHERE STATUS_CODE = 'N'
               ORDER BY PREMIUM_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP LOADS THE AMER1PROJECT PREMIUM FOR THE QUARTER-END ACCRUAL
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'PREUP2X4 OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-PREMIUM-NO
           PERFORM 2200-VALIDATE-PROJECT-REF
           PERFORM 2300-VALIDATE-CONTAINER-COUNT
           PERFORM 2400-VALIDATE-CONTACT-EMAIL
           PERFORM 2500-VALIDATE-CREATED-BY
           PERFORM 2600-VALIDATE-BROKER-REF
           PERFORM 2700-VALIDATE-EFFECTIVE-DATE
           PERFORM 2800-VALIDATE-RATE-PCT
           PERFORM 2900-VALIDATE-PRIORITY
           PERFORM 3000-VALIDATE-PERIL-CODE
           PERFORM 3100-VALIDATE-APPROVED-FLAG
           PERFORM 3200-VALIDATE-SUM-INSURED
           PERFORM 3300-VALIDATE-TREATY-REF
           PERFORM 3400-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE PREP064H TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-PREMIUM-NO.
           IF PREP-PREMIUM-NO = SPACES
              MOVE 'E245' TO WS-ERR-CODE
              MOVE 'PREMIUM NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-PROJECT-REF.
           IF PREP-PROJECT-REF = SPACES
              MOVE 'E747' TO WS-ERR-CODE
              MOVE 'PROJECT REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-CONTAINER-COUNT.
           IF PREP-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO PREP-CONTAINER-COUNT
           END-IF
           IF PREP-CONTAINER-COUNT < ZERO
              MOVE 'E927' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF PREP-CONTAINER-COUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-CONTACT-EMAIL.
           IF PREP-CONTACT-EMAIL = SPACES
              MOVE 'E145' TO WS-ERR-CODE
              MOVE 'CONTACT EMAIL IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-CREATED-BY.
           IF PREP-CREATED-BY = SPACES
              MOVE 'E950' TO WS-ERR-CODE
              MOVE 'CREATED BY IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-BROKER-REF.
           IF PREP-BROKER-REF = SPACES
              MOVE 'E431' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-EFFECTIVE-DATE.
           MOVE PREP-EFFECTIVE-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E410' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EFFECTIVE DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-RATE-PCT.
           IF PREP-RATE-PCT NOT NUMERIC
              MOVE ZERO TO PREP-RATE-PCT
           END-IF
           IF PREP-RATE-PCT < ZERO
              MOVE 'E748' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF PREP-RATE-PCT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-PRIORITY.
           IF PREP-PRIORITY NOT NUMERIC
              MOVE ZERO TO PREP-PRIORITY
           END-IF
           IF PREP-PRIORITY < ZERO
              MOVE 'E312' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF PREP-PRIORITY > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-PERIL-CODE.
           IF PREP-PERIL-CODE = SPACES
              MOVE 'E587' TO WS-ERR-CODE
              MOVE 'PERIL CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE PREP-PERIL-CODE
              WHEN 'WAR' OR 'TRN' OR 'SRC'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E461' TO WS-ERR-CODE
                 MOVE 'INVALID PERIL CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       3000-EXIT.
           EXIT.

       3100-VALIDATE-APPROVED-FLAG.
           IF PREP-APPROVED-FLAG NOT = 'Y' AND PREP-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO PREP-APPROVED-FLAG
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-SUM-INSURED.
           IF PREP-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO PREP-SUM-INSURED
           END-IF
           IF PREP-SUM-INSURED < ZERO
              MOVE 'E114' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF PREP-SUM-INSURED > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-TREATY-REF.
           IF PREP-TREATY-REF = SPACES
              MOVE 'E144' TO WS-ERR-CODE
              MOVE 'TREATY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3300-EXIT.
           EXIT.

       3400-VALIDATE-GROSS-WEIGHT-KG.
           IF PREP-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO PREP-GROSS-WEIGHT-KG
           END-IF
           IF PREP-GROSS-WEIGHT-KG < ZERO
              MOVE 'E962' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF PREP-GROSS-WEIGHT-KG > 1000000
              ADD 1 TO WS-WARN-CNT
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
           DISPLAY 'PREUP2X4 SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'PREUP2X4 RECORDS READ    ' WS-READ-CNT
           DISPLAY 'PREUP2X4 RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'PREUP2X4 ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
