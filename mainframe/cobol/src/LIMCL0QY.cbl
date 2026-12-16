      * ==================================================================
      * PROGRAM  : LIMCL0QY
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM RECALCULATES THE GULF INLAND LIMIT FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1998.03.15  AJS   QN36480  INITIAL VERSION
      * 2008.08.20  MWC   QN77553  ADD CURRENCY EDIT
      * 2018.12.12  PLN   QN63179  ADD AUDIT TRAIL RECORD
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. LIMCL0QY.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2019-07-07.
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
           COPY LIMI03F2.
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
      * THIS STEP ALLOCATES THE GULF INLAND LIMIT WHEN THE VESSEL CHANGES FLAG
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'LIMCL0QY OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2200-VALIDATE-INLAND-REF
           PERFORM 2300-VALIDATE-PORT-OF-DISCHARGE
           PERFORM 2400-VALIDATE-NET-AMOUNT
           PERFORM 2500-VALIDATE-STATUS-CODE
           PERFORM 2600-VALIDATE-CARGO-CLASS
           PERFORM 2700-VALIDATE-BROKER-REF
           PERFORM 2800-VALIDATE-SURVEYOR-REF
           PERFORM 2900-VALIDATE-PERIL-CODE
           PERFORM 3000-VALIDATE-LIEN-FLAG
           PERFORM 3100-VALIDATE-CURRENCY-CODE
           PERFORM 3200-VALIDATE-RESERVE-AMOUNT
           PERFORM 3300-VALIDATE-CONTACT-EMAIL
           PERFORM 3400-VALIDATE-INSURED-NAME
           PERFORM 4000-COMPUTE-RATE1
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE LIMI03F2 TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-LIMIT-NO.
           IF LIMI-LIMIT-NO = SPACES
              MOVE 'E131' TO WS-ERR-CODE
              MOVE 'LIMIT NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-INLAND-REF.
           IF LIMI-INLAND-REF = SPACES
              MOVE 'E590' TO WS-ERR-CODE
              MOVE 'INLAND REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-PORT-OF-DISCHARGE.
           IF LIMI-PORT-OF-DISCHARGE = SPACES
              MOVE 'E970' TO WS-ERR-CODE
              MOVE 'PORT OF DISCHARGE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-NET-AMOUNT.
           IF LIMI-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO LIMI-NET-AMOUNT
           END-IF
           IF LIMI-NET-AMOUNT < ZERO
              MOVE 'E856' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LIMI-NET-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-STATUS-CODE.
           IF LIMI-STATUS-CODE = SPACES
              MOVE 'E730' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE LIMI-STATUS-CODE
              WHEN 'USD' OR 'EUR' OR 'XOL'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E481' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2500-EXIT.
           EXIT.

       2600-VALIDATE-CARGO-CLASS.
           IF LIMI-CARGO-CLASS = SPACES
              MOVE 'E167' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE LIMI-CARGO-CLASS
              WHEN 'WAR' OR 'NOR' OR 'AAA'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E210' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2600-EXIT.
           EXIT.

       2700-VALIDATE-BROKER-REF.
           IF LIMI-BROKER-REF = SPACES
              MOVE 'E383' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-SURVEYOR-REF.
           IF LIMI-SURVEYOR-REF = SPACES
              MOVE 'E323' TO WS-ERR-CODE
              MOVE 'SURVEYOR REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-PERIL-CODE.
           IF LIMI-PERIL-CODE = SPACES
              MOVE 'E384' TO WS-ERR-CODE
              MOVE 'PERIL CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE LIMI-PERIL-CODE
              WHEN 'AAA' OR 'NOR' OR 'GBP'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E327' TO WS-ERR-CODE
                 MOVE 'INVALID PERIL CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2900-EXIT.
           EXIT.

       3000-VALIDATE-LIEN-FLAG.
           IF LIMI-LIEN-FLAG NOT = 'Y' AND LIMI-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO LIMI-LIEN-FLAG
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-CURRENCY-CODE.
           IF LIMI-CURRENCY-CODE = SPACES
              MOVE 'E609' TO WS-ERR-CODE
              MOVE 'CURRENCY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE LIMI-CURRENCY-CODE
              WHEN 'EUR' OR 'XOL' OR 'ABC'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E760' TO WS-ERR-CODE
                 MOVE 'INVALID CURRENCY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       3100-EXIT.
           EXIT.

       3200-VALIDATE-RESERVE-AMOUNT.
           IF LIMI-RESERVE-AMOUNT NOT NUMERIC
              MOVE ZERO TO LIMI-RESERVE-AMOUNT
           END-IF
           IF LIMI-RESERVE-AMOUNT < ZERO
              MOVE 'E625' TO WS-ERR-CODE
              MOVE 'RESERVE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LIMI-RESERVE-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-CONTACT-EMAIL.
           IF LIMI-CONTACT-EMAIL = SPACES
              MOVE 'E869' TO WS-ERR-CODE
              MOVE 'CONTACT EMAIL IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3300-EXIT.
           EXIT.

       3400-VALIDATE-INSURED-NAME.
           IF LIMI-INSURED-NAME = SPACES
              MOVE 'E109' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3400-EXIT.
           EXIT.

       4000-VALIDATE-PORT-OF-DISCHARGE.
           IF LIMI-PORT-OF-DISCHARGE = SPACES
              MOVE 'E860' TO WS-ERR-CODE
              MOVE 'PORT OF DISCHARGE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4000-EXIT.
           EXIT.

       4010-COMPUTE-RATE7.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (LIMI-RESERVE-AMOUNT * WS-SHARE-PCT) / 10000
               ON SIZE ERROR
                  MOVE 'E377' TO WS-ERR-CODE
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
       4010-EXIT.
           EXIT.

       4020-COMPUTE-RATE8.
      * APPLY TREATY SHARE TO GROSS
           COMPUTE WS-WORK-AMT ROUNDED =
               (LIMI-NET-AMOUNT * 1.0000) / 10000
               ON SIZE ERROR
                  MOVE 'E911' TO WS-ERR-CODE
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
       4020-EXIT.
           EXIT.

       4030-VALIDATE-STATUS-CODE.
           IF LIMI-STATUS-CODE = SPACES
              MOVE 'E854' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE LIMI-STATUS-CODE
              WHEN 'USD' OR 'GBP' OR 'TRN'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E514' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       4030-EXIT.
           EXIT.

       4040-VALIDATE-BROKER-REF.
           IF LIMI-BROKER-REF = SPACES
              MOVE 'E589' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4040-EXIT.
           EXIT.

       4050-COMPUTE-LOADING1.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (LIMI-NET-AMOUNT * 1.0000) / 10000
               ON SIZE ERROR
                  MOVE 'E493' TO WS-ERR-CODE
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
       4050-EXIT.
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
           DISPLAY 'LIMCL0QY SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'LIMCL0QY RECORDS READ    ' WS-READ-CNT
           DISPLAY 'LIMCL0QY RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'LIMCL0QY ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
