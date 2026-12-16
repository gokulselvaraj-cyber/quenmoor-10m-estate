      * ==================================================================
      * PROGRAM  : BINCL1U5
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM LOADS THE EMEA HULL BINDER FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2000.10.01  TVO   QN94703  ADD AUDIT TRAIL RECORD
      * 2015.04.28  MWC   QN64924  ADD CURRENCY EDIT
      * 2018.08.28  AJS   QN33686  SUPPORT NEW TREATY YEAR
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. BINCL1U5.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2017-12-12.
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
           COPY BINH010G.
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
      * THIS STEP ENRICHES THE EMEA HULL BINDER FOR THE CLAIMS HANDLER QUEUE
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'BINCL1U5 OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2200-VALIDATE-HULL-REF
           PERFORM 2300-VALIDATE-CONTACT-EMAIL
           PERFORM 2400-VALIDATE-APPROVED-FLAG
           PERFORM 2500-VALIDATE-PORT-OF-DISCHARGE
           PERFORM 2600-VALIDATE-QUANTITY
           PERFORM 2700-VALIDATE-CREATED-TS
           PERFORM 2800-VALIDATE-LINE-COUNT
           PERFORM 2900-VALIDATE-PERIL-CODE
           PERFORM 3000-VALIDATE-CREATED-BY
           PERFORM 3100-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 3200-VALIDATE-STATUS-CODE
           PERFORM 3300-VALIDATE-RESERVE-AMOUNT
           PERFORM 4000-COMPUTE-RATE1
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE BINH010G TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-BINDER-NO.
           IF BINH-BINDER-NO = SPACES
              MOVE 'E492' TO WS-ERR-CODE
              MOVE 'BINDER NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-HULL-REF.
           IF BINH-HULL-REF = SPACES
              MOVE 'E380' TO WS-ERR-CODE
              MOVE 'HULL REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-CONTACT-EMAIL.
           IF BINH-CONTACT-EMAIL = SPACES
              MOVE 'E471' TO WS-ERR-CODE
              MOVE 'CONTACT EMAIL IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-APPROVED-FLAG.
           IF BINH-APPROVED-FLAG NOT = 'Y' AND BINH-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO BINH-APPROVED-FLAG
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-PORT-OF-DISCHARGE.
           IF BINH-PORT-OF-DISCHARGE = SPACES
              MOVE 'E866' TO WS-ERR-CODE
              MOVE 'PORT OF DISCHARGE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-QUANTITY.
           IF BINH-QUANTITY NOT NUMERIC
              MOVE ZERO TO BINH-QUANTITY
           END-IF
           IF BINH-QUANTITY < ZERO
              MOVE 'E984' TO WS-ERR-CODE
              MOVE 'QUANTITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF BINH-QUANTITY > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-CREATED-TS.
           IF BINH-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO BINH-CREATED-TS
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-LINE-COUNT.
           IF BINH-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO BINH-LINE-COUNT
           END-IF
           IF BINH-LINE-COUNT < ZERO
              MOVE 'E405' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF BINH-LINE-COUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-PERIL-CODE.
           IF BINH-PERIL-CODE = SPACES
              MOVE 'E870' TO WS-ERR-CODE
              MOVE 'PERIL CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE BINH-PERIL-CODE
              WHEN 'NOR' OR 'USD' OR 'AAA'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E649' TO WS-ERR-CODE
                 MOVE 'INVALID PERIL CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2900-EXIT.
           EXIT.

       3000-VALIDATE-CREATED-BY.
           IF BINH-CREATED-BY = SPACES
              MOVE 'E236' TO WS-ERR-CODE
              MOVE 'CREATED BY IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-GROSS-WEIGHT-KG.
           IF BINH-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO BINH-GROSS-WEIGHT-KG
           END-IF
           IF BINH-GROSS-WEIGHT-KG < ZERO
              MOVE 'E937' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF BINH-GROSS-WEIGHT-KG > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-STATUS-CODE.
           IF BINH-STATUS-CODE = SPACES
              MOVE 'E117' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE BINH-STATUS-CODE
              WHEN 'GBP' OR 'AAA' OR 'EUR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E824' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       3200-EXIT.
           EXIT.

       3300-VALIDATE-RESERVE-AMOUNT.
           IF BINH-RESERVE-AMOUNT NOT NUMERIC
              MOVE ZERO TO BINH-RESERVE-AMOUNT
           END-IF
           IF BINH-RESERVE-AMOUNT < ZERO
              MOVE 'E640' TO WS-ERR-CODE
              MOVE 'RESERVE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF BINH-RESERVE-AMOUNT > 999999999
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
           DISPLAY 'BINCL1U5 SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'BINCL1U5 RECORDS READ    ' WS-READ-CNT
           DISPLAY 'BINCL1U5 RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'BINCL1U5 ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
