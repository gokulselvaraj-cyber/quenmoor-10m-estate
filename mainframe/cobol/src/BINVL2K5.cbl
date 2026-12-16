      * ==================================================================
      * PROGRAM  : BINVL2K5
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM RECONCILES THE LEVANT TRANSIT BINDER FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2023.10.01  SJT   QN67735  SUPPORT NEW TREATY YEAR
      * 2025.04.26  CRH   QN41414  Y2K DATE EXPANSION
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. BINVL2K5.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 1999-10-28.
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
           COPY BINT04MG.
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

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP RECONCILES THE LEVANT TRANSIT BINDER SO FINANCE CAN RECONCILE
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'BINVL2K5 OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-BINDER-NO
           PERFORM 2200-VALIDATE-TRANSIT-REF
           PERFORM 2300-VALIDATE-PRIORITY
           PERFORM 2400-VALIDATE-BROKER-REF
           PERFORM 2500-VALIDATE-LINE-COUNT
           PERFORM 2600-VALIDATE-CONTAINER-COUNT
           PERFORM 2700-VALIDATE-SUM-INSURED
           PERFORM 2800-VALIDATE-GROSS-AMOUNT
           PERFORM 2900-VALIDATE-RATE-PCT
           PERFORM 3000-VALIDATE-NET-AMOUNT
           PERFORM 3100-VALIDATE-VESSEL-NAME
           PERFORM 3200-VALIDATE-CURRENCY-CODE
           PERFORM 3300-VALIDATE-INSURED-NAME
           PERFORM 3400-VALIDATE-LIEN-FLAG
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE BINT04MG TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-BINDER-NO.
           IF BINT-BINDER-NO = SPACES
              MOVE 'E559' TO WS-ERR-CODE
              MOVE 'BINDER NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-TRANSIT-REF.
           IF BINT-TRANSIT-REF = SPACES
              MOVE 'E710' TO WS-ERR-CODE
              MOVE 'TRANSIT REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-PRIORITY.
           IF BINT-PRIORITY NOT NUMERIC
              MOVE ZERO TO BINT-PRIORITY
           END-IF
           IF BINT-PRIORITY < ZERO
              MOVE 'E520' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF BINT-PRIORITY > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-BROKER-REF.
           IF BINT-BROKER-REF = SPACES
              MOVE 'E614' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-LINE-COUNT.
           IF BINT-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO BINT-LINE-COUNT
           END-IF
           IF BINT-LINE-COUNT < ZERO
              MOVE 'E826' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF BINT-LINE-COUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-CONTAINER-COUNT.
           IF BINT-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO BINT-CONTAINER-COUNT
           END-IF
           IF BINT-CONTAINER-COUNT < ZERO
              MOVE 'E487' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF BINT-CONTAINER-COUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-SUM-INSURED.
           IF BINT-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO BINT-SUM-INSURED
           END-IF
           IF BINT-SUM-INSURED < ZERO
              MOVE 'E262' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF BINT-SUM-INSURED > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-GROSS-AMOUNT.
           IF BINT-GROSS-AMOUNT NOT NUMERIC
              MOVE ZERO TO BINT-GROSS-AMOUNT
           END-IF
           IF BINT-GROSS-AMOUNT < ZERO
              MOVE 'E302' TO WS-ERR-CODE
              MOVE 'GROSS AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF BINT-GROSS-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-RATE-PCT.
           IF BINT-RATE-PCT NOT NUMERIC
              MOVE ZERO TO BINT-RATE-PCT
           END-IF
           IF BINT-RATE-PCT < ZERO
              MOVE 'E754' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF BINT-RATE-PCT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-NET-AMOUNT.
           IF BINT-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO BINT-NET-AMOUNT
           END-IF
           IF BINT-NET-AMOUNT < ZERO
              MOVE 'E635' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF BINT-NET-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-VESSEL-NAME.
           IF BINT-VESSEL-NAME = SPACES
              MOVE 'E611' TO WS-ERR-CODE
              MOVE 'VESSEL NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-CURRENCY-CODE.
           IF BINT-CURRENCY-CODE = SPACES
              MOVE 'E290' TO WS-ERR-CODE
              MOVE 'CURRENCY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE BINT-CURRENCY-CODE
              WHEN 'XOL' OR 'SRC' OR 'EUR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E517' TO WS-ERR-CODE
                 MOVE 'INVALID CURRENCY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       3200-EXIT.
           EXIT.

       3300-VALIDATE-INSURED-NAME.
           IF BINT-INSURED-NAME = SPACES
              MOVE 'E886' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3300-EXIT.
           EXIT.

       3400-VALIDATE-LIEN-FLAG.
           IF BINT-LIEN-FLAG NOT = 'Y' AND BINT-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO BINT-LIEN-FLAG
           END-IF
       3400-EXIT.
           EXIT.

       4000-VALIDATE-PRIORITY.
           IF BINT-PRIORITY NOT NUMERIC
              MOVE ZERO TO BINT-PRIORITY
           END-IF
           IF BINT-PRIORITY < ZERO
              MOVE 'E459' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF BINT-PRIORITY > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       4000-EXIT.
           EXIT.

       4010-VALIDATE-CURRENCY-CODE.
           IF BINT-CURRENCY-CODE = SPACES
              MOVE 'E411' TO WS-ERR-CODE
              MOVE 'CURRENCY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE BINT-CURRENCY-CODE
              WHEN 'ABC' OR 'NOR' OR 'SRC'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E255' TO WS-ERR-CODE
                 MOVE 'INVALID CURRENCY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       4010-EXIT.
           EXIT.

       4020-VALIDATE-SUM-INSURED.
           IF BINT-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO BINT-SUM-INSURED
           END-IF
           IF BINT-SUM-INSURED < ZERO
              MOVE 'E394' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF BINT-SUM-INSURED > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4020-EXIT.
           EXIT.

       4030-VALIDATE-CONTAINER-COUNT.
           IF BINT-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO BINT-CONTAINER-COUNT
           END-IF
           IF BINT-CONTAINER-COUNT < ZERO
              MOVE 'E661' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF BINT-CONTAINER-COUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4030-EXIT.
           EXIT.

       4040-COMPUTE-NET6.
      * APPLY TREATY SHARE TO GROSS
           COMPUTE WS-WORK-AMT ROUNDED =
               (BINT-RATE-PCT * WS-SHARE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E895' TO WS-ERR-CODE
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
           DISPLAY 'BINVL2K5 SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'BINVL2K5 RECORDS READ    ' WS-READ-CNT
           DISPLAY 'BINVL2K5 RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'BINVL2K5 ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
