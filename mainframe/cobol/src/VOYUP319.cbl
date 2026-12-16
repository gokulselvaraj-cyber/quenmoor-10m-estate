      * ==================================================================
      * PROGRAM  : VOYUP319
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM REPORTS ON THE NORDIC1INLAND VOYAGE FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1994.07.05  BGE   QN35770  ADD AUDIT TRAIL RECORD
      * 2000.01.04  AJS   QN23149  SUPPORT NEW TREATY YEAR
      * 2001.04.22  TVO   QN43567  Y2K DATE EXPANSION
      * 2005.06.18  DNA   QN43144  SUPPORT NEW TREATY YEAR
      * 2010.09.09  AJS   QN79592  TUNE CURSOR FETCH
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. VOYUP319.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 1996-09-19.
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
           COPY VOYI06TC.
       FD  OUT-FILE
           RECORDING MODE IS F
           BLOCK CONTAINS 0 RECORDS.
       01  OUT-REC                    PIC X(200).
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
       01  HV-VOYAGE-NO                PIC X(12).
       01  HV-INLAND-REF               PIC X(12).
       01  HV-GROSS-AMOUNT             PIC S9(11)V99 COMP-3.
       01  HV-CONTAINER-COUNT          PIC S9(9) COMP.
       01  HV-LINE-COUNT               PIC S9(9) COMP.
       01  HV-CURRENCY-CODE            PIC X(3).
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT VOYAGE_NO, INLAND_REF, GROSS_AMOUNT, CONTAINER_COUNT
                FROM QNM.NORDIC1INLAND_VOYAGE
               WHERE STATUS_CODE = 'N'
               ORDER BY VOYAGE_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP RE-RATES THE NORDIC1INLAND VOYAGE FOR THE MONTHLY BORDEREAU
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'VOYUP319 OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-VOYAGE-NO
           PERFORM 2200-VALIDATE-INLAND-REF
           PERFORM 2300-VALIDATE-GROSS-AMOUNT
           PERFORM 2400-VALIDATE-CONTAINER-COUNT
           PERFORM 2500-VALIDATE-LINE-COUNT
           PERFORM 2600-VALIDATE-CURRENCY-CODE
           PERFORM 2700-VALIDATE-PORT-OF-LOADING
           PERFORM 2800-VALIDATE-VOYAGE-REF
           PERFORM 2900-VALIDATE-TAX-AMOUNT
           PERFORM 3000-VALIDATE-DEDUCTIBLE-AMOUNT
           PERFORM 3100-VALIDATE-RESERVE-AMOUNT
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE VOYI06TC TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-VOYAGE-NO.
           IF VOYI-VOYAGE-NO = SPACES
              MOVE 'E249' TO WS-ERR-CODE
              MOVE 'VOYAGE NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-INLAND-REF.
           IF VOYI-INLAND-REF = SPACES
              MOVE 'E672' TO WS-ERR-CODE
              MOVE 'INLAND REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-GROSS-AMOUNT.
           IF VOYI-GROSS-AMOUNT NOT NUMERIC
              MOVE ZERO TO VOYI-GROSS-AMOUNT
           END-IF
           IF VOYI-GROSS-AMOUNT < ZERO
              MOVE 'E752' TO WS-ERR-CODE
              MOVE 'GROSS AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF VOYI-GROSS-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-CONTAINER-COUNT.
           IF VOYI-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO VOYI-CONTAINER-COUNT
           END-IF
           IF VOYI-CONTAINER-COUNT < ZERO
              MOVE 'E252' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF VOYI-CONTAINER-COUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-LINE-COUNT.
           IF VOYI-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO VOYI-LINE-COUNT
           END-IF
           IF VOYI-LINE-COUNT < ZERO
              MOVE 'E821' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF VOYI-LINE-COUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-CURRENCY-CODE.
           IF VOYI-CURRENCY-CODE = SPACES
              MOVE 'E411' TO WS-ERR-CODE
              MOVE 'CURRENCY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE VOYI-CURRENCY-CODE
              WHEN 'USD' OR 'WAR' OR 'TRN'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E423' TO WS-ERR-CODE
                 MOVE 'INVALID CURRENCY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2600-EXIT.
           EXIT.

       2700-VALIDATE-PORT-OF-LOADING.
           IF VOYI-PORT-OF-LOADING = SPACES
              MOVE 'E115' TO WS-ERR-CODE
              MOVE 'PORT OF LOADING IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-VOYAGE-REF.
           IF VOYI-VOYAGE-REF = SPACES
              MOVE 'E993' TO WS-ERR-CODE
              MOVE 'VOYAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-TAX-AMOUNT.
           IF VOYI-TAX-AMOUNT NOT NUMERIC
              MOVE ZERO TO VOYI-TAX-AMOUNT
           END-IF
           IF VOYI-TAX-AMOUNT < ZERO
              MOVE 'E832' TO WS-ERR-CODE
              MOVE 'TAX AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF VOYI-TAX-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-DEDUCTIBLE-AMOUNT.
           IF VOYI-DEDUCTIBLE-AMOUNT NOT NUMERIC
              MOVE ZERO TO VOYI-DEDUCTIBLE-AMOUNT
           END-IF
           IF VOYI-DEDUCTIBLE-AMOUNT < ZERO
              MOVE 'E425' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF VOYI-DEDUCTIBLE-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-RESERVE-AMOUNT.
           IF VOYI-RESERVE-AMOUNT NOT NUMERIC
              MOVE ZERO TO VOYI-RESERVE-AMOUNT
           END-IF
           IF VOYI-RESERVE-AMOUNT < ZERO
              MOVE 'E416' TO WS-ERR-CODE
              MOVE 'RESERVE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF VOYI-RESERVE-AMOUNT > 999999999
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
           DISPLAY 'VOYUP319 SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'VOYUP319 RECORDS READ    ' WS-READ-CNT
           DISPLAY 'VOYUP319 RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'VOYUP319 ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
