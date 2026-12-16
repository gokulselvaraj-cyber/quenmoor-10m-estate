      * ==================================================================
      * PROGRAM  : SHICL0ME
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM LOADS THE IBERIA CARGO SHIPMENT FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1998.10.22  RKM   QN23453  INITIAL VERSION
      * 2014.02.17  BGE   QN52032  ADD AUDIT TRAIL RECORD
      * 2019.03.17  DNA   QN76502  Y2K DATE EXPANSION
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. SHICL0ME.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 1994-06-25.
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
           COPY SHIC02VM.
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
      * THIS STEP LOADS THE IBERIA CARGO SHIPMENT FOR THE MONTHLY BORDEREAU
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'SHICL0ME OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2200-VALIDATE-CARGO-REF
           PERFORM 2300-VALIDATE-STATUS-CODE
           PERFORM 2400-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 2500-VALIDATE-TAX-AMOUNT
           PERFORM 2600-VALIDATE-TREATY-REF
           PERFORM 2700-VALIDATE-QUANTITY
           PERFORM 2800-VALIDATE-SETTLEMENT-DATE
           PERFORM 2900-VALIDATE-CONTAINER-COUNT
           PERFORM 3000-VALIDATE-SUM-INSURED
           PERFORM 3100-VALIDATE-CANCELLED-FLAG
           PERFORM 3200-VALIDATE-COUNTRY-CODE
           PERFORM 3300-VALIDATE-GROSS-AMOUNT
           PERFORM 4000-COMPUTE-RATE1
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE SHIC02VM TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-SHIPMENT-NO.
           IF SHIC-SHIPMENT-NO = SPACES
              MOVE 'E178' TO WS-ERR-CODE
              MOVE 'SHIPMENT NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-CARGO-REF.
           IF SHIC-CARGO-REF = SPACES
              MOVE 'E181' TO WS-ERR-CODE
              MOVE 'CARGO REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-STATUS-CODE.
           IF SHIC-STATUS-CODE = SPACES
              MOVE 'E537' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE SHIC-STATUS-CODE
              WHEN 'SRC' OR 'WAR' OR 'NOR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E235' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2300-EXIT.
           EXIT.

       2400-VALIDATE-GROSS-WEIGHT-KG.
           IF SHIC-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO SHIC-GROSS-WEIGHT-KG
           END-IF
           IF SHIC-GROSS-WEIGHT-KG < ZERO
              MOVE 'E831' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF SHIC-GROSS-WEIGHT-KG > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-TAX-AMOUNT.
           IF SHIC-TAX-AMOUNT NOT NUMERIC
              MOVE ZERO TO SHIC-TAX-AMOUNT
           END-IF
           IF SHIC-TAX-AMOUNT < ZERO
              MOVE 'E102' TO WS-ERR-CODE
              MOVE 'TAX AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF SHIC-TAX-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-TREATY-REF.
           IF SHIC-TREATY-REF = SPACES
              MOVE 'E728' TO WS-ERR-CODE
              MOVE 'TREATY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-QUANTITY.
           IF SHIC-QUANTITY NOT NUMERIC
              MOVE ZERO TO SHIC-QUANTITY
           END-IF
           IF SHIC-QUANTITY < ZERO
              MOVE 'E170' TO WS-ERR-CODE
              MOVE 'QUANTITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF SHIC-QUANTITY > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-SETTLEMENT-DATE.
           MOVE SHIC-SETTLEMENT-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E975' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN SETTLEMENT DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-CONTAINER-COUNT.
           IF SHIC-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO SHIC-CONTAINER-COUNT
           END-IF
           IF SHIC-CONTAINER-COUNT < ZERO
              MOVE 'E847' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF SHIC-CONTAINER-COUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-SUM-INSURED.
           IF SHIC-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO SHIC-SUM-INSURED
           END-IF
           IF SHIC-SUM-INSURED < ZERO
              MOVE 'E600' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF SHIC-SUM-INSURED > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-CANCELLED-FLAG.
           IF SHIC-CANCELLED-FLAG NOT = 'Y' AND SHIC-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO SHIC-CANCELLED-FLAG
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-COUNTRY-CODE.
           IF SHIC-COUNTRY-CODE = SPACES
              MOVE 'E479' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE SHIC-COUNTRY-CODE
              WHEN 'AAA' OR 'USD' OR 'WAR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E146' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       3200-EXIT.
           EXIT.

       3300-VALIDATE-GROSS-AMOUNT.
           IF SHIC-GROSS-AMOUNT NOT NUMERIC
              MOVE ZERO TO SHIC-GROSS-AMOUNT
           END-IF
           IF SHIC-GROSS-AMOUNT < ZERO
              MOVE 'E874' TO WS-ERR-CODE
              MOVE 'GROSS AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF SHIC-GROSS-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3300-EXIT.
           EXIT.

       4000-COMPUTE-LOADING1.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (SHIC-CONTAINER-COUNT * WS-SHARE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E817' TO WS-ERR-CODE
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
       4000-EXIT.
           EXIT.

       4010-VALIDATE-SUM-INSURED.
           IF SHIC-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO SHIC-SUM-INSURED
           END-IF
           IF SHIC-SUM-INSURED < ZERO
              MOVE 'E983' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF SHIC-SUM-INSURED > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4010-EXIT.
           EXIT.

       4020-COMPUTE-TAX6.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (SHIC-TAX-AMOUNT * 1.0000) / 100
               ON SIZE ERROR
                  MOVE 'E230' TO WS-ERR-CODE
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
       4020-EXIT.
           EXIT.

       4030-VALIDATE-STATUS-CODE.
           IF SHIC-STATUS-CODE = SPACES
              MOVE 'E660' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE SHIC-STATUS-CODE
              WHEN 'WAR' OR 'XOL' OR 'NOR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E667' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       4030-EXIT.
           EXIT.

       4040-VALIDATE-SETTLEMENT-DATE.
           MOVE SHIC-SETTLEMENT-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E586' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN SETTLEMENT DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       4040-EXIT.
           EXIT.

       4050-COMPUTE-SHARE4.
      * APPLY TREATY SHARE TO GROSS
           COMPUTE WS-WORK-AMT ROUNDED =
               (SHIC-TAX-AMOUNT * WS-SHARE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E505' TO WS-ERR-CODE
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
       4050-EXIT.
           EXIT.

       4060-VALIDATE-GROSS-AMOUNT.
           IF SHIC-GROSS-AMOUNT NOT NUMERIC
              MOVE ZERO TO SHIC-GROSS-AMOUNT
           END-IF
           IF SHIC-GROSS-AMOUNT < ZERO
              MOVE 'E810' TO WS-ERR-CODE
              MOVE 'GROSS AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF SHIC-GROSS-AMOUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4060-EXIT.
           EXIT.

       4070-VALIDATE-TAX-AMOUNT.
           IF SHIC-TAX-AMOUNT NOT NUMERIC
              MOVE ZERO TO SHIC-TAX-AMOUNT
           END-IF
           IF SHIC-TAX-AMOUNT < ZERO
              MOVE 'E455' TO WS-ERR-CODE
              MOVE 'TAX AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF SHIC-TAX-AMOUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4070-EXIT.
           EXIT.

       4080-COMPUTE-RATE1.
      * APPLY TREATY SHARE TO GROSS
           COMPUTE WS-WORK-AMT ROUNDED =
               (SHIC-SUM-INSURED * WS-SHARE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E867' TO WS-ERR-CODE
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
       4080-EXIT.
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
           DISPLAY 'SHICL0ME SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'SHICL0ME RECORDS READ    ' WS-READ-CNT
           DISPLAY 'SHICL0ME RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'SHICL0ME ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
