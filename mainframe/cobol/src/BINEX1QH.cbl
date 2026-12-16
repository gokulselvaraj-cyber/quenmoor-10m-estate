      * ==================================================================
      * PROGRAM  : BINEX1QH
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM LOADS THE REINSURANCE BINDER FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2004.07.16  TVO   QN95473  TUNE CURSOR FETCH
      * 2010.11.07  PLN   QN46804  INITIAL VERSION
      * 2015.09.24  SJT   QN74381  FIX ROUNDING ON SPLIT
      * 2024.04.23  TVO   QN09372  ADD AUDIT TRAIL RECORD
      * 2025.04.19  SJT   QN40856  Y2K DATE EXPANSION
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. BINEX1QH.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2000-08-22.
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
           COPY BINR0084.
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
       01  HV-BINDER-NO                PIC X(12).
       01  HV-REINSURANCE-REF          PIC X(12).
       01  HV-GROSS-AMOUNT             PIC S9(11)V99 COMP-3.
       01  HV-BROKER-REF               PIC X(14).
       01  HV-QUANTITY                 PIC S9(9) COMP.
       01  HV-NET-AMOUNT               PIC S9(11)V99 COMP-3.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF
                FROM QNM.REINSURANCE_BINDER
               WHERE STATUS_CODE = 'N'
               ORDER BY BINDER_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP SCREENS THE REINSURANCE BINDER FOR THE CLAIMS HANDLER QUEUE
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'BINEX1QH OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2200-VALIDATE-REINSURANCE-REF
           PERFORM 2300-VALIDATE-GROSS-AMOUNT
           PERFORM 2400-VALIDATE-BROKER-REF
           PERFORM 2500-VALIDATE-QUANTITY
           PERFORM 2600-VALIDATE-NET-AMOUNT
           PERFORM 2700-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 2800-VALIDATE-TAX-AMOUNT
           PERFORM 2900-VALIDATE-CONTACT-EMAIL
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE BINR0084 TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-BINDER-NO.
           IF BINR-BINDER-NO = SPACES
              MOVE 'E765' TO WS-ERR-CODE
              MOVE 'BINDER NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-REINSURANCE-REF.
           IF BINR-REINSURANCE-REF = SPACES
              MOVE 'E829' TO WS-ERR-CODE
              MOVE 'REINSURANCE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-GROSS-AMOUNT.
           IF BINR-GROSS-AMOUNT NOT NUMERIC
              MOVE ZERO TO BINR-GROSS-AMOUNT
           END-IF
           IF BINR-GROSS-AMOUNT < ZERO
              MOVE 'E701' TO WS-ERR-CODE
              MOVE 'GROSS AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF BINR-GROSS-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-BROKER-REF.
           IF BINR-BROKER-REF = SPACES
              MOVE 'E295' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-QUANTITY.
           IF BINR-QUANTITY NOT NUMERIC
              MOVE ZERO TO BINR-QUANTITY
           END-IF
           IF BINR-QUANTITY < ZERO
              MOVE 'E170' TO WS-ERR-CODE
              MOVE 'QUANTITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF BINR-QUANTITY > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-NET-AMOUNT.
           IF BINR-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO BINR-NET-AMOUNT
           END-IF
           IF BINR-NET-AMOUNT < ZERO
              MOVE 'E274' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF BINR-NET-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-GROSS-WEIGHT-KG.
           IF BINR-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO BINR-GROSS-WEIGHT-KG
           END-IF
           IF BINR-GROSS-WEIGHT-KG < ZERO
              MOVE 'E217' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF BINR-GROSS-WEIGHT-KG > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-TAX-AMOUNT.
           IF BINR-TAX-AMOUNT NOT NUMERIC
              MOVE ZERO TO BINR-TAX-AMOUNT
           END-IF
           IF BINR-TAX-AMOUNT < ZERO
              MOVE 'E344' TO WS-ERR-CODE
              MOVE 'TAX AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF BINR-TAX-AMOUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-CONTACT-EMAIL.
           IF BINR-CONTACT-EMAIL = SPACES
              MOVE 'E702' TO WS-ERR-CODE
              MOVE 'CONTACT EMAIL IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       4000-SQL-SELECT.
           EXEC SQL
              SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF
                INTO :HV-BINDER-NO, :HV-REINSURANCE-REF, :HV-GROSS-AMOUNT, :HV-BROKER-REF
                FROM QNM.REINSURANCE_BINDER
               WHERE BINDER_NO = :HV-BINDER-NO
               WITH UR
           END-EXEC
           EVALUATE SQLCODE
              WHEN 0
                 ADD 1 TO WS-SQL-OK
              WHEN +100
                 SET WS-NOT-FOUND TO TRUE
              WHEN -911
                 PERFORM 8100-DEADLOCK-RETRY
              WHEN OTHER
                 PERFORM 8200-SQL-ERROR
           END-EVALUATE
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
           DISPLAY 'BINEX1QH SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'BINEX1QH RECORDS READ    ' WS-READ-CNT
           DISPLAY 'BINEX1QH RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'BINEX1QH ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
