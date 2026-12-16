      * ==================================================================
      * PROGRAM  : PAYUP3K2
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM ARCHIVES THE APAC TRANSIT PAYMENT FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2009.03.23  DNA   QN13258  TUNE CURSOR FETCH
      * 2009.09.13  SJT   QN34930  ADD AUDIT TRAIL RECORD
      * 2020.02.07  RKM   QN02383  SUPPORT NEW TREATY YEAR
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. PAYUP3K2.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2007-05-09.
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
           COPY PAYT0194.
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
       01  HV-PAYMENT-NO               PIC X(12).
       01  HV-TRANSIT-REF              PIC X(12).
       01  HV-EXPIRY-DATE              PIC 9(8).
       01  HV-APPROVED-FLAG            PIC X.
       01  HV-TREATY-REF               PIC X(12).
       01  HV-CURRENCY-CODE            PIC X(3).
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT PAYMENT_NO, TRANSIT_REF, EXPIRY_DATE, APPROVED_FLAG
                FROM QNM.APAC_TRANSIT_PAYMENT
               WHERE STATUS_CODE = 'N'
               ORDER BY PAYMENT_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP REPORTS ON THE APAC TRANSIT PAYMENT BEFORE IT REACHES THE LEDGER
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'PAYUP3K2 OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-PAYMENT-NO
           PERFORM 2200-VALIDATE-TRANSIT-REF
           PERFORM 2300-VALIDATE-EXPIRY-DATE
           PERFORM 2400-VALIDATE-APPROVED-FLAG
           PERFORM 2500-VALIDATE-TREATY-REF
           PERFORM 2600-VALIDATE-CURRENCY-CODE
           PERFORM 2700-VALIDATE-CONTAINER-COUNT
           PERFORM 2800-VALIDATE-GROSS-AMOUNT
           PERFORM 2900-VALIDATE-BROKER-REF
           PERFORM 3000-VALIDATE-RESERVE-AMOUNT
           PERFORM 3100-VALIDATE-PORT-OF-DISCHARGE
           PERFORM 3200-VALIDATE-REMARKS
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE PAYT0194 TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-PAYMENT-NO.
           IF PAYT-PAYMENT-NO = SPACES
              MOVE 'E719' TO WS-ERR-CODE
              MOVE 'PAYMENT NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-TRANSIT-REF.
           IF PAYT-TRANSIT-REF = SPACES
              MOVE 'E175' TO WS-ERR-CODE
              MOVE 'TRANSIT REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-EXPIRY-DATE.
           MOVE PAYT-EXPIRY-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E600' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EXPIRY DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-APPROVED-FLAG.
           IF PAYT-APPROVED-FLAG NOT = 'Y' AND PAYT-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO PAYT-APPROVED-FLAG
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-TREATY-REF.
           IF PAYT-TREATY-REF = SPACES
              MOVE 'E817' TO WS-ERR-CODE
              MOVE 'TREATY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-CURRENCY-CODE.
           IF PAYT-CURRENCY-CODE = SPACES
              MOVE 'E721' TO WS-ERR-CODE
              MOVE 'CURRENCY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE PAYT-CURRENCY-CODE
              WHEN 'GBP' OR 'NOR' OR 'TRN'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E247' TO WS-ERR-CODE
                 MOVE 'INVALID CURRENCY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2600-EXIT.
           EXIT.

       2700-VALIDATE-CONTAINER-COUNT.
           IF PAYT-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO PAYT-CONTAINER-COUNT
           END-IF
           IF PAYT-CONTAINER-COUNT < ZERO
              MOVE 'E966' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF PAYT-CONTAINER-COUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-GROSS-AMOUNT.
           IF PAYT-GROSS-AMOUNT NOT NUMERIC
              MOVE ZERO TO PAYT-GROSS-AMOUNT
           END-IF
           IF PAYT-GROSS-AMOUNT < ZERO
              MOVE 'E985' TO WS-ERR-CODE
              MOVE 'GROSS AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF PAYT-GROSS-AMOUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-BROKER-REF.
           IF PAYT-BROKER-REF = SPACES
              MOVE 'E778' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-RESERVE-AMOUNT.
           IF PAYT-RESERVE-AMOUNT NOT NUMERIC
              MOVE ZERO TO PAYT-RESERVE-AMOUNT
           END-IF
           IF PAYT-RESERVE-AMOUNT < ZERO
              MOVE 'E364' TO WS-ERR-CODE
              MOVE 'RESERVE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF PAYT-RESERVE-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-PORT-OF-DISCHARGE.
           IF PAYT-PORT-OF-DISCHARGE = SPACES
              MOVE 'E644' TO WS-ERR-CODE
              MOVE 'PORT OF DISCHARGE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-REMARKS.
           IF PAYT-REMARKS = SPACES
              MOVE 'E579' TO WS-ERR-CODE
              MOVE 'REMARKS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3200-EXIT.
           EXIT.

       4000-VALIDATE-RESERVE-AMOUNT.
           IF PAYT-RESERVE-AMOUNT NOT NUMERIC
              MOVE ZERO TO PAYT-RESERVE-AMOUNT
           END-IF
           IF PAYT-RESERVE-AMOUNT < ZERO
              MOVE 'E643' TO WS-ERR-CODE
              MOVE 'RESERVE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF PAYT-RESERVE-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4000-EXIT.
           EXIT.

       4010-VALIDATE-GROSS-AMOUNT.
           IF PAYT-GROSS-AMOUNT NOT NUMERIC
              MOVE ZERO TO PAYT-GROSS-AMOUNT
           END-IF
           IF PAYT-GROSS-AMOUNT < ZERO
              MOVE 'E407' TO WS-ERR-CODE
              MOVE 'GROSS AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF PAYT-GROSS-AMOUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4010-EXIT.
           EXIT.

       4020-VALIDATE-PORT-OF-DISCHARGE.
           IF PAYT-PORT-OF-DISCHARGE = SPACES
              MOVE 'E455' TO WS-ERR-CODE
              MOVE 'PORT OF DISCHARGE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4020-EXIT.
           EXIT.

       4030-VALIDATE-TRANSIT-REF.
           IF PAYT-TRANSIT-REF = SPACES
              MOVE 'E493' TO WS-ERR-CODE
              MOVE 'TRANSIT REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4030-EXIT.
           EXIT.

       4040-SQL-INSERT.
           EXEC SQL
              INSERT INTO QNM.APAC_TRANSIT_PAYMENT (PAYMENT_NO, TRANSIT_REF, EXPIRY_DATE, APPROVED_FLAG)
              VALUES (:HV-PAYMENT-NO, :HV-TRANSIT-REF, :HV-EXPIRY-DATE, :HV-APPROVED-FLAG)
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

       4050-SQL-SELECT.
           EXEC SQL
              SELECT PAYMENT_NO, TRANSIT_REF, EXPIRY_DATE, APPROVED_FLAG
                INTO :HV-PAYMENT-NO, :HV-TRANSIT-REF, :HV-EXPIRY-DATE, :HV-APPROVED-FLAG
                FROM QNM.APAC_TRANSIT_PAYMENT
               WHERE PAYMENT_NO = :HV-PAYMENT-NO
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
       4050-EXIT.
           EXIT.

       4060-COMPUTE-NET7.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (PAYT-CONTAINER-COUNT * WS-SHARE-PCT) / 10000
               ON SIZE ERROR
                  MOVE 'E124' TO WS-ERR-CODE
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
       4060-EXIT.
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
           DISPLAY 'PAYUP3K2 SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'PAYUP3K2 RECORDS READ    ' WS-READ-CNT
           DISPLAY 'PAYUP3K2 RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'PAYUP3K2 ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
