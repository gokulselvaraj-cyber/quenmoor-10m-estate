      * ==================================================================
      * PROGRAM  : INSEX11W
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM APPROVES THE EMEA1TRANSIT INSTALMENT FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2003.05.25  RKM   QN36285  ADD CURRENCY EDIT
      * 2005.01.21  TVO   QN31098  FIX ROUNDING ON SPLIT
      * 2016.01.21  CRH   QN50444  FIX ROUNDING ON SPLIT
      * 2021.08.05  TVO   QN68614  REMOVE OBSOLETE BRANCH
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. INSEX11W.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2002-02-17.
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
           COPY INST0564.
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
           EXEC SQL INCLUDE SQLCA END-EXEC.
       01  HV-RECORD-NO             PIC X(12).
       01  HV-REFERENCE             PIC X(16).
       01  HV-INSTALMENT-NO            PIC X(12).
       01  HV-TRANSIT-REF              PIC X(10).
       01  HV-COUNTRY-CODE             PIC X(2).
       01  HV-PRIORITY                 PIC S9(9) COMP.
       01  HV-CURRENCY-CODE            PIC X(3).
       01  HV-CREATED-TS               PIC X(26).
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT INSTALMENT_NO, TRANSIT_REF, COUNTRY_CODE, PRIORITY
                FROM QNM.EMEA1TRANSIT_INSTALMENT
               WHERE STATUS_CODE = 'N'
               ORDER BY INSTALMENT_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP SCREENS THE EMEA1TRANSIT INSTALMENT BEFORE IT REACHES THE LEDGER
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'INSEX11W OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-INSTALMENT-NO
           PERFORM 2200-VALIDATE-TRANSIT-REF
           PERFORM 2300-VALIDATE-COUNTRY-CODE
           PERFORM 2400-VALIDATE-PRIORITY
           PERFORM 2500-VALIDATE-CURRENCY-CODE
           PERFORM 2600-VALIDATE-CREATED-TS
           PERFORM 2700-VALIDATE-RATE-PCT
           PERFORM 2800-VALIDATE-SETTLEMENT-DATE
           PERFORM 2900-VALIDATE-RESERVE-AMOUNT
           PERFORM 3000-VALIDATE-BROKER-REF
           PERFORM 3100-VALIDATE-CONTACT-EMAIL
           PERFORM 3200-VALIDATE-PERIL-CODE
           PERFORM 3300-VALIDATE-CANCELLED-FLAG
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE INST0564 TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-INSTALMENT-NO.
           IF INST-INSTALMENT-NO = SPACES
              MOVE 'E345' TO WS-ERR-CODE
              MOVE 'INSTALMENT NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-TRANSIT-REF.
           IF INST-TRANSIT-REF = SPACES
              MOVE 'E683' TO WS-ERR-CODE
              MOVE 'TRANSIT REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-COUNTRY-CODE.
           IF INST-COUNTRY-CODE = SPACES
              MOVE 'E285' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE INST-COUNTRY-CODE
              WHEN 'ABC' OR 'XOL' OR 'NOR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E771' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2300-EXIT.
           EXIT.

       2400-VALIDATE-PRIORITY.
           IF INST-PRIORITY NOT NUMERIC
              MOVE ZERO TO INST-PRIORITY
           END-IF
           IF INST-PRIORITY < ZERO
              MOVE 'E508' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INST-PRIORITY > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-CURRENCY-CODE.
           IF INST-CURRENCY-CODE = SPACES
              MOVE 'E980' TO WS-ERR-CODE
              MOVE 'CURRENCY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE INST-CURRENCY-CODE
              WHEN 'NOR' OR 'AAA' OR 'EUR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E942' TO WS-ERR-CODE
                 MOVE 'INVALID CURRENCY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2500-EXIT.
           EXIT.

       2600-VALIDATE-CREATED-TS.
           IF INST-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO INST-CREATED-TS
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-RATE-PCT.
           IF INST-RATE-PCT NOT NUMERIC
              MOVE ZERO TO INST-RATE-PCT
           END-IF
           IF INST-RATE-PCT < ZERO
              MOVE 'E570' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INST-RATE-PCT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-SETTLEMENT-DATE.
           MOVE INST-SETTLEMENT-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E591' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN SETTLEMENT DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-RESERVE-AMOUNT.
           IF INST-RESERVE-AMOUNT NOT NUMERIC
              MOVE ZERO TO INST-RESERVE-AMOUNT
           END-IF
           IF INST-RESERVE-AMOUNT < ZERO
              MOVE 'E719' TO WS-ERR-CODE
              MOVE 'RESERVE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INST-RESERVE-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-BROKER-REF.
           IF INST-BROKER-REF = SPACES
              MOVE 'E903' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-CONTACT-EMAIL.
           IF INST-CONTACT-EMAIL = SPACES
              MOVE 'E934' TO WS-ERR-CODE
              MOVE 'CONTACT EMAIL IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-PERIL-CODE.
           IF INST-PERIL-CODE = SPACES
              MOVE 'E163' TO WS-ERR-CODE
              MOVE 'PERIL CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE INST-PERIL-CODE
              WHEN 'EUR' OR 'NOR' OR 'SRC'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E477' TO WS-ERR-CODE
                 MOVE 'INVALID PERIL CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       3200-EXIT.
           EXIT.

       3300-VALIDATE-CANCELLED-FLAG.
           IF INST-CANCELLED-FLAG NOT = 'Y' AND INST-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO INST-CANCELLED-FLAG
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
           DISPLAY 'INSEX11W SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'INSEX11W RECORDS READ    ' WS-READ-CNT
           DISPLAY 'INSEX11W RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'INSEX11W ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
