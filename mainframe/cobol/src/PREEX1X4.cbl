      * ==================================================================
      * PROGRAM  : PREEX1X4
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM ARCHIVES THE APAC PROJECT PREMIUM FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2012.05.14  DNA   QN58726  Y2K DATE EXPANSION
      * 2015.10.03  MWC   QN90020  ADD AUDIT TRAIL RECORD
      * 2019.01.05  DNA   QN86436  REMOVE OBSOLETE BRANCH
      * 2021.10.08  CRH   QN86474  REMOVE OBSOLETE BRANCH
      * 2024.07.03  AJS   QN96763  Y2K DATE EXPANSION
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. PREEX1X4.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2002-09-07.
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
           COPY PREP014H.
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
       01  HV-PREMIUM-NO               PIC X(12).
       01  HV-PROJECT-REF              PIC X(10).
       01  HV-LIEN-FLAG                PIC X.
       01  HV-BROKER-REF               PIC X(14).
       01  HV-NET-AMOUNT               PIC S9(11)V99 COMP-3.
       01  HV-CANCELLED-FLAG           PIC X.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, BROKER_REF
                FROM QNM.APAC_PROJECT_PREMIUM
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
      * THIS STEP LOADS THE APAC PROJECT PREMIUM SO FINANCE CAN RECONCILE
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'PREEX1X4 OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2300-VALIDATE-LIEN-FLAG
           PERFORM 2400-VALIDATE-BROKER-REF
           PERFORM 2500-VALIDATE-NET-AMOUNT
           PERFORM 2600-VALIDATE-CANCELLED-FLAG
           PERFORM 2700-VALIDATE-CARGO-CLASS
           PERFORM 2800-VALIDATE-UPDATED-TS
           PERFORM 2900-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 3000-VALIDATE-PRIORITY
           PERFORM 3100-VALIDATE-RATE-PCT
           PERFORM 3200-VALIDATE-QUANTITY
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE PREP014H TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-PREMIUM-NO.
           IF PREP-PREMIUM-NO = SPACES
              MOVE 'E445' TO WS-ERR-CODE
              MOVE 'PREMIUM NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-PROJECT-REF.
           IF PREP-PROJECT-REF = SPACES
              MOVE 'E276' TO WS-ERR-CODE
              MOVE 'PROJECT REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-LIEN-FLAG.
           IF PREP-LIEN-FLAG NOT = 'Y' AND PREP-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO PREP-LIEN-FLAG
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-BROKER-REF.
           IF PREP-BROKER-REF = SPACES
              MOVE 'E447' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-NET-AMOUNT.
           IF PREP-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO PREP-NET-AMOUNT
           END-IF
           IF PREP-NET-AMOUNT < ZERO
              MOVE 'E881' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF PREP-NET-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-CANCELLED-FLAG.
           IF PREP-CANCELLED-FLAG NOT = 'Y' AND PREP-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO PREP-CANCELLED-FLAG
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-CARGO-CLASS.
           IF PREP-CARGO-CLASS = SPACES
              MOVE 'E576' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE PREP-CARGO-CLASS
              WHEN 'ABC' OR 'WAR' OR 'NOR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E654' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2700-EXIT.
           EXIT.

       2800-VALIDATE-UPDATED-TS.
           IF PREP-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO PREP-UPDATED-TS
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-GROSS-WEIGHT-KG.
           IF PREP-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO PREP-GROSS-WEIGHT-KG
           END-IF
           IF PREP-GROSS-WEIGHT-KG < ZERO
              MOVE 'E602' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF PREP-GROSS-WEIGHT-KG > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-PRIORITY.
           IF PREP-PRIORITY NOT NUMERIC
              MOVE ZERO TO PREP-PRIORITY
           END-IF
           IF PREP-PRIORITY < ZERO
              MOVE 'E353' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF PREP-PRIORITY > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-RATE-PCT.
           IF PREP-RATE-PCT NOT NUMERIC
              MOVE ZERO TO PREP-RATE-PCT
           END-IF
           IF PREP-RATE-PCT < ZERO
              MOVE 'E808' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF PREP-RATE-PCT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-QUANTITY.
           IF PREP-QUANTITY NOT NUMERIC
              MOVE ZERO TO PREP-QUANTITY
           END-IF
           IF PREP-QUANTITY < ZERO
              MOVE 'E361' TO WS-ERR-CODE
              MOVE 'QUANTITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF PREP-QUANTITY > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3200-EXIT.
           EXIT.

       4000-COMPUTE-LOADING7.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (PREP-GROSS-WEIGHT-KG * WS-RATE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E716' TO WS-ERR-CODE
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
       4000-EXIT.
           EXIT.

       4010-SQL-UPDATE.
           EXEC SQL
              UPDATE QNM.APAC_PROJECT_PREMIUM
                 SET LIEN_FLAG = :HV-LIEN-FLAG,
                     UPDATED_TS = CURRENT TIMESTAMP
               WHERE PREMIUM_NO = :HV-PREMIUM-NO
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
           DISPLAY 'PREEX1X4 SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'PREEX1X4 RECORDS READ    ' WS-READ-CNT
           DISPLAY 'PREEX1X4 RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'PREEX1X4 ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
