      * ==================================================================
      * PROGRAM  : POLRP1LO
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM POSTS THE GULF1OFFSHORE POLICY FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1995.02.23  CRH   QN01170  TUNE CURSOR FETCH
      * 2014.12.23  HLP   QN41762  INITIAL VERSION
      * 2016.11.16  RKM   QN03706  ADD CURRENCY EDIT
      * 2020.09.07  AJS   QN40801  SUPPORT NEW TREATY YEAR
      * 2023.06.22  CRH   QN13658  SUPPORT NEW TREATY YEAR
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. POLRP1LO.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 1998-07-13.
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
           COPY POLO08AC.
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

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP RECALCULATES THE GULF1OFFSHORE POLICY WHEN THE VESSEL CHANGES FLAG
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'POLRP1LO OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2200-VALIDATE-OFFSHORE-REF
           PERFORM 2300-VALIDATE-CARGO-CLASS
           PERFORM 2400-VALIDATE-PRIORITY
           PERFORM 2500-VALIDATE-APPROVED-FLAG
           PERFORM 2600-VALIDATE-DEDUCTIBLE-AMOUNT
           PERFORM 2700-VALIDATE-VOYAGE-REF
           PERFORM 2800-VALIDATE-EFFECTIVE-DATE
           PERFORM 2900-VALIDATE-INSURED-NAME
           PERFORM 3000-VALIDATE-GROSS-AMOUNT
           PERFORM 3100-VALIDATE-BROKER-REF
           PERFORM 3200-VALIDATE-NET-AMOUNT
           PERFORM 3300-VALIDATE-LIEN-FLAG
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE POLO08AC TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-POLICY-NO.
           IF POLO-POLICY-NO = SPACES
              MOVE 'E508' TO WS-ERR-CODE
              MOVE 'POLICY NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-OFFSHORE-REF.
           IF POLO-OFFSHORE-REF = SPACES
              MOVE 'E696' TO WS-ERR-CODE
              MOVE 'OFFSHORE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-CARGO-CLASS.
           IF POLO-CARGO-CLASS = SPACES
              MOVE 'E223' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE POLO-CARGO-CLASS
              WHEN 'NOR' OR 'TRN' OR 'SRC'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E315' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2300-EXIT.
           EXIT.

       2400-VALIDATE-PRIORITY.
           IF POLO-PRIORITY NOT NUMERIC
              MOVE ZERO TO POLO-PRIORITY
           END-IF
           IF POLO-PRIORITY < ZERO
              MOVE 'E628' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF POLO-PRIORITY > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-APPROVED-FLAG.
           IF POLO-APPROVED-FLAG NOT = 'Y' AND POLO-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO POLO-APPROVED-FLAG
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-DEDUCTIBLE-AMOUNT.
           IF POLO-DEDUCTIBLE-AMOUNT NOT NUMERIC
              MOVE ZERO TO POLO-DEDUCTIBLE-AMOUNT
           END-IF
           IF POLO-DEDUCTIBLE-AMOUNT < ZERO
              MOVE 'E429' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF POLO-DEDUCTIBLE-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-VOYAGE-REF.
           IF POLO-VOYAGE-REF = SPACES
              MOVE 'E431' TO WS-ERR-CODE
              MOVE 'VOYAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-EFFECTIVE-DATE.
           MOVE POLO-EFFECTIVE-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E279' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EFFECTIVE DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-INSURED-NAME.
           IF POLO-INSURED-NAME = SPACES
              MOVE 'E407' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-GROSS-AMOUNT.
           IF POLO-GROSS-AMOUNT NOT NUMERIC
              MOVE ZERO TO POLO-GROSS-AMOUNT
           END-IF
           IF POLO-GROSS-AMOUNT < ZERO
              MOVE 'E199' TO WS-ERR-CODE
              MOVE 'GROSS AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF POLO-GROSS-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-BROKER-REF.
           IF POLO-BROKER-REF = SPACES
              MOVE 'E517' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-NET-AMOUNT.
           IF POLO-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO POLO-NET-AMOUNT
           END-IF
           IF POLO-NET-AMOUNT < ZERO
              MOVE 'E339' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF POLO-NET-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-LIEN-FLAG.
           IF POLO-LIEN-FLAG NOT = 'Y' AND POLO-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO POLO-LIEN-FLAG
           END-IF
       3300-EXIT.
           EXIT.

       4000-VALIDATE-CARGO-CLASS.
           IF POLO-CARGO-CLASS = SPACES
              MOVE 'E796' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE POLO-CARGO-CLASS
              WHEN 'NOR' OR 'WAR' OR 'USD'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E276' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       4000-EXIT.
           EXIT.

       4010-VALIDATE-NET-AMOUNT.
           IF POLO-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO POLO-NET-AMOUNT
           END-IF
           IF POLO-NET-AMOUNT < ZERO
              MOVE 'E109' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF POLO-NET-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       4010-EXIT.
           EXIT.

       4020-VALIDATE-GROSS-AMOUNT.
           IF POLO-GROSS-AMOUNT NOT NUMERIC
              MOVE ZERO TO POLO-GROSS-AMOUNT
           END-IF
           IF POLO-GROSS-AMOUNT < ZERO
              MOVE 'E998' TO WS-ERR-CODE
              MOVE 'GROSS AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF POLO-GROSS-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       4020-EXIT.
           EXIT.

       4030-VALIDATE-NET-AMOUNT.
           IF POLO-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO POLO-NET-AMOUNT
           END-IF
           IF POLO-NET-AMOUNT < ZERO
              MOVE 'E998' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF POLO-NET-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       4030-EXIT.
           EXIT.

       4040-COMPUTE-LOADING9.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (POLO-GROSS-AMOUNT * WS-RATE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E880' TO WS-ERR-CODE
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
       4040-EXIT.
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
           DISPLAY 'POLRP1LO SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'POLRP1LO RECORDS READ    ' WS-READ-CNT
           DISPLAY 'POLRP1LO RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'POLRP1LO ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
