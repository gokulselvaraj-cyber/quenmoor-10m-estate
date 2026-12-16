      * ==================================================================
      * PROGRAM  : TARUP3LP
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM FLAGS THE APAC LIABILITY TARIFF FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1994.08.22  HLP   QN48078  INITIAL VERSION
      * 2009.12.13  MWC   QN07787  SUPPORT NEW TREATY YEAR
      * 2017.11.03  CRH   QN61299  ADD CURRENCY EDIT
      * 2022.06.13  DNA   QN94576  ADD AUDIT TRAIL RECORD
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. TARUP3LP.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2004-05-28.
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
           COPY TARL016H.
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
       01  HV-TARIFF-NO                PIC X(12).
       01  HV-LIABILITY-REF            PIC X(12).
       01  HV-GROSS-WEIGHT-KG          PIC S9(11)V99 COMP-3.
       01  HV-RATE-PCT                 PIC S9(11)V99 COMP-3.
       01  HV-GROSS-AMOUNT             PIC S9(11)V99 COMP-3.
       01  HV-COUNTRY-CODE             PIC X(2).
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT TARIFF_NO, LIABILITY_REF, GROSS_WEIGHT_KG, RATE_PCT
                FROM QNM.APAC_LIABILITY_TARIFF
               WHERE STATUS_CODE = 'N'
               ORDER BY TARIFF_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP VALIDATES THE APAC LIABILITY TARIFF FOR THE CLAIMS HANDLER QUEUE
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'TARUP3LP OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-TARIFF-NO
           PERFORM 2200-VALIDATE-LIABILITY-REF
           PERFORM 2300-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 2400-VALIDATE-RATE-PCT
           PERFORM 2500-VALIDATE-GROSS-AMOUNT
           PERFORM 2600-VALIDATE-COUNTRY-CODE
           PERFORM 2700-VALIDATE-CONTAINER-COUNT
           PERFORM 2800-VALIDATE-PRIORITY
           PERFORM 2900-VALIDATE-EXPIRY-DATE
           PERFORM 3000-VALIDATE-TAX-AMOUNT
           PERFORM 3100-VALIDATE-NET-AMOUNT
           PERFORM 3200-VALIDATE-BROKER-REF
           PERFORM 3300-VALIDATE-VESSEL-NAME
           PERFORM 3400-VALIDATE-CREATED-TS
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE TARL016H TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-TARIFF-NO.
           IF TARL-TARIFF-NO = SPACES
              MOVE 'E363' TO WS-ERR-CODE
              MOVE 'TARIFF NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-LIABILITY-REF.
           IF TARL-LIABILITY-REF = SPACES
              MOVE 'E736' TO WS-ERR-CODE
              MOVE 'LIABILITY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-GROSS-WEIGHT-KG.
           IF TARL-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO TARL-GROSS-WEIGHT-KG
           END-IF
           IF TARL-GROSS-WEIGHT-KG < ZERO
              MOVE 'E572' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF TARL-GROSS-WEIGHT-KG > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-RATE-PCT.
           IF TARL-RATE-PCT NOT NUMERIC
              MOVE ZERO TO TARL-RATE-PCT
           END-IF
           IF TARL-RATE-PCT < ZERO
              MOVE 'E150' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF TARL-RATE-PCT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-GROSS-AMOUNT.
           IF TARL-GROSS-AMOUNT NOT NUMERIC
              MOVE ZERO TO TARL-GROSS-AMOUNT
           END-IF
           IF TARL-GROSS-AMOUNT < ZERO
              MOVE 'E658' TO WS-ERR-CODE
              MOVE 'GROSS AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF TARL-GROSS-AMOUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-COUNTRY-CODE.
           IF TARL-COUNTRY-CODE = SPACES
              MOVE 'E603' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE TARL-COUNTRY-CODE
              WHEN 'WAR' OR 'XOL' OR 'ABC'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E239' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2600-EXIT.
           EXIT.

       2700-VALIDATE-CONTAINER-COUNT.
           IF TARL-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO TARL-CONTAINER-COUNT
           END-IF
           IF TARL-CONTAINER-COUNT < ZERO
              MOVE 'E735' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF TARL-CONTAINER-COUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-PRIORITY.
           IF TARL-PRIORITY NOT NUMERIC
              MOVE ZERO TO TARL-PRIORITY
           END-IF
           IF TARL-PRIORITY < ZERO
              MOVE 'E478' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF TARL-PRIORITY > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-EXPIRY-DATE.
           MOVE TARL-EXPIRY-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E622' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EXPIRY DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-TAX-AMOUNT.
           IF TARL-TAX-AMOUNT NOT NUMERIC
              MOVE ZERO TO TARL-TAX-AMOUNT
           END-IF
           IF TARL-TAX-AMOUNT < ZERO
              MOVE 'E412' TO WS-ERR-CODE
              MOVE 'TAX AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF TARL-TAX-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-NET-AMOUNT.
           IF TARL-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO TARL-NET-AMOUNT
           END-IF
           IF TARL-NET-AMOUNT < ZERO
              MOVE 'E452' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF TARL-NET-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-BROKER-REF.
           IF TARL-BROKER-REF = SPACES
              MOVE 'E436' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-VESSEL-NAME.
           IF TARL-VESSEL-NAME = SPACES
              MOVE 'E864' TO WS-ERR-CODE
              MOVE 'VESSEL NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3300-EXIT.
           EXIT.

       3400-VALIDATE-CREATED-TS.
           IF TARL-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO TARL-CREATED-TS
           END-IF
       3400-EXIT.
           EXIT.

       4000-SQL-INSERT.
           EXEC SQL
              INSERT INTO QNM.APAC_LIABILITY_TARIFF (TARIFF_NO, LIABILITY_REF, GROSS_WEIGHT_KG, RATE_PCT)
              VALUES (:HV-TARIFF-NO, :HV-LIABILITY-REF, :HV-GROSS-WEIGHT-KG, :HV-RATE-PCT)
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

       4010-VALIDATE-LIABILITY-REF.
           IF TARL-LIABILITY-REF = SPACES
              MOVE 'E355' TO WS-ERR-CODE
              MOVE 'LIABILITY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4010-EXIT.
           EXIT.

       4020-SQL-INSERT.
           EXEC SQL
              INSERT INTO QNM.APAC_LIABILITY_TARIFF (TARIFF_NO, LIABILITY_REF, GROSS_WEIGHT_KG, RATE_PCT)
              VALUES (:HV-TARIFF-NO, :HV-LIABILITY-REF, :HV-GROSS-WEIGHT-KG, :HV-RATE-PCT)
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

       4030-VALIDATE-LIABILITY-REF.
           IF TARL-LIABILITY-REF = SPACES
              MOVE 'E842' TO WS-ERR-CODE
              MOVE 'LIABILITY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4030-EXIT.
           EXIT.

       4040-VALIDATE-GROSS-AMOUNT.
           IF TARL-GROSS-AMOUNT NOT NUMERIC
              MOVE ZERO TO TARL-GROSS-AMOUNT
           END-IF
           IF TARL-GROSS-AMOUNT < ZERO
              MOVE 'E716' TO WS-ERR-CODE
              MOVE 'GROSS AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF TARL-GROSS-AMOUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4040-EXIT.
           EXIT.

       4050-COMPUTE-SPLIT2.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (TARL-CONTAINER-COUNT * WS-SHARE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E699' TO WS-ERR-CODE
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
       4050-EXIT.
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
           DISPLAY 'TARUP3LP SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'TARUP3LP RECORDS READ    ' WS-READ-CNT
           DISPLAY 'TARUP3LP RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'TARUP3LP ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
