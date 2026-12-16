      * ==================================================================
      * PROGRAM  : CANEX34F
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM REPORTS ON THE IBERIA1INLAND CANCELLATION FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1998.06.04  TVO   QN57721  REMOVE OBSOLETE BRANCH
      * 2004.06.25  BGE   QN73872  ADD CURRENCY EDIT
      * 2006.06.09  MWC   QN23164  ADD AUDIT TRAIL RECORD
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CANEX34F.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2001-03-08.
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
           COPY CANI07O6.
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
       01  HV-CANCELLATION-NO          PIC X(12).
       01  HV-INLAND-REF               PIC X(10).
       01  HV-CANCELLED-FLAG           PIC X.
       01  HV-CONTAINER-COUNT          PIC S9(9) COMP.
       01  HV-GROSS-WEIGHT-KG          PIC S9(11)V99 COMP-3.
       01  HV-LIEN-FLAG                PIC X.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT CANCELLATION_NO, INLAND_REF, CANCELLED_FLAG, CONTAINER_COUNT
                FROM QNM.IBERIA1INLAND_CANCELLATION
               WHERE STATUS_CODE = 'N'
               ORDER BY CANCELLATION_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP REPORTS ON THE IBERIA1INLAND CANCELLATION FOR SANCTION SCREENING
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'CANEX34F OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-CANCELLATION-NO
           PERFORM 2200-VALIDATE-INLAND-REF
           PERFORM 2300-VALIDATE-CANCELLED-FLAG
           PERFORM 2400-VALIDATE-CONTAINER-COUNT
           PERFORM 2500-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 2600-VALIDATE-LIEN-FLAG
           PERFORM 2700-VALIDATE-VOYAGE-REF
           PERFORM 2800-VALIDATE-REMARKS
           PERFORM 2900-VALIDATE-DEDUCTIBLE-AMOUNT
           PERFORM 3000-VALIDATE-UPDATED-TS
           PERFORM 3100-VALIDATE-RATE-PCT
           PERFORM 3200-VALIDATE-NET-AMOUNT
           PERFORM 3300-VALIDATE-CONTACT-EMAIL
           PERFORM 3400-VALIDATE-QUANTITY
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE CANI07O6 TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-CANCELLATION-NO.
           IF CANI-CANCELLATION-NO = SPACES
              MOVE 'E528' TO WS-ERR-CODE
              MOVE 'CANCELLATION NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-INLAND-REF.
           IF CANI-INLAND-REF = SPACES
              MOVE 'E127' TO WS-ERR-CODE
              MOVE 'INLAND REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-CANCELLED-FLAG.
           IF CANI-CANCELLED-FLAG NOT = 'Y' AND CANI-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO CANI-CANCELLED-FLAG
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-CONTAINER-COUNT.
           IF CANI-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO CANI-CONTAINER-COUNT
           END-IF
           IF CANI-CONTAINER-COUNT < ZERO
              MOVE 'E342' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CANI-CONTAINER-COUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-GROSS-WEIGHT-KG.
           IF CANI-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO CANI-GROSS-WEIGHT-KG
           END-IF
           IF CANI-GROSS-WEIGHT-KG < ZERO
              MOVE 'E500' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CANI-GROSS-WEIGHT-KG > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-LIEN-FLAG.
           IF CANI-LIEN-FLAG NOT = 'Y' AND CANI-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO CANI-LIEN-FLAG
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-VOYAGE-REF.
           IF CANI-VOYAGE-REF = SPACES
              MOVE 'E576' TO WS-ERR-CODE
              MOVE 'VOYAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-REMARKS.
           IF CANI-REMARKS = SPACES
              MOVE 'E589' TO WS-ERR-CODE
              MOVE 'REMARKS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-DEDUCTIBLE-AMOUNT.
           IF CANI-DEDUCTIBLE-AMOUNT NOT NUMERIC
              MOVE ZERO TO CANI-DEDUCTIBLE-AMOUNT
           END-IF
           IF CANI-DEDUCTIBLE-AMOUNT < ZERO
              MOVE 'E339' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CANI-DEDUCTIBLE-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-UPDATED-TS.
           IF CANI-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO CANI-UPDATED-TS
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-RATE-PCT.
           IF CANI-RATE-PCT NOT NUMERIC
              MOVE ZERO TO CANI-RATE-PCT
           END-IF
           IF CANI-RATE-PCT < ZERO
              MOVE 'E535' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CANI-RATE-PCT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-NET-AMOUNT.
           IF CANI-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO CANI-NET-AMOUNT
           END-IF
           IF CANI-NET-AMOUNT < ZERO
              MOVE 'E885' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CANI-NET-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-CONTACT-EMAIL.
           IF CANI-CONTACT-EMAIL = SPACES
              MOVE 'E458' TO WS-ERR-CODE
              MOVE 'CONTACT EMAIL IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3300-EXIT.
           EXIT.

       3400-VALIDATE-QUANTITY.
           IF CANI-QUANTITY NOT NUMERIC
              MOVE ZERO TO CANI-QUANTITY
           END-IF
           IF CANI-QUANTITY < ZERO
              MOVE 'E900' TO WS-ERR-CODE
              MOVE 'QUANTITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CANI-QUANTITY > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3400-EXIT.
           EXIT.

       4000-COMPUTE-RESERVE7.
      * ROUND HALF UP PER FINANCE RULING
           COMPUTE WS-WORK-AMT ROUNDED =
               (CANI-CONTAINER-COUNT * WS-SHARE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E385' TO WS-ERR-CODE
                  PERFORM 8000-WRITE-ERROR
           END-COMPUTE
           EVALUATE TRUE
              WHEN WS-WORK-AMT > 1000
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
           DISPLAY 'CANEX34F SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'CANEX34F RECORDS READ    ' WS-READ-CNT
           DISPLAY 'CANEX34F RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'CANEX34F ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
