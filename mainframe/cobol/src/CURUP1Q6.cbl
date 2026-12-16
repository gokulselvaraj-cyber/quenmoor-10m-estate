      * ==================================================================
      * PROGRAM  : CURUP1Q6
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM REPORTS ON THE HULL CURRENCY FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1996.08.11  DNA   QN59178  INITIAL VERSION
      * 2007.01.19  HLP   QN88107  SUPPORT NEW TREATY YEAR
      * 2011.04.03  MWC   QN40466  REMOVE OBSOLETE BRANCH
      * 2016.07.22  BGE   QN20024  REMOVE OBSOLETE BRANCH
      * 2024.02.07  PLN   QN88731  Y2K DATE EXPANSION
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CURUP1Q6.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2015-09-01.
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
           COPY CURH00HF.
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
       01  HV-CURRENCY-NO              PIC X(12).
       01  HV-HULL-REF                 PIC X(12).
       01  HV-GROSS-AMOUNT             PIC S9(11)V99 COMP-3.
       01  HV-EFFECTIVE-DATE           PIC 9(8).
       01  HV-VOYAGE-REF               PIC X(16).
       01  HV-EXPIRY-DATE              PIC 9(8).
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE
                FROM QNM.HULL_CURRENCY
               WHERE STATUS_CODE = 'N'
               ORDER BY CURRENCY_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP ENRICHES THE HULL CURRENCY FOR THE CLAIMS HANDLER QUEUE
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'CURUP1Q6 OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-CURRENCY-NO
           PERFORM 2200-VALIDATE-HULL-REF
           PERFORM 2300-VALIDATE-GROSS-AMOUNT
           PERFORM 2400-VALIDATE-EFFECTIVE-DATE
           PERFORM 2500-VALIDATE-VOYAGE-REF
           PERFORM 2600-VALIDATE-EXPIRY-DATE
           PERFORM 2700-VALIDATE-QUANTITY
           PERFORM 2800-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 2900-VALIDATE-VESSEL-NAME
           PERFORM 3000-VALIDATE-CREATED-TS
           PERFORM 3100-VALIDATE-CREATED-BY
           PERFORM 3200-VALIDATE-PORT-OF-LOADING
           PERFORM 3300-VALIDATE-CARGO-CLASS
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE CURH00HF TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-CURRENCY-NO.
           IF CURH-CURRENCY-NO = SPACES
              MOVE 'E274' TO WS-ERR-CODE
              MOVE 'CURRENCY NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-HULL-REF.
           IF CURH-HULL-REF = SPACES
              MOVE 'E158' TO WS-ERR-CODE
              MOVE 'HULL REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-GROSS-AMOUNT.
           IF CURH-GROSS-AMOUNT NOT NUMERIC
              MOVE ZERO TO CURH-GROSS-AMOUNT
           END-IF
           IF CURH-GROSS-AMOUNT < ZERO
              MOVE 'E726' TO WS-ERR-CODE
              MOVE 'GROSS AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CURH-GROSS-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-EFFECTIVE-DATE.
           MOVE CURH-EFFECTIVE-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E442' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EFFECTIVE DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-VOYAGE-REF.
           IF CURH-VOYAGE-REF = SPACES
              MOVE 'E888' TO WS-ERR-CODE
              MOVE 'VOYAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-EXPIRY-DATE.
           MOVE CURH-EXPIRY-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E806' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EXPIRY DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-QUANTITY.
           IF CURH-QUANTITY NOT NUMERIC
              MOVE ZERO TO CURH-QUANTITY
           END-IF
           IF CURH-QUANTITY < ZERO
              MOVE 'E635' TO WS-ERR-CODE
              MOVE 'QUANTITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CURH-QUANTITY > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-GROSS-WEIGHT-KG.
           IF CURH-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO CURH-GROSS-WEIGHT-KG
           END-IF
           IF CURH-GROSS-WEIGHT-KG < ZERO
              MOVE 'E936' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CURH-GROSS-WEIGHT-KG > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-VESSEL-NAME.
           IF CURH-VESSEL-NAME = SPACES
              MOVE 'E314' TO WS-ERR-CODE
              MOVE 'VESSEL NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-CREATED-TS.
           IF CURH-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO CURH-CREATED-TS
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-CREATED-BY.
           IF CURH-CREATED-BY = SPACES
              MOVE 'E506' TO WS-ERR-CODE
              MOVE 'CREATED BY IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-PORT-OF-LOADING.
           IF CURH-PORT-OF-LOADING = SPACES
              MOVE 'E272' TO WS-ERR-CODE
              MOVE 'PORT OF LOADING IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-CARGO-CLASS.
           IF CURH-CARGO-CLASS = SPACES
              MOVE 'E465' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE CURH-CARGO-CLASS
              WHEN 'TRN' OR 'NOR' OR 'SRC'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E267' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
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
           DISPLAY 'CURUP1Q6 SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'CURUP1Q6 RECORDS READ    ' WS-READ-CNT
           DISPLAY 'CURUP1Q6 RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'CURUP1Q6 ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
