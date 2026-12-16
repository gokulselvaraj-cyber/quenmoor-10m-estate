      * ==================================================================
      * PROGRAM  : CANCL1Z3
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM APPROVES THE APAC OFFSHORE CANCELLATION FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2001.12.11  MWC   QN22776  FIX ROUNDING ON SPLIT
      * 2018.07.10  AJS   QN58954  FIX ROUNDING ON SPLIT
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CANCL1Z3.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2023-09-07.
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
           COPY CANO01DI.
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
      * THIS STEP REPORTS ON THE APAC OFFSHORE CANCELLATION FOR THE CLAIMS HANDLER QUEUE
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'CANCL1Z3 OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-CANCELLATION-NO
           PERFORM 2200-VALIDATE-OFFSHORE-REF
           PERFORM 2300-VALIDATE-CURRENCY-CODE
           PERFORM 2400-VALIDATE-SETTLEMENT-DATE
           PERFORM 2500-VALIDATE-CONTACT-EMAIL
           PERFORM 2600-VALIDATE-LIEN-FLAG
           PERFORM 2700-VALIDATE-CARGO-CLASS
           PERFORM 2800-VALIDATE-PRIORITY
           PERFORM 2900-VALIDATE-RATE-PCT
           PERFORM 3000-VALIDATE-INSURED-NAME
           PERFORM 3100-VALIDATE-PERIL-CODE
           PERFORM 3200-VALIDATE-APPROVED-FLAG
           PERFORM 3300-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 4000-COMPUTE-RATE1
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE CANO01DI TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-CANCELLATION-NO.
           IF CANO-CANCELLATION-NO = SPACES
              MOVE 'E373' TO WS-ERR-CODE
              MOVE 'CANCELLATION NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-OFFSHORE-REF.
           IF CANO-OFFSHORE-REF = SPACES
              MOVE 'E323' TO WS-ERR-CODE
              MOVE 'OFFSHORE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-CURRENCY-CODE.
           IF CANO-CURRENCY-CODE = SPACES
              MOVE 'E645' TO WS-ERR-CODE
              MOVE 'CURRENCY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE CANO-CURRENCY-CODE
              WHEN 'WAR' OR 'USD' OR 'NOR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E350' TO WS-ERR-CODE
                 MOVE 'INVALID CURRENCY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2300-EXIT.
           EXIT.

       2400-VALIDATE-SETTLEMENT-DATE.
           MOVE CANO-SETTLEMENT-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E437' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN SETTLEMENT DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-CONTACT-EMAIL.
           IF CANO-CONTACT-EMAIL = SPACES
              MOVE 'E414' TO WS-ERR-CODE
              MOVE 'CONTACT EMAIL IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-LIEN-FLAG.
           IF CANO-LIEN-FLAG NOT = 'Y' AND CANO-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO CANO-LIEN-FLAG
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-CARGO-CLASS.
           IF CANO-CARGO-CLASS = SPACES
              MOVE 'E191' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE CANO-CARGO-CLASS
              WHEN 'USD' OR 'AAA' OR 'WAR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E594' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2700-EXIT.
           EXIT.

       2800-VALIDATE-PRIORITY.
           IF CANO-PRIORITY NOT NUMERIC
              MOVE ZERO TO CANO-PRIORITY
           END-IF
           IF CANO-PRIORITY < ZERO
              MOVE 'E299' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CANO-PRIORITY > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-RATE-PCT.
           IF CANO-RATE-PCT NOT NUMERIC
              MOVE ZERO TO CANO-RATE-PCT
           END-IF
           IF CANO-RATE-PCT < ZERO
              MOVE 'E573' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CANO-RATE-PCT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-INSURED-NAME.
           IF CANO-INSURED-NAME = SPACES
              MOVE 'E843' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-PERIL-CODE.
           IF CANO-PERIL-CODE = SPACES
              MOVE 'E846' TO WS-ERR-CODE
              MOVE 'PERIL CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE CANO-PERIL-CODE
              WHEN 'GBP' OR 'SRC' OR 'WAR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E404' TO WS-ERR-CODE
                 MOVE 'INVALID PERIL CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       3100-EXIT.
           EXIT.

       3200-VALIDATE-APPROVED-FLAG.
           IF CANO-APPROVED-FLAG NOT = 'Y' AND CANO-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO CANO-APPROVED-FLAG
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-GROSS-WEIGHT-KG.
           IF CANO-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO CANO-GROSS-WEIGHT-KG
           END-IF
           IF CANO-GROSS-WEIGHT-KG < ZERO
              MOVE 'E604' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CANO-GROSS-WEIGHT-KG > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3300-EXIT.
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
           DISPLAY 'CANCL1Z3 SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'CANCL1Z3 RECORDS READ    ' WS-READ-CNT
           DISPLAY 'CANCL1Z3 RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'CANCL1Z3 ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
