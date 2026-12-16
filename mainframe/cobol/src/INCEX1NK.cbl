      * ==================================================================
      * PROGRAM  : INCEX1NK
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM ALLOCATES THE STORAGE INCIDENT FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1994.03.18  PLN   QN36560  ADD AUDIT TRAIL RECORD
      * 2006.03.19  CRH   QN30209  REMOVE OBSOLETE BRANCH
      * 2011.01.06  AJS   QN44368  FIX ROUNDING ON SPLIT
      * 2022.03.21  CRH   QN49576  SUPPORT NEW TREATY YEAR
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. INCEX1NK.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2008-06-11.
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
           COPY INCS0061.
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
       01  HV-INCIDENT-NO              PIC X(12).
       01  HV-STORAGE-REF              PIC X(16).
       01  HV-INSURED-NAME             PIC X(60).
       01  HV-TAX-AMOUNT               PIC S9(11)V99 COMP-3.
       01  HV-APPROVED-FLAG            PIC X.
       01  HV-CREATED-BY               PIC X(12).
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT
                FROM QNM.STORAGE_INCIDENT
               WHERE STATUS_CODE = 'N'
               ORDER BY INCIDENT_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP VALIDATES THE STORAGE INCIDENT BEFORE IT REACHES THE LEDGER
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'INCEX1NK OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-INCIDENT-NO
           PERFORM 2200-VALIDATE-STORAGE-REF
           PERFORM 2300-VALIDATE-INSURED-NAME
           PERFORM 2400-VALIDATE-TAX-AMOUNT
           PERFORM 2500-VALIDATE-APPROVED-FLAG
           PERFORM 2600-VALIDATE-CREATED-BY
           PERFORM 2700-VALIDATE-RATE-PCT
           PERFORM 2800-VALIDATE-QUANTITY
           PERFORM 2900-VALIDATE-PERIL-CODE
           PERFORM 3000-VALIDATE-TREATY-REF
           PERFORM 3100-VALIDATE-STATUS-CODE
           PERFORM 3200-VALIDATE-CREATED-TS
           PERFORM 3300-VALIDATE-DEDUCTIBLE-AMOUNT
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE INCS0061 TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-INCIDENT-NO.
           IF INCS-INCIDENT-NO = SPACES
              MOVE 'E375' TO WS-ERR-CODE
              MOVE 'INCIDENT NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-STORAGE-REF.
           IF INCS-STORAGE-REF = SPACES
              MOVE 'E848' TO WS-ERR-CODE
              MOVE 'STORAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-INSURED-NAME.
           IF INCS-INSURED-NAME = SPACES
              MOVE 'E586' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-TAX-AMOUNT.
           IF INCS-TAX-AMOUNT NOT NUMERIC
              MOVE ZERO TO INCS-TAX-AMOUNT
           END-IF
           IF INCS-TAX-AMOUNT < ZERO
              MOVE 'E855' TO WS-ERR-CODE
              MOVE 'TAX AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INCS-TAX-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-APPROVED-FLAG.
           IF INCS-APPROVED-FLAG NOT = 'Y' AND INCS-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO INCS-APPROVED-FLAG
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-CREATED-BY.
           IF INCS-CREATED-BY = SPACES
              MOVE 'E316' TO WS-ERR-CODE
              MOVE 'CREATED BY IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-RATE-PCT.
           IF INCS-RATE-PCT NOT NUMERIC
              MOVE ZERO TO INCS-RATE-PCT
           END-IF
           IF INCS-RATE-PCT < ZERO
              MOVE 'E510' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INCS-RATE-PCT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-QUANTITY.
           IF INCS-QUANTITY NOT NUMERIC
              MOVE ZERO TO INCS-QUANTITY
           END-IF
           IF INCS-QUANTITY < ZERO
              MOVE 'E563' TO WS-ERR-CODE
              MOVE 'QUANTITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INCS-QUANTITY > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-PERIL-CODE.
           IF INCS-PERIL-CODE = SPACES
              MOVE 'E899' TO WS-ERR-CODE
              MOVE 'PERIL CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE INCS-PERIL-CODE
              WHEN 'SRC' OR 'XOL' OR 'USD'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E916' TO WS-ERR-CODE
                 MOVE 'INVALID PERIL CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2900-EXIT.
           EXIT.

       3000-VALIDATE-TREATY-REF.
           IF INCS-TREATY-REF = SPACES
              MOVE 'E387' TO WS-ERR-CODE
              MOVE 'TREATY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-STATUS-CODE.
           IF INCS-STATUS-CODE = SPACES
              MOVE 'E220' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE INCS-STATUS-CODE
              WHEN 'SRC' OR 'WAR' OR 'USD'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E887' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       3100-EXIT.
           EXIT.

       3200-VALIDATE-CREATED-TS.
           IF INCS-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO INCS-CREATED-TS
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-DEDUCTIBLE-AMOUNT.
           IF INCS-DEDUCTIBLE-AMOUNT NOT NUMERIC
              MOVE ZERO TO INCS-DEDUCTIBLE-AMOUNT
           END-IF
           IF INCS-DEDUCTIBLE-AMOUNT < ZERO
              MOVE 'E553' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INCS-DEDUCTIBLE-AMOUNT > 99999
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
           DISPLAY 'INCEX1NK SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'INCEX1NK RECORDS READ    ' WS-READ-CNT
           DISPLAY 'INCEX1NK RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'INCEX1NK ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
