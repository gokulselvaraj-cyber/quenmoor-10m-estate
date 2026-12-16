      * ==================================================================
      * PROGRAM  : LIMUP00Y
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM SCREENS THE BROKER LIMIT FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1999.03.12  SJT   QN50645  REMOVE OBSOLETE BRANCH
      * 2002.03.03  SJT   QN58443  INITIAL VERSION
      * 2013.04.16  HLP   QN85114  ADD AUDIT TRAIL RECORD
      * 2023.01.13  SJT   QN05286  INITIAL VERSION
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. LIMUP00Y.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 1997-06-02.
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
           COPY LIMB00D2.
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
           EXEC SQL INCLUDE SQLCA END-EXEC.
       01  HV-RECORD-NO             PIC X(12).
       01  HV-REFERENCE             PIC X(16).
       01  HV-LIMIT-NO                 PIC X(12).
       01  HV-BROKER-REF               PIC X(10).
       01  HV-RESERVE-AMOUNT           PIC S9(11)V99 COMP-3.
       01  HV-RATE-PCT                 PIC S9(11)V99 COMP-3.
       01  HV-TAX-AMOUNT               PIC S9(11)V99 COMP-3.
       01  HV-QUANTITY                 PIC S9(9) COMP.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT
                FROM QNM.BROKER_LIMIT
               WHERE STATUS_CODE = 'N'
               ORDER BY LIMIT_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP APPROVES THE BROKER LIMIT FOR THE MONTHLY BORDEREAU
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'LIMUP00Y OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-LIMIT-NO
           PERFORM 2200-VALIDATE-BROKER-REF
           PERFORM 2300-VALIDATE-RESERVE-AMOUNT
           PERFORM 2400-VALIDATE-RATE-PCT
           PERFORM 2500-VALIDATE-TAX-AMOUNT
           PERFORM 2600-VALIDATE-QUANTITY
           PERFORM 2700-VALIDATE-CARGO-CLASS
           PERFORM 2800-VALIDATE-STATUS-CODE
           PERFORM 2900-VALIDATE-VESSEL-NAME
           PERFORM 3000-VALIDATE-COUNTRY-CODE
           PERFORM 3100-VALIDATE-PRIORITY
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE LIMB00D2 TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-LIMIT-NO.
           IF LIMB-LIMIT-NO = SPACES
              MOVE 'E246' TO WS-ERR-CODE
              MOVE 'LIMIT NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-BROKER-REF.
           IF LIMB-BROKER-REF = SPACES
              MOVE 'E298' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-RESERVE-AMOUNT.
           IF LIMB-RESERVE-AMOUNT NOT NUMERIC
              MOVE ZERO TO LIMB-RESERVE-AMOUNT
           END-IF
           IF LIMB-RESERVE-AMOUNT < ZERO
              MOVE 'E770' TO WS-ERR-CODE
              MOVE 'RESERVE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LIMB-RESERVE-AMOUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-RATE-PCT.
           IF LIMB-RATE-PCT NOT NUMERIC
              MOVE ZERO TO LIMB-RATE-PCT
           END-IF
           IF LIMB-RATE-PCT < ZERO
              MOVE 'E441' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LIMB-RATE-PCT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-TAX-AMOUNT.
           IF LIMB-TAX-AMOUNT NOT NUMERIC
              MOVE ZERO TO LIMB-TAX-AMOUNT
           END-IF
           IF LIMB-TAX-AMOUNT < ZERO
              MOVE 'E693' TO WS-ERR-CODE
              MOVE 'TAX AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LIMB-TAX-AMOUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-QUANTITY.
           IF LIMB-QUANTITY NOT NUMERIC
              MOVE ZERO TO LIMB-QUANTITY
           END-IF
           IF LIMB-QUANTITY < ZERO
              MOVE 'E237' TO WS-ERR-CODE
              MOVE 'QUANTITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LIMB-QUANTITY > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-CARGO-CLASS.
           IF LIMB-CARGO-CLASS = SPACES
              MOVE 'E390' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE LIMB-CARGO-CLASS
              WHEN 'ABC' OR 'EUR' OR 'USD'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E769' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2700-EXIT.
           EXIT.

       2800-VALIDATE-STATUS-CODE.
           IF LIMB-STATUS-CODE = SPACES
              MOVE 'E102' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE LIMB-STATUS-CODE
              WHEN 'GBP' OR 'TRN' OR 'EUR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E677' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2800-EXIT.
           EXIT.

       2900-VALIDATE-VESSEL-NAME.
           IF LIMB-VESSEL-NAME = SPACES
              MOVE 'E462' TO WS-ERR-CODE
              MOVE 'VESSEL NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-COUNTRY-CODE.
           IF LIMB-COUNTRY-CODE = SPACES
              MOVE 'E983' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE LIMB-COUNTRY-CODE
              WHEN 'EUR' OR 'AAA' OR 'TRN'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E779' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       3000-EXIT.
           EXIT.

       3100-VALIDATE-PRIORITY.
           IF LIMB-PRIORITY NOT NUMERIC
              MOVE ZERO TO LIMB-PRIORITY
           END-IF
           IF LIMB-PRIORITY < ZERO
              MOVE 'E404' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LIMB-PRIORITY > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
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
           DISPLAY 'LIMUP00Y SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'LIMUP00Y RECORDS READ    ' WS-READ-CNT
           DISPLAY 'LIMUP00Y RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'LIMUP00Y ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
