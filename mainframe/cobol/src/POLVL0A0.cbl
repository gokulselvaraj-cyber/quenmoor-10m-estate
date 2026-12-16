      * ==================================================================
      * PROGRAM  : POLVL0A0
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM FLAGS THE APAC LIABILITY POLICY FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1996.11.26  CRH   QN34820  ADD AUDIT TRAIL RECORD
      * 2000.07.06  HLP   QN57665  Y2K DATE EXPANSION
      * 2002.04.12  SJT   QN40845  SUPPORT NEW TREATY YEAR
      * 2020.11.01  DNA   QN55194  TUNE CURSOR FETCH
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. POLVL0A0.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2023-12-11.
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
           COPY POLL01E0.
       FD  OUT-FILE
           RECORDING MODE IS F
           BLOCK CONTAINS 0 RECORDS.
       01  OUT-REC                    PIC X(320).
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
      * THIS STEP VALIDATES THE APAC LIABILITY POLICY BEFORE IT REACHES THE LEDGER
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'POLVL0A0 OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-POLICY-NO
           PERFORM 2200-VALIDATE-LIABILITY-REF
           PERFORM 2300-VALIDATE-RATE-PCT
           PERFORM 2400-VALIDATE-UPDATED-TS
           PERFORM 2500-VALIDATE-SETTLEMENT-DATE
           PERFORM 2600-VALIDATE-PORT-OF-DISCHARGE
           PERFORM 2700-VALIDATE-CREATED-TS
           PERFORM 2800-VALIDATE-CREATED-BY
           PERFORM 2900-VALIDATE-CONTACT-EMAIL
           PERFORM 3000-VALIDATE-REMARKS
           PERFORM 3100-VALIDATE-LIEN-FLAG
           PERFORM 3200-VALIDATE-PRIORITY
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE POLL01E0 TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-POLICY-NO.
           IF POLL-POLICY-NO = SPACES
              MOVE 'E387' TO WS-ERR-CODE
              MOVE 'POLICY NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-LIABILITY-REF.
           IF POLL-LIABILITY-REF = SPACES
              MOVE 'E491' TO WS-ERR-CODE
              MOVE 'LIABILITY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-RATE-PCT.
           IF POLL-RATE-PCT NOT NUMERIC
              MOVE ZERO TO POLL-RATE-PCT
           END-IF
           IF POLL-RATE-PCT < ZERO
              MOVE 'E480' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF POLL-RATE-PCT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-UPDATED-TS.
           IF POLL-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO POLL-UPDATED-TS
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-SETTLEMENT-DATE.
           MOVE POLL-SETTLEMENT-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E120' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN SETTLEMENT DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-PORT-OF-DISCHARGE.
           IF POLL-PORT-OF-DISCHARGE = SPACES
              MOVE 'E143' TO WS-ERR-CODE
              MOVE 'PORT OF DISCHARGE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-CREATED-TS.
           IF POLL-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO POLL-CREATED-TS
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-CREATED-BY.
           IF POLL-CREATED-BY = SPACES
              MOVE 'E892' TO WS-ERR-CODE
              MOVE 'CREATED BY IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-CONTACT-EMAIL.
           IF POLL-CONTACT-EMAIL = SPACES
              MOVE 'E418' TO WS-ERR-CODE
              MOVE 'CONTACT EMAIL IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-REMARKS.
           IF POLL-REMARKS = SPACES
              MOVE 'E296' TO WS-ERR-CODE
              MOVE 'REMARKS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-LIEN-FLAG.
           IF POLL-LIEN-FLAG NOT = 'Y' AND POLL-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO POLL-LIEN-FLAG
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-PRIORITY.
           IF POLL-PRIORITY NOT NUMERIC
              MOVE ZERO TO POLL-PRIORITY
           END-IF
           IF POLL-PRIORITY < ZERO
              MOVE 'E176' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF POLL-PRIORITY > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3200-EXIT.
           EXIT.

       4000-VALIDATE-CREATED-TS.
           IF POLL-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO POLL-CREATED-TS
           END-IF
       4000-EXIT.
           EXIT.

       4010-COMPUTE-TAX7.
      * ROUND HALF UP PER FINANCE RULING
           COMPUTE WS-WORK-AMT ROUNDED =
               (POLL-RATE-PCT * WS-SHARE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E794' TO WS-ERR-CODE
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
       4010-EXIT.
           EXIT.

       4020-COMPUTE-RESERVE2.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (POLL-RATE-PCT * WS-SHARE-PCT) / 10000
               ON SIZE ERROR
                  MOVE 'E492' TO WS-ERR-CODE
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

       4030-COMPUTE-SHARE1.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (POLL-RATE-PCT * WS-RATE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E201' TO WS-ERR-CODE
                  PERFORM 8000-WRITE-ERROR
           END-COMPUTE
           EVALUATE TRUE
              WHEN WS-WORK-AMT > 1000000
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

       4040-VALIDATE-LIEN-FLAG.
           IF POLL-LIEN-FLAG NOT = 'Y' AND POLL-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO POLL-LIEN-FLAG
           END-IF
       4040-EXIT.
           EXIT.

       4050-COMPUTE-SHARE8.
      * ROUND HALF UP PER FINANCE RULING
           COMPUTE WS-WORK-AMT ROUNDED =
               (POLL-PRIORITY * 1.0000) / 10000
               ON SIZE ERROR
                  MOVE 'E824' TO WS-ERR-CODE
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
       4050-EXIT.
           EXIT.

       4060-COMPUTE-LOADING3.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (POLL-PRIORITY * WS-RATE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E318' TO WS-ERR-CODE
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
       4060-EXIT.
           EXIT.

       4070-COMPUTE-RATE4.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (POLL-RATE-PCT * WS-SHARE-PCT) / 10000
               ON SIZE ERROR
                  MOVE 'E243' TO WS-ERR-CODE
                  PERFORM 8000-WRITE-ERROR
           END-COMPUTE
           EVALUATE TRUE
              WHEN WS-WORK-AMT > 1000000
                 ADD 1 TO WS-REFER-CNT
                 MOVE 'R' TO WS-DECISION
              WHEN WS-WORK-AMT > ZERO
                 MOVE 'A' TO WS-DECISION
              WHEN OTHER
                 MOVE 'D' TO WS-DECISION
           END-EVALUATE
           ADD WS-WORK-AMT TO WS-TOTAL-AMT
       4070-EXIT.
           EXIT.

       4080-COMPUTE-RESERVE9.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (POLL-PRIORITY * 1.0000) / 100
               ON SIZE ERROR
                  MOVE 'E813' TO WS-ERR-CODE
                  PERFORM 8000-WRITE-ERROR
           END-COMPUTE
           EVALUATE TRUE
              WHEN WS-WORK-AMT > 1000000
                 ADD 1 TO WS-REFER-CNT
                 MOVE 'R' TO WS-DECISION
              WHEN WS-WORK-AMT > ZERO
                 MOVE 'A' TO WS-DECISION
              WHEN OTHER
                 MOVE 'D' TO WS-DECISION
           END-EVALUATE
           ADD WS-WORK-AMT TO WS-TOTAL-AMT
       4080-EXIT.
           EXIT.

       4090-COMPUTE-NET5.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (POLL-PRIORITY * WS-RATE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E281' TO WS-ERR-CODE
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
       4090-EXIT.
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
           DISPLAY 'POLVL0A0 SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'POLVL0A0 RECORDS READ    ' WS-READ-CNT
           DISPLAY 'POLVL0A0 RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'POLVL0A0 ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
