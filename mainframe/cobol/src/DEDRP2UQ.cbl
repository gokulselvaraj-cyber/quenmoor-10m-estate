      * ==================================================================
      * PROGRAM  : DEDRP2UQ
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM REPORTS ON THE APAC1PROJECT DEDUCTIBLE FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2004.06.27  SJT   QN38853  SUPPORT NEW TREATY YEAR
      * 2010.08.12  CRH   QN15480  TUNE CURSOR FETCH
      * 2013.03.03  TVO   QN75602  INITIAL VERSION
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. DEDRP2UQ.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2010-02-27.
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
           COPY DEDP060V.
       FD  OUT-FILE
           RECORDING MODE IS F
           BLOCK CONTAINS 0 RECORDS.
       01  OUT-REC                    PIC X(400).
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
      * THIS STEP APPROVES THE APAC1PROJECT DEDUCTIBLE FOR THE CLAIMS HANDLER QUEUE
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'DEDRP2UQ OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-DEDUCTIBLE-NO
           PERFORM 2200-VALIDATE-PROJECT-REF
           PERFORM 2300-VALIDATE-STATUS-CODE
           PERFORM 2400-VALIDATE-COUNTRY-CODE
           PERFORM 2500-VALIDATE-RATE-PCT
           PERFORM 2600-VALIDATE-CONTAINER-COUNT
           PERFORM 2700-VALIDATE-NET-AMOUNT
           PERFORM 2800-VALIDATE-BROKER-REF
           PERFORM 2900-VALIDATE-CANCELLED-FLAG
           PERFORM 3000-VALIDATE-REMARKS
           PERFORM 3100-VALIDATE-VESSEL-NAME
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE DEDP060V TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-DEDUCTIBLE-NO.
           IF DEDP-DEDUCTIBLE-NO = SPACES
              MOVE 'E585' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-PROJECT-REF.
           IF DEDP-PROJECT-REF = SPACES
              MOVE 'E999' TO WS-ERR-CODE
              MOVE 'PROJECT REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-STATUS-CODE.
           IF DEDP-STATUS-CODE = SPACES
              MOVE 'E859' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE DEDP-STATUS-CODE
              WHEN 'NOR' OR 'EUR' OR 'XOL'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E200' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2300-EXIT.
           EXIT.

       2400-VALIDATE-COUNTRY-CODE.
           IF DEDP-COUNTRY-CODE = SPACES
              MOVE 'E592' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE DEDP-COUNTRY-CODE
              WHEN 'WAR' OR 'SRC' OR 'AAA'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E197' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2400-EXIT.
           EXIT.

       2500-VALIDATE-RATE-PCT.
           IF DEDP-RATE-PCT NOT NUMERIC
              MOVE ZERO TO DEDP-RATE-PCT
           END-IF
           IF DEDP-RATE-PCT < ZERO
              MOVE 'E886' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF DEDP-RATE-PCT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-CONTAINER-COUNT.
           IF DEDP-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO DEDP-CONTAINER-COUNT
           END-IF
           IF DEDP-CONTAINER-COUNT < ZERO
              MOVE 'E129' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF DEDP-CONTAINER-COUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-NET-AMOUNT.
           IF DEDP-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO DEDP-NET-AMOUNT
           END-IF
           IF DEDP-NET-AMOUNT < ZERO
              MOVE 'E796' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF DEDP-NET-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-BROKER-REF.
           IF DEDP-BROKER-REF = SPACES
              MOVE 'E248' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-CANCELLED-FLAG.
           IF DEDP-CANCELLED-FLAG NOT = 'Y' AND DEDP-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO DEDP-CANCELLED-FLAG
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-REMARKS.
           IF DEDP-REMARKS = SPACES
              MOVE 'E407' TO WS-ERR-CODE
              MOVE 'REMARKS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-VESSEL-NAME.
           IF DEDP-VESSEL-NAME = SPACES
              MOVE 'E590' TO WS-ERR-CODE
              MOVE 'VESSEL NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3100-EXIT.
           EXIT.

       4000-COMPUTE-RATE2.
      * ROUND HALF UP PER FINANCE RULING
           COMPUTE WS-WORK-AMT ROUNDED =
               (DEDP-CONTAINER-COUNT * WS-RATE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E200' TO WS-ERR-CODE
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
           DISPLAY 'DEDRP2UQ SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'DEDRP2UQ RECORDS READ    ' WS-READ-CNT
           DISPLAY 'DEDRP2UQ RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'DEDRP2UQ ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
