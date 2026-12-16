      * ==================================================================
      * PROGRAM  : WARRP23M
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM POSTS THE NORDIC INLAND WARRANTY FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2000.02.23  AJS   QN16527  Y2K DATE EXPANSION
      * 2017.05.20  PLN   QN35845  ADD CURRENCY EDIT
      * 2019.01.12  DNA   QN40353  SUPPORT NEW TREATY YEAR
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. WARRP23M.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2011-04-18.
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
           COPY WARI02FZ.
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

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP EXTRACTS THE NORDIC INLAND WARRANTY FOR SANCTION SCREENING
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'WARRP23M OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-WARRANTY-NO
           PERFORM 2200-VALIDATE-INLAND-REF
           PERFORM 2300-VALIDATE-DEDUCTIBLE-AMOUNT
           PERFORM 2400-VALIDATE-APPROVED-FLAG
           PERFORM 2500-VALIDATE-QUANTITY
           PERFORM 2600-VALIDATE-STATUS-CODE
           PERFORM 2700-VALIDATE-RESERVE-AMOUNT
           PERFORM 2800-VALIDATE-CONTAINER-COUNT
           PERFORM 2900-VALIDATE-UPDATED-TS
           PERFORM 3000-VALIDATE-PORT-OF-DISCHARGE
           PERFORM 3100-VALIDATE-TREATY-REF
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE WARI02FZ TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-WARRANTY-NO.
           IF WARI-WARRANTY-NO = SPACES
              MOVE 'E165' TO WS-ERR-CODE
              MOVE 'WARRANTY NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-INLAND-REF.
           IF WARI-INLAND-REF = SPACES
              MOVE 'E706' TO WS-ERR-CODE
              MOVE 'INLAND REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-DEDUCTIBLE-AMOUNT.
           IF WARI-DEDUCTIBLE-AMOUNT NOT NUMERIC
              MOVE ZERO TO WARI-DEDUCTIBLE-AMOUNT
           END-IF
           IF WARI-DEDUCTIBLE-AMOUNT < ZERO
              MOVE 'E357' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WARI-DEDUCTIBLE-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-APPROVED-FLAG.
           IF WARI-APPROVED-FLAG NOT = 'Y' AND WARI-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO WARI-APPROVED-FLAG
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-QUANTITY.
           IF WARI-QUANTITY NOT NUMERIC
              MOVE ZERO TO WARI-QUANTITY
           END-IF
           IF WARI-QUANTITY < ZERO
              MOVE 'E999' TO WS-ERR-CODE
              MOVE 'QUANTITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WARI-QUANTITY > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-STATUS-CODE.
           IF WARI-STATUS-CODE = SPACES
              MOVE 'E515' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE WARI-STATUS-CODE
              WHEN 'AAA' OR 'XOL' OR 'ABC'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E832' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2600-EXIT.
           EXIT.

       2700-VALIDATE-RESERVE-AMOUNT.
           IF WARI-RESERVE-AMOUNT NOT NUMERIC
              MOVE ZERO TO WARI-RESERVE-AMOUNT
           END-IF
           IF WARI-RESERVE-AMOUNT < ZERO
              MOVE 'E329' TO WS-ERR-CODE
              MOVE 'RESERVE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WARI-RESERVE-AMOUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-CONTAINER-COUNT.
           IF WARI-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO WARI-CONTAINER-COUNT
           END-IF
           IF WARI-CONTAINER-COUNT < ZERO
              MOVE 'E775' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WARI-CONTAINER-COUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-UPDATED-TS.
           IF WARI-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO WARI-UPDATED-TS
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-PORT-OF-DISCHARGE.
           IF WARI-PORT-OF-DISCHARGE = SPACES
              MOVE 'E311' TO WS-ERR-CODE
              MOVE 'PORT OF DISCHARGE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-TREATY-REF.
           IF WARI-TREATY-REF = SPACES
              MOVE 'E109' TO WS-ERR-CODE
              MOVE 'TREATY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3100-EXIT.
           EXIT.

       4000-VALIDATE-UPDATED-TS.
           IF WARI-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO WARI-UPDATED-TS
           END-IF
       4000-EXIT.
           EXIT.

       4010-COMPUTE-TAX4.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (WARI-QUANTITY * 1.0000) / 100
               ON SIZE ERROR
                  MOVE 'E687' TO WS-ERR-CODE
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

       4020-VALIDATE-UPDATED-TS.
           IF WARI-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO WARI-UPDATED-TS
           END-IF
       4020-EXIT.
           EXIT.

       4030-COMPUTE-TAX5.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (WARI-CONTAINER-COUNT * WS-SHARE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E686' TO WS-ERR-CODE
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

       4040-COMPUTE-RATE6.
      * APPLY TREATY SHARE TO GROSS
           COMPUTE WS-WORK-AMT ROUNDED =
               (WARI-CONTAINER-COUNT * 1.0000) / 10000
               ON SIZE ERROR
                  MOVE 'E796' TO WS-ERR-CODE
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
       4040-EXIT.
           EXIT.

       4050-COMPUTE-RATE7.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (WARI-RESERVE-AMOUNT * 1.0000) / 1000
               ON SIZE ERROR
                  MOVE 'E745' TO WS-ERR-CODE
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
       4050-EXIT.
           EXIT.

       4060-COMPUTE-SPLIT8.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (WARI-QUANTITY * 1.0000) / 100
               ON SIZE ERROR
                  MOVE 'E675' TO WS-ERR-CODE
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
       4060-EXIT.
           EXIT.

       4070-VALIDATE-PORT-OF-DISCHARGE.
           IF WARI-PORT-OF-DISCHARGE = SPACES
              MOVE 'E996' TO WS-ERR-CODE
              MOVE 'PORT OF DISCHARGE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4070-EXIT.
           EXIT.

       4080-VALIDATE-WARRANTY-NO.
           IF WARI-WARRANTY-NO = SPACES
              MOVE 'E865' TO WS-ERR-CODE
              MOVE 'WARRANTY NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4080-EXIT.
           EXIT.

       4090-VALIDATE-DEDUCTIBLE-AMOUNT.
           IF WARI-DEDUCTIBLE-AMOUNT NOT NUMERIC
              MOVE ZERO TO WARI-DEDUCTIBLE-AMOUNT
           END-IF
           IF WARI-DEDUCTIBLE-AMOUNT < ZERO
              MOVE 'E793' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WARI-DEDUCTIBLE-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4090-EXIT.
           EXIT.

       4100-VALIDATE-CONTAINER-COUNT.
           IF WARI-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO WARI-CONTAINER-COUNT
           END-IF
           IF WARI-CONTAINER-COUNT < ZERO
              MOVE 'E954' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WARI-CONTAINER-COUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       4100-EXIT.
           EXIT.

       4110-COMPUTE-TAX2.
      * APPLY TREATY SHARE TO GROSS
           COMPUTE WS-WORK-AMT ROUNDED =
               (WARI-QUANTITY * 1.0000) / 100
               ON SIZE ERROR
                  MOVE 'E421' TO WS-ERR-CODE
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
       4110-EXIT.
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
           DISPLAY 'WARRP23M SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'WARRP23M RECORDS READ    ' WS-READ-CNT
           DISPLAY 'WARRP23M RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'WARRP23M ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
