      * ==================================================================
      * PROGRAM  : INSEX0YX
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM APPROVES THE LEVANT STORAGE INSURED FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2002.04.09  AJS   QN47623  FIX ROUNDING ON SPLIT
      * 2004.12.24  HLP   QN53452  REMOVE OBSOLETE BRANCH
      * 2008.01.17  BGE   QN36702  REMOVE OBSOLETE BRANCH
      * 2025.04.01  RKM   QN79490  REMOVE OBSOLETE BRANCH
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. INSEX0YX.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2005-09-17.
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
           COPY INSS04I3.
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
       01  HV-INSURED-NO               PIC X(12).
       01  HV-STORAGE-REF              PIC X(16).
       01  HV-EXPIRY-DATE              PIC 9(8).
       01  HV-VESSEL-NAME              PIC X(40).
       01  HV-CREATED-BY               PIC X(12).
       01  HV-RATE-PCT                 PIC S9(11)V99 COMP-3.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT INSURED_NO, STORAGE_REF, EXPIRY_DATE, VESSEL_NAME
                FROM QNM.LEVANT_STORAGE_INSURED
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
      * THIS STEP FLAGS THE LEVANT STORAGE INSURED AHEAD OF THE AUDIT CUT-OFF
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'INSEX0YX OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2200-VALIDATE-STORAGE-REF
           PERFORM 2300-VALIDATE-EXPIRY-DATE
           PERFORM 2400-VALIDATE-VESSEL-NAME
           PERFORM 2500-VALIDATE-CREATED-BY
           PERFORM 2600-VALIDATE-RATE-PCT
           PERFORM 2700-VALIDATE-PERIL-CODE
           PERFORM 2800-VALIDATE-NET-AMOUNT
           PERFORM 2900-VALIDATE-BROKER-REF
           PERFORM 3000-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 3100-VALIDATE-CANCELLED-FLAG
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE INSS04I3 TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-INSURED-NO.
           IF INSS-INSURED-NO = SPACES
              MOVE 'E822' TO WS-ERR-CODE
              MOVE 'INSURED NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-STORAGE-REF.
           IF INSS-STORAGE-REF = SPACES
              MOVE 'E336' TO WS-ERR-CODE
              MOVE 'STORAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-EXPIRY-DATE.
           MOVE INSS-EXPIRY-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E253' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EXPIRY DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-VESSEL-NAME.
           IF INSS-VESSEL-NAME = SPACES
              MOVE 'E353' TO WS-ERR-CODE
              MOVE 'VESSEL NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-CREATED-BY.
           IF INSS-CREATED-BY = SPACES
              MOVE 'E761' TO WS-ERR-CODE
              MOVE 'CREATED BY IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-RATE-PCT.
           IF INSS-RATE-PCT NOT NUMERIC
              MOVE ZERO TO INSS-RATE-PCT
           END-IF
           IF INSS-RATE-PCT < ZERO
              MOVE 'E688' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INSS-RATE-PCT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-PERIL-CODE.
           IF INSS-PERIL-CODE = SPACES
              MOVE 'E572' TO WS-ERR-CODE
              MOVE 'PERIL CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE INSS-PERIL-CODE
              WHEN 'ABC' OR 'SRC' OR 'AAA'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E773' TO WS-ERR-CODE
                 MOVE 'INVALID PERIL CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2700-EXIT.
           EXIT.

       2800-VALIDATE-NET-AMOUNT.
           IF INSS-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO INSS-NET-AMOUNT
           END-IF
           IF INSS-NET-AMOUNT < ZERO
              MOVE 'E908' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INSS-NET-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-BROKER-REF.
           IF INSS-BROKER-REF = SPACES
              MOVE 'E153' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-GROSS-WEIGHT-KG.
           IF INSS-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO INSS-GROSS-WEIGHT-KG
           END-IF
           IF INSS-GROSS-WEIGHT-KG < ZERO
              MOVE 'E621' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INSS-GROSS-WEIGHT-KG > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-CANCELLED-FLAG.
           IF INSS-CANCELLED-FLAG NOT = 'Y' AND INSS-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO INSS-CANCELLED-FLAG
           END-IF
       3100-EXIT.
           EXIT.

       4000-SQL-SELECT.
           EXEC SQL
              SELECT INSURED_NO, STORAGE_REF, EXPIRY_DATE, VESSEL_NAME
                INTO :HV-INSURED-NO, :HV-STORAGE-REF, :HV-EXPIRY-DATE, :HV-VESSEL-NAME
                FROM QNM.LEVANT_STORAGE_INSURED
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
       4000-EXIT.
           EXIT.

       4010-SQL-INSERT.
           EXEC SQL
              INSERT INTO QNM.LEVANT_STORAGE_INSURED (INSURED_NO, STORAGE_REF, EXPIRY_DATE, VESSEL_NAME)
              VALUES (:HV-INSURED-NO, :HV-STORAGE-REF, :HV-EXPIRY-DATE, :HV-VESSEL-NAME)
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

       4020-VALIDATE-CANCELLED-FLAG.
           IF INSS-CANCELLED-FLAG NOT = 'Y' AND INSS-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO INSS-CANCELLED-FLAG
           END-IF
       4020-EXIT.
           EXIT.

       4030-COMPUTE-RESERVE4.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (INSS-RATE-PCT * WS-RATE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E111' TO WS-ERR-CODE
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
       4030-EXIT.
           EXIT.

       4040-VALIDATE-CANCELLED-FLAG.
           IF INSS-CANCELLED-FLAG NOT = 'Y' AND INSS-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO INSS-CANCELLED-FLAG
           END-IF
       4040-EXIT.
           EXIT.

       4050-SQL-INSERT.
           EXEC SQL
              INSERT INTO QNM.LEVANT_STORAGE_INSURED (INSURED_NO, STORAGE_REF, EXPIRY_DATE, VESSEL_NAME)
              VALUES (:HV-INSURED-NO, :HV-STORAGE-REF, :HV-EXPIRY-DATE, :HV-VESSEL-NAME)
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

       4060-SQL-SELECT.
           EXEC SQL
              SELECT INSURED_NO, STORAGE_REF, EXPIRY_DATE, VESSEL_NAME
                INTO :HV-INSURED-NO, :HV-STORAGE-REF, :HV-EXPIRY-DATE, :HV-VESSEL-NAME
                FROM QNM.LEVANT_STORAGE_INSURED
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
           DISPLAY 'INSEX0YX SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'INSEX0YX RECORDS READ    ' WS-READ-CNT
           DISPLAY 'INSEX0YX RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'INSEX0YX ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
