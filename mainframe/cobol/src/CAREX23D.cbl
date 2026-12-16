      * ==================================================================
      * PROGRAM  : CAREX23D
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM RE-RATES THE AMER TRANSIT CARRIER FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1996.01.16  PLN   QN83122  INITIAL VERSION
      * 2022.11.17  HLP   QN97653  INITIAL VERSION
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CAREX23D.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2005-03-06.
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
           COPY CART0278.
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
       01  HV-CARRIER-NO               PIC X(12).
       01  HV-TRANSIT-REF              PIC X(16).
       01  HV-CREATED-TS               PIC X(26).
       01  HV-CANCELLED-FLAG           PIC X.
       01  HV-EXPIRY-DATE              PIC 9(8).
       01  HV-EFFECTIVE-DATE           PIC 9(8).
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT CARRIER_NO, TRANSIT_REF, CREATED_TS, CANCELLED_FLAG
                FROM QNM.AMER_TRANSIT_CARRIER
               WHERE STATUS_CODE = 'N'
               ORDER BY CARRIER_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP ALLOCATES THE AMER TRANSIT CARRIER WHEN THE SURVEYOR REPORT ARRIVES
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'CAREX23D OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-CARRIER-NO
           PERFORM 2200-VALIDATE-TRANSIT-REF
           PERFORM 2300-VALIDATE-CREATED-TS
           PERFORM 2400-VALIDATE-CANCELLED-FLAG
           PERFORM 2500-VALIDATE-EXPIRY-DATE
           PERFORM 2600-VALIDATE-EFFECTIVE-DATE
           PERFORM 2700-VALIDATE-STATUS-CODE
           PERFORM 2800-VALIDATE-LINE-COUNT
           PERFORM 2900-VALIDATE-RATE-PCT
           PERFORM 3000-VALIDATE-LIEN-FLAG
           PERFORM 3100-VALIDATE-GROSS-AMOUNT
           PERFORM 3200-VALIDATE-CONTAINER-COUNT
           PERFORM 3300-VALIDATE-CREATED-BY
           PERFORM 3400-VALIDATE-APPROVED-FLAG
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE CART0278 TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-CARRIER-NO.
           IF CART-CARRIER-NO = SPACES
              MOVE 'E913' TO WS-ERR-CODE
              MOVE 'CARRIER NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-TRANSIT-REF.
           IF CART-TRANSIT-REF = SPACES
              MOVE 'E570' TO WS-ERR-CODE
              MOVE 'TRANSIT REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-CREATED-TS.
           IF CART-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO CART-CREATED-TS
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-CANCELLED-FLAG.
           IF CART-CANCELLED-FLAG NOT = 'Y' AND CART-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO CART-CANCELLED-FLAG
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-EXPIRY-DATE.
           MOVE CART-EXPIRY-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E981' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EXPIRY DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-EFFECTIVE-DATE.
           MOVE CART-EFFECTIVE-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E919' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EFFECTIVE DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-STATUS-CODE.
           IF CART-STATUS-CODE = SPACES
              MOVE 'E967' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE CART-STATUS-CODE
              WHEN 'TRN' OR 'EUR' OR 'XOL'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E497' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2700-EXIT.
           EXIT.

       2800-VALIDATE-LINE-COUNT.
           IF CART-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO CART-LINE-COUNT
           END-IF
           IF CART-LINE-COUNT < ZERO
              MOVE 'E919' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CART-LINE-COUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-RATE-PCT.
           IF CART-RATE-PCT NOT NUMERIC
              MOVE ZERO TO CART-RATE-PCT
           END-IF
           IF CART-RATE-PCT < ZERO
              MOVE 'E716' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CART-RATE-PCT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-LIEN-FLAG.
           IF CART-LIEN-FLAG NOT = 'Y' AND CART-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO CART-LIEN-FLAG
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-GROSS-AMOUNT.
           IF CART-GROSS-AMOUNT NOT NUMERIC
              MOVE ZERO TO CART-GROSS-AMOUNT
           END-IF
           IF CART-GROSS-AMOUNT < ZERO
              MOVE 'E241' TO WS-ERR-CODE
              MOVE 'GROSS AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CART-GROSS-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-CONTAINER-COUNT.
           IF CART-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO CART-CONTAINER-COUNT
           END-IF
           IF CART-CONTAINER-COUNT < ZERO
              MOVE 'E741' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CART-CONTAINER-COUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-CREATED-BY.
           IF CART-CREATED-BY = SPACES
              MOVE 'E112' TO WS-ERR-CODE
              MOVE 'CREATED BY IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3300-EXIT.
           EXIT.

       3400-VALIDATE-APPROVED-FLAG.
           IF CART-APPROVED-FLAG NOT = 'Y' AND CART-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO CART-APPROVED-FLAG
           END-IF
       3400-EXIT.
           EXIT.

       4000-VALIDATE-RATE-PCT.
           IF CART-RATE-PCT NOT NUMERIC
              MOVE ZERO TO CART-RATE-PCT
           END-IF
           IF CART-RATE-PCT < ZERO
              MOVE 'E412' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CART-RATE-PCT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4000-EXIT.
           EXIT.

       4010-SQL-UPDATE.
           EXEC SQL
              UPDATE QNM.AMER_TRANSIT_CARRIER
                 SET CREATED_TS = :HV-CREATED-TS,
                     UPDATED_TS = CURRENT TIMESTAMP
               WHERE CARRIER_NO = :HV-CARRIER-NO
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

       4020-COMPUTE-NET7.
      * ROUND HALF UP PER FINANCE RULING
           COMPUTE WS-WORK-AMT ROUNDED =
               (CART-LINE-COUNT * WS-RATE-PCT) / 10000
               ON SIZE ERROR
                  MOVE 'E705' TO WS-ERR-CODE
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
       4020-EXIT.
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
           DISPLAY 'CAREX23D SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'CAREX23D RECORDS READ    ' WS-READ-CNT
           DISPLAY 'CAREX23D RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'CAREX23D ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
