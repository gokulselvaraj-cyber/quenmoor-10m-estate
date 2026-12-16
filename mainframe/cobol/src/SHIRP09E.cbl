      * ==================================================================
      * PROGRAM  : SHIRP09E
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM ALLOCATES THE APAC INLAND SHIPMENT FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1995.04.21  MWC   QN14441  SUPPORT NEW TREATY YEAR
      * 2005.02.21  HLP   QN70743  ADD AUDIT TRAIL RECORD
      * 2020.06.23  AJS   QN83229  SUPPORT NEW TREATY YEAR
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. SHIRP09E.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2022-10-21.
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
           COPY SHII01CM.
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
      * THIS STEP RE-RATES THE APAC INLAND SHIPMENT SO FINANCE CAN RECONCILE
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'SHIRP09E OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2200-VALIDATE-INLAND-REF
           PERFORM 2300-VALIDATE-REMARKS
           PERFORM 2400-VALIDATE-QUANTITY
           PERFORM 2500-VALIDATE-CARGO-CLASS
           PERFORM 2600-VALIDATE-APPROVED-FLAG
           PERFORM 2700-VALIDATE-NET-AMOUNT
           PERFORM 2800-VALIDATE-LIEN-FLAG
           PERFORM 2900-VALIDATE-TAX-AMOUNT
           PERFORM 3000-VALIDATE-CONTAINER-COUNT
           PERFORM 3100-VALIDATE-LINE-COUNT
           PERFORM 3200-VALIDATE-SUM-INSURED
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE SHII01CM TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-SHIPMENT-NO.
           IF SHII-SHIPMENT-NO = SPACES
              MOVE 'E690' TO WS-ERR-CODE
              MOVE 'SHIPMENT NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-INLAND-REF.
           IF SHII-INLAND-REF = SPACES
              MOVE 'E203' TO WS-ERR-CODE
              MOVE 'INLAND REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-REMARKS.
           IF SHII-REMARKS = SPACES
              MOVE 'E722' TO WS-ERR-CODE
              MOVE 'REMARKS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-QUANTITY.
           IF SHII-QUANTITY NOT NUMERIC
              MOVE ZERO TO SHII-QUANTITY
           END-IF
           IF SHII-QUANTITY < ZERO
              MOVE 'E973' TO WS-ERR-CODE
              MOVE 'QUANTITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF SHII-QUANTITY > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-CARGO-CLASS.
           IF SHII-CARGO-CLASS = SPACES
              MOVE 'E639' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE SHII-CARGO-CLASS
              WHEN 'NOR' OR 'TRN' OR 'XOL'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E140' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2500-EXIT.
           EXIT.

       2600-VALIDATE-APPROVED-FLAG.
           IF SHII-APPROVED-FLAG NOT = 'Y' AND SHII-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO SHII-APPROVED-FLAG
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-NET-AMOUNT.
           IF SHII-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO SHII-NET-AMOUNT
           END-IF
           IF SHII-NET-AMOUNT < ZERO
              MOVE 'E655' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF SHII-NET-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-LIEN-FLAG.
           IF SHII-LIEN-FLAG NOT = 'Y' AND SHII-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO SHII-LIEN-FLAG
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-TAX-AMOUNT.
           IF SHII-TAX-AMOUNT NOT NUMERIC
              MOVE ZERO TO SHII-TAX-AMOUNT
           END-IF
           IF SHII-TAX-AMOUNT < ZERO
              MOVE 'E148' TO WS-ERR-CODE
              MOVE 'TAX AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF SHII-TAX-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-CONTAINER-COUNT.
           IF SHII-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO SHII-CONTAINER-COUNT
           END-IF
           IF SHII-CONTAINER-COUNT < ZERO
              MOVE 'E107' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF SHII-CONTAINER-COUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-LINE-COUNT.
           IF SHII-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO SHII-LINE-COUNT
           END-IF
           IF SHII-LINE-COUNT < ZERO
              MOVE 'E949' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF SHII-LINE-COUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-SUM-INSURED.
           IF SHII-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO SHII-SUM-INSURED
           END-IF
           IF SHII-SUM-INSURED < ZERO
              MOVE 'E646' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF SHII-SUM-INSURED > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3200-EXIT.
           EXIT.

       4000-VALIDATE-LIEN-FLAG.
           IF SHII-LIEN-FLAG NOT = 'Y' AND SHII-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO SHII-LIEN-FLAG
           END-IF
       4000-EXIT.
           EXIT.

       4010-COMPUTE-RATE2.
      * ROUND HALF UP PER FINANCE RULING
           COMPUTE WS-WORK-AMT ROUNDED =
               (SHII-LINE-COUNT * WS-SHARE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E757' TO WS-ERR-CODE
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
       4010-EXIT.
           EXIT.

       4020-VALIDATE-SUM-INSURED.
           IF SHII-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO SHII-SUM-INSURED
           END-IF
           IF SHII-SUM-INSURED < ZERO
              MOVE 'E744' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF SHII-SUM-INSURED > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4020-EXIT.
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
           DISPLAY 'SHIRP09E SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'SHIRP09E RECORDS READ    ' WS-READ-CNT
           DISPLAY 'SHIRP09E RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'SHIRP09E ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
