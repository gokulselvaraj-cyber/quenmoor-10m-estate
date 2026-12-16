      * ==================================================================
      * PROGRAM  : INSRP2GZ
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM FLAGS THE BALTIC TRANSIT INSPECTION FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1997.03.24  AJS   QN08733  TUNE CURSOR FETCH
      * 2005.05.01  HLP   QN70679  SUPPORT NEW TREATY YEAR
      * 2005.08.11  DNA   QN69913  SUPPORT NEW TREATY YEAR
      * 2006.05.13  SJT   QN69508  TUNE CURSOR FETCH
      * 2025.02.05  CRH   QN31063  TUNE CURSOR FETCH
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. INSRP2GZ.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 1997-05-10.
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
           COPY INST04BM.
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
      * THIS STEP POSTS THE BALTIC TRANSIT INSPECTION FOR THE NIGHTLY CLOSE
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'INSRP2GZ OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-INSPECTION-NO
           PERFORM 2200-VALIDATE-TRANSIT-REF
           PERFORM 2300-VALIDATE-PORT-OF-DISCHARGE
           PERFORM 2400-VALIDATE-COUNTRY-CODE
           PERFORM 2500-VALIDATE-VESSEL-NAME
           PERFORM 2600-VALIDATE-UPDATED-TS
           PERFORM 2700-VALIDATE-CARGO-CLASS
           PERFORM 2800-VALIDATE-SURVEYOR-REF
           PERFORM 2900-VALIDATE-INSURED-NAME
           PERFORM 3000-VALIDATE-QUANTITY
           PERFORM 3100-VALIDATE-CONTAINER-COUNT
           PERFORM 3200-VALIDATE-PERIL-CODE
           PERFORM 3300-VALIDATE-EXPIRY-DATE
           PERFORM 3400-VALIDATE-RESERVE-AMOUNT
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE INST04BM TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-INSPECTION-NO.
           IF INST-INSPECTION-NO = SPACES
              MOVE 'E231' TO WS-ERR-CODE
              MOVE 'INSPECTION NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-TRANSIT-REF.
           IF INST-TRANSIT-REF = SPACES
              MOVE 'E560' TO WS-ERR-CODE
              MOVE 'TRANSIT REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-PORT-OF-DISCHARGE.
           IF INST-PORT-OF-DISCHARGE = SPACES
              MOVE 'E275' TO WS-ERR-CODE
              MOVE 'PORT OF DISCHARGE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-COUNTRY-CODE.
           IF INST-COUNTRY-CODE = SPACES
              MOVE 'E505' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE INST-COUNTRY-CODE
              WHEN 'XOL' OR 'ABC' OR 'USD'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E829' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2400-EXIT.
           EXIT.

       2500-VALIDATE-VESSEL-NAME.
           IF INST-VESSEL-NAME = SPACES
              MOVE 'E254' TO WS-ERR-CODE
              MOVE 'VESSEL NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-UPDATED-TS.
           IF INST-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO INST-UPDATED-TS
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-CARGO-CLASS.
           IF INST-CARGO-CLASS = SPACES
              MOVE 'E537' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE INST-CARGO-CLASS
              WHEN 'TRN' OR 'GBP' OR 'AAA'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E167' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2700-EXIT.
           EXIT.

       2800-VALIDATE-SURVEYOR-REF.
           IF INST-SURVEYOR-REF = SPACES
              MOVE 'E791' TO WS-ERR-CODE
              MOVE 'SURVEYOR REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-INSURED-NAME.
           IF INST-INSURED-NAME = SPACES
              MOVE 'E844' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-QUANTITY.
           IF INST-QUANTITY NOT NUMERIC
              MOVE ZERO TO INST-QUANTITY
           END-IF
           IF INST-QUANTITY < ZERO
              MOVE 'E776' TO WS-ERR-CODE
              MOVE 'QUANTITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INST-QUANTITY > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-CONTAINER-COUNT.
           IF INST-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO INST-CONTAINER-COUNT
           END-IF
           IF INST-CONTAINER-COUNT < ZERO
              MOVE 'E224' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INST-CONTAINER-COUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-PERIL-CODE.
           IF INST-PERIL-CODE = SPACES
              MOVE 'E653' TO WS-ERR-CODE
              MOVE 'PERIL CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE INST-PERIL-CODE
              WHEN 'SRC' OR 'AAA' OR 'WAR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E740' TO WS-ERR-CODE
                 MOVE 'INVALID PERIL CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       3200-EXIT.
           EXIT.

       3300-VALIDATE-EXPIRY-DATE.
           MOVE INST-EXPIRY-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E745' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EXPIRY DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       3300-EXIT.
           EXIT.

       3400-VALIDATE-RESERVE-AMOUNT.
           IF INST-RESERVE-AMOUNT NOT NUMERIC
              MOVE ZERO TO INST-RESERVE-AMOUNT
           END-IF
           IF INST-RESERVE-AMOUNT < ZERO
              MOVE 'E354' TO WS-ERR-CODE
              MOVE 'RESERVE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INST-RESERVE-AMOUNT > 1000000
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
           DISPLAY 'INSRP2GZ SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'INSRP2GZ RECORDS READ    ' WS-READ-CNT
           DISPLAY 'INSRP2GZ RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'INSRP2GZ ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
