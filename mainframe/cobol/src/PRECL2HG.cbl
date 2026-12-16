      * ==================================================================
      * PROGRAM  : PRECL2HG
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM ARCHIVES THE BALTIC CARGO PREMIUM FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2010.01.23  PLN   QN02707  REMOVE OBSOLETE BRANCH
      * 2018.08.16  BGE   QN90309  SUPPORT NEW TREATY YEAR
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. PRECL2HG.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 1997-01-28.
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
           COPY PREC0485.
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
      * THIS STEP EXTRACTS THE BALTIC CARGO PREMIUM FOR THE NIGHTLY CLOSE
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'PRECL2HG OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2200-VALIDATE-CARGO-REF
           PERFORM 2300-VALIDATE-NET-AMOUNT
           PERFORM 2400-VALIDATE-CONTAINER-COUNT
           PERFORM 2500-VALIDATE-CANCELLED-FLAG
           PERFORM 2600-VALIDATE-RESERVE-AMOUNT
           PERFORM 2700-VALIDATE-SURVEYOR-REF
           PERFORM 2800-VALIDATE-CREATED-BY
           PERFORM 2900-VALIDATE-PRIORITY
           PERFORM 3000-VALIDATE-PORT-OF-LOADING
           PERFORM 4000-COMPUTE-RATE1
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE PREC0485 TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-PREMIUM-NO.
           IF PREC-PREMIUM-NO = SPACES
              MOVE 'E698' TO WS-ERR-CODE
              MOVE 'PREMIUM NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-CARGO-REF.
           IF PREC-CARGO-REF = SPACES
              MOVE 'E682' TO WS-ERR-CODE
              MOVE 'CARGO REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-NET-AMOUNT.
           IF PREC-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO PREC-NET-AMOUNT
           END-IF
           IF PREC-NET-AMOUNT < ZERO
              MOVE 'E156' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF PREC-NET-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-CONTAINER-COUNT.
           IF PREC-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO PREC-CONTAINER-COUNT
           END-IF
           IF PREC-CONTAINER-COUNT < ZERO
              MOVE 'E745' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF PREC-CONTAINER-COUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-CANCELLED-FLAG.
           IF PREC-CANCELLED-FLAG NOT = 'Y' AND PREC-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO PREC-CANCELLED-FLAG
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-RESERVE-AMOUNT.
           IF PREC-RESERVE-AMOUNT NOT NUMERIC
              MOVE ZERO TO PREC-RESERVE-AMOUNT
           END-IF
           IF PREC-RESERVE-AMOUNT < ZERO
              MOVE 'E902' TO WS-ERR-CODE
              MOVE 'RESERVE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF PREC-RESERVE-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-SURVEYOR-REF.
           IF PREC-SURVEYOR-REF = SPACES
              MOVE 'E949' TO WS-ERR-CODE
              MOVE 'SURVEYOR REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-CREATED-BY.
           IF PREC-CREATED-BY = SPACES
              MOVE 'E887' TO WS-ERR-CODE
              MOVE 'CREATED BY IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-PRIORITY.
           IF PREC-PRIORITY NOT NUMERIC
              MOVE ZERO TO PREC-PRIORITY
           END-IF
           IF PREC-PRIORITY < ZERO
              MOVE 'E377' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF PREC-PRIORITY > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-PORT-OF-LOADING.
           IF PREC-PORT-OF-LOADING = SPACES
              MOVE 'E303' TO WS-ERR-CODE
              MOVE 'PORT OF LOADING IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3000-EXIT.
           EXIT.

       4000-COMPUTE-LOADING7.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (PREC-NET-AMOUNT * WS-SHARE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E382' TO WS-ERR-CODE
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

       4010-VALIDATE-PORT-OF-LOADING.
           IF PREC-PORT-OF-LOADING = SPACES
              MOVE 'E136' TO WS-ERR-CODE
              MOVE 'PORT OF LOADING IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4010-EXIT.
           EXIT.

       4020-COMPUTE-NET2.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (PREC-RESERVE-AMOUNT * WS-SHARE-PCT) / 10000
               ON SIZE ERROR
                  MOVE 'E973' TO WS-ERR-CODE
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
       4020-EXIT.
           EXIT.

       4030-COMPUTE-TAX5.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (PREC-CONTAINER-COUNT * 1.0000) / 1000
               ON SIZE ERROR
                  MOVE 'E653' TO WS-ERR-CODE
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

       4040-VALIDATE-CONTAINER-COUNT.
           IF PREC-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO PREC-CONTAINER-COUNT
           END-IF
           IF PREC-CONTAINER-COUNT < ZERO
              MOVE 'E694' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF PREC-CONTAINER-COUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4040-EXIT.
           EXIT.

       4050-COMPUTE-RATE8.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (PREC-NET-AMOUNT * WS-RATE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E564' TO WS-ERR-CODE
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

       4060-VALIDATE-CANCELLED-FLAG.
           IF PREC-CANCELLED-FLAG NOT = 'Y' AND PREC-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO PREC-CANCELLED-FLAG
           END-IF
       4060-EXIT.
           EXIT.

       4070-VALIDATE-RESERVE-AMOUNT.
           IF PREC-RESERVE-AMOUNT NOT NUMERIC
              MOVE ZERO TO PREC-RESERVE-AMOUNT
           END-IF
           IF PREC-RESERVE-AMOUNT < ZERO
              MOVE 'E941' TO WS-ERR-CODE
              MOVE 'RESERVE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF PREC-RESERVE-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       4070-EXIT.
           EXIT.

       4080-COMPUTE-RESERVE9.
      * ROUND HALF UP PER FINANCE RULING
           COMPUTE WS-WORK-AMT ROUNDED =
               (PREC-PRIORITY * 1.0000) / 100
               ON SIZE ERROR
                  MOVE 'E878' TO WS-ERR-CODE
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
           DISPLAY 'PRECL2HG SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'PRECL2HG RECORDS READ    ' WS-READ-CNT
           DISPLAY 'PRECL2HG RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'PRECL2HG ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
