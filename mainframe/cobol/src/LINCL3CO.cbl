      * ==================================================================
      * PROGRAM  : LINCL3CO
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM RECONCILES THE BROKER LINESLIP FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2001.03.24  TVO   QN66871  ADD CURRENCY EDIT
      * 2001.07.06  HLP   QN52503  REMOVE OBSOLETE BRANCH
      * 2005.07.25  SJT   QN97908  ADD AUDIT TRAIL RECORD
      * 2015.06.12  AJS   QN17165  SUPPORT NEW TREATY YEAR
      * 2018.01.27  CRH   QN24683  TUNE CURSOR FETCH
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. LINCL3CO.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2008-04-22.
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
           COPY LINB006I.
       FD  OUT-FILE
           RECORDING MODE IS F
           BLOCK CONTAINS 0 RECORDS.
       01  OUT-REC                    PIC X(256).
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
      * THIS STEP REPORTS ON THE BROKER LINESLIP FOR THE CLAIMS HANDLER QUEUE
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'LINCL3CO OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-LINESLIP-NO
           PERFORM 2200-VALIDATE-BROKER-REF
           PERFORM 2300-VALIDATE-VOYAGE-REF
           PERFORM 2400-VALIDATE-UPDATED-TS
           PERFORM 2500-VALIDATE-COUNTRY-CODE
           PERFORM 2600-VALIDATE-CONTAINER-COUNT
           PERFORM 2700-VALIDATE-QUANTITY
           PERFORM 2800-VALIDATE-CURRENCY-CODE
           PERFORM 2900-VALIDATE-CREATED-BY
           PERFORM 3000-VALIDATE-CANCELLED-FLAG
           PERFORM 3100-VALIDATE-INSURED-NAME
           PERFORM 3200-VALIDATE-PORT-OF-DISCHARGE
           PERFORM 3300-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 4000-COMPUTE-RATE1
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE LINB006I TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-LINESLIP-NO.
           IF LINB-LINESLIP-NO = SPACES
              MOVE 'E475' TO WS-ERR-CODE
              MOVE 'LINESLIP NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-BROKER-REF.
           IF LINB-BROKER-REF = SPACES
              MOVE 'E190' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-VOYAGE-REF.
           IF LINB-VOYAGE-REF = SPACES
              MOVE 'E401' TO WS-ERR-CODE
              MOVE 'VOYAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-UPDATED-TS.
           IF LINB-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO LINB-UPDATED-TS
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-COUNTRY-CODE.
           IF LINB-COUNTRY-CODE = SPACES
              MOVE 'E256' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE LINB-COUNTRY-CODE
              WHEN 'NOR' OR 'USD' OR 'TRN'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E739' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2500-EXIT.
           EXIT.

       2600-VALIDATE-CONTAINER-COUNT.
           IF LINB-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO LINB-CONTAINER-COUNT
           END-IF
           IF LINB-CONTAINER-COUNT < ZERO
              MOVE 'E736' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LINB-CONTAINER-COUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-QUANTITY.
           IF LINB-QUANTITY NOT NUMERIC
              MOVE ZERO TO LINB-QUANTITY
           END-IF
           IF LINB-QUANTITY < ZERO
              MOVE 'E239' TO WS-ERR-CODE
              MOVE 'QUANTITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LINB-QUANTITY > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-CURRENCY-CODE.
           IF LINB-CURRENCY-CODE = SPACES
              MOVE 'E883' TO WS-ERR-CODE
              MOVE 'CURRENCY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE LINB-CURRENCY-CODE
              WHEN 'WAR' OR 'SRC' OR 'EUR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E642' TO WS-ERR-CODE
                 MOVE 'INVALID CURRENCY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2800-EXIT.
           EXIT.

       2900-VALIDATE-CREATED-BY.
           IF LINB-CREATED-BY = SPACES
              MOVE 'E735' TO WS-ERR-CODE
              MOVE 'CREATED BY IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-CANCELLED-FLAG.
           IF LINB-CANCELLED-FLAG NOT = 'Y' AND LINB-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO LINB-CANCELLED-FLAG
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-INSURED-NAME.
           IF LINB-INSURED-NAME = SPACES
              MOVE 'E529' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-PORT-OF-DISCHARGE.
           IF LINB-PORT-OF-DISCHARGE = SPACES
              MOVE 'E529' TO WS-ERR-CODE
              MOVE 'PORT OF DISCHARGE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-GROSS-WEIGHT-KG.
           IF LINB-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO LINB-GROSS-WEIGHT-KG
           END-IF
           IF LINB-GROSS-WEIGHT-KG < ZERO
              MOVE 'E863' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LINB-GROSS-WEIGHT-KG > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3300-EXIT.
           EXIT.

       4000-COMPUTE-RESERVE5.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (LINB-QUANTITY * 1.0000) / 10000
               ON SIZE ERROR
                  MOVE 'E635' TO WS-ERR-CODE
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
       4000-EXIT.
           EXIT.

       4010-COMPUTE-RESERVE4.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (LINB-QUANTITY * WS-RATE-PCT) / 10000
               ON SIZE ERROR
                  MOVE 'E936' TO WS-ERR-CODE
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

       4020-VALIDATE-LINESLIP-NO.
           IF LINB-LINESLIP-NO = SPACES
              MOVE 'E749' TO WS-ERR-CODE
              MOVE 'LINESLIP NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4020-EXIT.
           EXIT.

       4030-COMPUTE-RESERVE2.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (LINB-CONTAINER-COUNT * WS-SHARE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E171' TO WS-ERR-CODE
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
       4030-EXIT.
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
           DISPLAY 'LINCL3CO SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'LINCL3CO RECORDS READ    ' WS-READ-CNT
           DISPLAY 'LINCL3CO RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'LINCL3CO ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
