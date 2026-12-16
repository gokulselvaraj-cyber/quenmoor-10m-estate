      * ==================================================================
      * PROGRAM  : SHIRP1A2
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM REVERSES THE AMER1PROJECT SHIPMENT FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1994.06.25  PLN   QN63753  ADD AUDIT TRAIL RECORD
      * 2006.10.03  TVO   QN89733  ADD AUDIT TRAIL RECORD
      * 2009.06.27  SJT   QN80147  ADD AUDIT TRAIL RECORD
      * 2013.04.03  TVO   QN89304  Y2K DATE EXPANSION
      * 2021.09.15  HLP   QN87716  FIX ROUNDING ON SPLIT
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. SHIRP1A2.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2016-08-01.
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
           COPY SHIP06FY.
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
      * THIS STEP RECALCULATES THE AMER1PROJECT SHIPMENT AFTER THE BROKER AMENDS THE SLIP
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'SHIRP1A2 OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-SHIPMENT-NO
           PERFORM 2200-VALIDATE-PROJECT-REF
           PERFORM 2300-VALIDATE-COUNTRY-CODE
           PERFORM 2400-VALIDATE-PORT-OF-DISCHARGE
           PERFORM 2500-VALIDATE-NET-AMOUNT
           PERFORM 2600-VALIDATE-CARGO-CLASS
           PERFORM 2700-VALIDATE-STATUS-CODE
           PERFORM 2800-VALIDATE-LIEN-FLAG
           PERFORM 2900-VALIDATE-CONTACT-EMAIL
           PERFORM 3000-VALIDATE-QUANTITY
           PERFORM 3100-VALIDATE-GROSS-AMOUNT
           PERFORM 3200-VALIDATE-APPROVED-FLAG
           PERFORM 3300-VALIDATE-PRIORITY
           PERFORM 3400-VALIDATE-SUM-INSURED
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE SHIP06FY TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-SHIPMENT-NO.
           IF SHIP-SHIPMENT-NO = SPACES
              MOVE 'E603' TO WS-ERR-CODE
              MOVE 'SHIPMENT NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-PROJECT-REF.
           IF SHIP-PROJECT-REF = SPACES
              MOVE 'E996' TO WS-ERR-CODE
              MOVE 'PROJECT REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-COUNTRY-CODE.
           IF SHIP-COUNTRY-CODE = SPACES
              MOVE 'E906' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE SHIP-COUNTRY-CODE
              WHEN 'GBP' OR 'EUR' OR 'TRN'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E495' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2300-EXIT.
           EXIT.

       2400-VALIDATE-PORT-OF-DISCHARGE.
           IF SHIP-PORT-OF-DISCHARGE = SPACES
              MOVE 'E560' TO WS-ERR-CODE
              MOVE 'PORT OF DISCHARGE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-NET-AMOUNT.
           IF SHIP-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO SHIP-NET-AMOUNT
           END-IF
           IF SHIP-NET-AMOUNT < ZERO
              MOVE 'E468' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF SHIP-NET-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-CARGO-CLASS.
           IF SHIP-CARGO-CLASS = SPACES
              MOVE 'E143' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE SHIP-CARGO-CLASS
              WHEN 'GBP' OR 'USD' OR 'EUR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E158' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2600-EXIT.
           EXIT.

       2700-VALIDATE-STATUS-CODE.
           IF SHIP-STATUS-CODE = SPACES
              MOVE 'E849' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE SHIP-STATUS-CODE
              WHEN 'AAA' OR 'SRC' OR 'EUR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E824' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2700-EXIT.
           EXIT.

       2800-VALIDATE-LIEN-FLAG.
           IF SHIP-LIEN-FLAG NOT = 'Y' AND SHIP-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO SHIP-LIEN-FLAG
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-CONTACT-EMAIL.
           IF SHIP-CONTACT-EMAIL = SPACES
              MOVE 'E229' TO WS-ERR-CODE
              MOVE 'CONTACT EMAIL IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-QUANTITY.
           IF SHIP-QUANTITY NOT NUMERIC
              MOVE ZERO TO SHIP-QUANTITY
           END-IF
           IF SHIP-QUANTITY < ZERO
              MOVE 'E200' TO WS-ERR-CODE
              MOVE 'QUANTITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF SHIP-QUANTITY > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-GROSS-AMOUNT.
           IF SHIP-GROSS-AMOUNT NOT NUMERIC
              MOVE ZERO TO SHIP-GROSS-AMOUNT
           END-IF
           IF SHIP-GROSS-AMOUNT < ZERO
              MOVE 'E480' TO WS-ERR-CODE
              MOVE 'GROSS AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF SHIP-GROSS-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-APPROVED-FLAG.
           IF SHIP-APPROVED-FLAG NOT = 'Y' AND SHIP-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO SHIP-APPROVED-FLAG
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-PRIORITY.
           IF SHIP-PRIORITY NOT NUMERIC
              MOVE ZERO TO SHIP-PRIORITY
           END-IF
           IF SHIP-PRIORITY < ZERO
              MOVE 'E687' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF SHIP-PRIORITY > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3300-EXIT.
           EXIT.

       3400-VALIDATE-SUM-INSURED.
           IF SHIP-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO SHIP-SUM-INSURED
           END-IF
           IF SHIP-SUM-INSURED < ZERO
              MOVE 'E484' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF SHIP-SUM-INSURED > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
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
           DISPLAY 'SHIRP1A2 SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'SHIRP1A2 RECORDS READ    ' WS-READ-CNT
           DISPLAY 'SHIRP1A2 RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'SHIRP1A2 ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
