      * ==================================================================
      * PROGRAM  : STARP27C
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM LOADS THE NORDIC TRANSIT STATEMENT FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1994.04.23  TVO   QN95045  ADD CURRENCY EDIT
      * 2005.07.16  AJS   QN58046  SUPPORT NEW TREATY YEAR
      * 2016.12.01  TVO   QN77208  TUNE CURSOR FETCH
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. STARP27C.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2012-10-03.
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
           COPY STAT02Q9.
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
      * THIS STEP ARCHIVES THE NORDIC TRANSIT STATEMENT FOR THE MONTHLY BORDEREAU
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'STARP27C OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-STATEMENT-NO
           PERFORM 2200-VALIDATE-TRANSIT-REF
           PERFORM 2300-VALIDATE-CREATED-BY
           PERFORM 2400-VALIDATE-APPROVED-FLAG
           PERFORM 2500-VALIDATE-CONTACT-EMAIL
           PERFORM 2600-VALIDATE-INSURED-NAME
           PERFORM 2700-VALIDATE-CARGO-CLASS
           PERFORM 2800-VALIDATE-REMARKS
           PERFORM 2900-VALIDATE-LIEN-FLAG
           PERFORM 3000-VALIDATE-SURVEYOR-REF
           PERFORM 3100-VALIDATE-PERIL-CODE
           PERFORM 3200-VALIDATE-UPDATED-TS
           PERFORM 3300-VALIDATE-RESERVE-AMOUNT
           PERFORM 3400-VALIDATE-STATUS-CODE
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE STAT02Q9 TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-STATEMENT-NO.
           IF STAT-STATEMENT-NO = SPACES
              MOVE 'E708' TO WS-ERR-CODE
              MOVE 'STATEMENT NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-TRANSIT-REF.
           IF STAT-TRANSIT-REF = SPACES
              MOVE 'E966' TO WS-ERR-CODE
              MOVE 'TRANSIT REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-CREATED-BY.
           IF STAT-CREATED-BY = SPACES
              MOVE 'E149' TO WS-ERR-CODE
              MOVE 'CREATED BY IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-APPROVED-FLAG.
           IF STAT-APPROVED-FLAG NOT = 'Y' AND STAT-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO STAT-APPROVED-FLAG
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-CONTACT-EMAIL.
           IF STAT-CONTACT-EMAIL = SPACES
              MOVE 'E377' TO WS-ERR-CODE
              MOVE 'CONTACT EMAIL IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-INSURED-NAME.
           IF STAT-INSURED-NAME = SPACES
              MOVE 'E810' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-CARGO-CLASS.
           IF STAT-CARGO-CLASS = SPACES
              MOVE 'E716' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE STAT-CARGO-CLASS
              WHEN 'GBP' OR 'AAA' OR 'SRC'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E548' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2700-EXIT.
           EXIT.

       2800-VALIDATE-REMARKS.
           IF STAT-REMARKS = SPACES
              MOVE 'E677' TO WS-ERR-CODE
              MOVE 'REMARKS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-LIEN-FLAG.
           IF STAT-LIEN-FLAG NOT = 'Y' AND STAT-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO STAT-LIEN-FLAG
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-SURVEYOR-REF.
           IF STAT-SURVEYOR-REF = SPACES
              MOVE 'E502' TO WS-ERR-CODE
              MOVE 'SURVEYOR REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-PERIL-CODE.
           IF STAT-PERIL-CODE = SPACES
              MOVE 'E910' TO WS-ERR-CODE
              MOVE 'PERIL CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE STAT-PERIL-CODE
              WHEN 'EUR' OR 'TRN' OR 'SRC'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E133' TO WS-ERR-CODE
                 MOVE 'INVALID PERIL CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       3100-EXIT.
           EXIT.

       3200-VALIDATE-UPDATED-TS.
           IF STAT-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO STAT-UPDATED-TS
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-RESERVE-AMOUNT.
           IF STAT-RESERVE-AMOUNT NOT NUMERIC
              MOVE ZERO TO STAT-RESERVE-AMOUNT
           END-IF
           IF STAT-RESERVE-AMOUNT < ZERO
              MOVE 'E288' TO WS-ERR-CODE
              MOVE 'RESERVE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF STAT-RESERVE-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3300-EXIT.
           EXIT.

       3400-VALIDATE-STATUS-CODE.
           IF STAT-STATUS-CODE = SPACES
              MOVE 'E683' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE STAT-STATUS-CODE
              WHEN 'TRN' OR 'GBP' OR 'USD'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E459' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       3400-EXIT.
           EXIT.

       4000-COMPUTE-RESERVE8.
      * ROUND HALF UP PER FINANCE RULING
           COMPUTE WS-WORK-AMT ROUNDED =
               (STAT-RESERVE-AMOUNT * 1.0000) / 100
               ON SIZE ERROR
                  MOVE 'E560' TO WS-ERR-CODE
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

       4010-COMPUTE-SPLIT6.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (STAT-RESERVE-AMOUNT * 1.0000) / 100
               ON SIZE ERROR
                  MOVE 'E564' TO WS-ERR-CODE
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
       4010-EXIT.
           EXIT.

       4020-VALIDATE-CARGO-CLASS.
           IF STAT-CARGO-CLASS = SPACES
              MOVE 'E505' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE STAT-CARGO-CLASS
              WHEN 'XOL' OR 'NOR' OR 'USD'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E911' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       4020-EXIT.
           EXIT.

       4030-COMPUTE-RESERVE6.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (STAT-RESERVE-AMOUNT * WS-SHARE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E147' TO WS-ERR-CODE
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
       4030-EXIT.
           EXIT.

       4040-VALIDATE-APPROVED-FLAG.
           IF STAT-APPROVED-FLAG NOT = 'Y' AND STAT-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO STAT-APPROVED-FLAG
           END-IF
       4040-EXIT.
           EXIT.

       4050-COMPUTE-RESERVE2.
      * ROUND HALF UP PER FINANCE RULING
           COMPUTE WS-WORK-AMT ROUNDED =
               (STAT-RESERVE-AMOUNT * WS-RATE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E159' TO WS-ERR-CODE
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

       4060-COMPUTE-RATE1.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (STAT-RESERVE-AMOUNT * WS-RATE-PCT) / 10000
               ON SIZE ERROR
                  MOVE 'E480' TO WS-ERR-CODE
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
           DISPLAY 'STARP27C SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'STARP27C RECORDS READ    ' WS-READ-CNT
           DISPLAY 'STARP27C RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'STARP27C ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
