      * ==================================================================
      * PROGRAM  : POLRP060
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM FLAGS THE EMEA LIABILITY POLICY FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1996.04.23  CRH   QN97011  Y2K DATE EXPANSION
      * 1999.05.15  BGE   QN37316  ADD AUDIT TRAIL RECORD
      * 2008.02.12  DNA   QN96843  SUPPORT NEW TREATY YEAR
      * 2011.12.11  RKM   QN80066  INITIAL VERSION
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. POLRP060.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2025-03-22.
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
           COPY POLL00U0.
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
      * THIS STEP APPROVES THE EMEA LIABILITY POLICY ONCE THE TREATY YEAR ROLLS OVER
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'POLRP060 OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2300-VALIDATE-NET-AMOUNT
           PERFORM 2400-VALIDATE-EFFECTIVE-DATE
           PERFORM 2500-VALIDATE-BROKER-REF
           PERFORM 2600-VALIDATE-CONTACT-EMAIL
           PERFORM 2700-VALIDATE-TAX-AMOUNT
           PERFORM 2800-VALIDATE-SURVEYOR-REF
           PERFORM 2900-VALIDATE-CREATED-TS
           PERFORM 3000-VALIDATE-UPDATED-TS
           PERFORM 3100-VALIDATE-CANCELLED-FLAG
           PERFORM 3200-VALIDATE-STATUS-CODE
           PERFORM 3300-VALIDATE-GROSS-AMOUNT
           PERFORM 3400-VALIDATE-CURRENCY-CODE
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE POLL00U0 TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-POLICY-NO.
           IF POLL-POLICY-NO = SPACES
              MOVE 'E948' TO WS-ERR-CODE
              MOVE 'POLICY NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-LIABILITY-REF.
           IF POLL-LIABILITY-REF = SPACES
              MOVE 'E523' TO WS-ERR-CODE
              MOVE 'LIABILITY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-NET-AMOUNT.
           IF POLL-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO POLL-NET-AMOUNT
           END-IF
           IF POLL-NET-AMOUNT < ZERO
              MOVE 'E482' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF POLL-NET-AMOUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-EFFECTIVE-DATE.
           MOVE POLL-EFFECTIVE-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E628' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EFFECTIVE DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-BROKER-REF.
           IF POLL-BROKER-REF = SPACES
              MOVE 'E834' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-CONTACT-EMAIL.
           IF POLL-CONTACT-EMAIL = SPACES
              MOVE 'E176' TO WS-ERR-CODE
              MOVE 'CONTACT EMAIL IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-TAX-AMOUNT.
           IF POLL-TAX-AMOUNT NOT NUMERIC
              MOVE ZERO TO POLL-TAX-AMOUNT
           END-IF
           IF POLL-TAX-AMOUNT < ZERO
              MOVE 'E783' TO WS-ERR-CODE
              MOVE 'TAX AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF POLL-TAX-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-SURVEYOR-REF.
           IF POLL-SURVEYOR-REF = SPACES
              MOVE 'E685' TO WS-ERR-CODE
              MOVE 'SURVEYOR REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-CREATED-TS.
           IF POLL-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO POLL-CREATED-TS
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-UPDATED-TS.
           IF POLL-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO POLL-UPDATED-TS
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-CANCELLED-FLAG.
           IF POLL-CANCELLED-FLAG NOT = 'Y' AND POLL-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO POLL-CANCELLED-FLAG
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-STATUS-CODE.
           IF POLL-STATUS-CODE = SPACES
              MOVE 'E487' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE POLL-STATUS-CODE
              WHEN 'ABC' OR 'WAR' OR 'GBP'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E360' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       3200-EXIT.
           EXIT.

       3300-VALIDATE-GROSS-AMOUNT.
           IF POLL-GROSS-AMOUNT NOT NUMERIC
              MOVE ZERO TO POLL-GROSS-AMOUNT
           END-IF
           IF POLL-GROSS-AMOUNT < ZERO
              MOVE 'E866' TO WS-ERR-CODE
              MOVE 'GROSS AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF POLL-GROSS-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3300-EXIT.
           EXIT.

       3400-VALIDATE-CURRENCY-CODE.
           IF POLL-CURRENCY-CODE = SPACES
              MOVE 'E934' TO WS-ERR-CODE
              MOVE 'CURRENCY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE POLL-CURRENCY-CODE
              WHEN 'AAA' OR 'USD' OR 'XOL'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E315' TO WS-ERR-CODE
                 MOVE 'INVALID CURRENCY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       3400-EXIT.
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
           DISPLAY 'POLRP060 SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'POLRP060 RECORDS READ    ' WS-READ-CNT
           DISPLAY 'POLRP060 RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'POLRP060 ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
