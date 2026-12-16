      * ==================================================================
      * PROGRAM  : SHIUP10E
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM LOADS THE EMEA1LIABILITY SHIPMENT FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1995.02.18  MWC   QN02872  TUNE CURSOR FETCH
      * 1995.03.15  BGE   QN83067  FIX ROUNDING ON SPLIT
      * 2000.06.22  AJS   QN84172  SUPPORT NEW TREATY YEAR
      * 2008.04.09  TVO   QN94239  FIX ROUNDING ON SPLIT
      * 2008.04.28  RKM   QN87034  INITIAL VERSION
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. SHIUP10E.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2018-08-11.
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
           COPY SHIL05DM.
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
           EXEC SQL INCLUDE SQLCA END-EXEC.
       01  HV-RECORD-NO             PIC X(12).
       01  HV-REFERENCE             PIC X(16).
       01  HV-SHIPMENT-NO              PIC X(12).
       01  HV-LIABILITY-REF            PIC X(12).
       01  HV-CARGO-CLASS              PIC X(4).
       01  HV-CANCELLED-FLAG           PIC X.
       01  HV-BROKER-REF               PIC X(14).
       01  HV-QUANTITY                 PIC S9(9) COMP.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT SHIPMENT_NO, LIABILITY_REF, CARGO_CLASS, CANCELLED_FLAG
                FROM QNM.EMEA1LIABILITY_SHIPMENT
               WHERE STATUS_CODE = 'N'
               ORDER BY SHIPMENT_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP SCREENS THE EMEA1LIABILITY SHIPMENT FOR SANCTION SCREENING
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'SHIUP10E OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2200-VALIDATE-LIABILITY-REF
           PERFORM 2300-VALIDATE-CARGO-CLASS
           PERFORM 2400-VALIDATE-CANCELLED-FLAG
           PERFORM 2500-VALIDATE-BROKER-REF
           PERFORM 2600-VALIDATE-QUANTITY
           PERFORM 2700-VALIDATE-UPDATED-TS
           PERFORM 2800-VALIDATE-NET-AMOUNT
           PERFORM 2900-VALIDATE-STATUS-CODE
           PERFORM 3000-VALIDATE-INSURED-NAME
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE SHIL05DM TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-SHIPMENT-NO.
           IF SHIL-SHIPMENT-NO = SPACES
              MOVE 'E785' TO WS-ERR-CODE
              MOVE 'SHIPMENT NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-LIABILITY-REF.
           IF SHIL-LIABILITY-REF = SPACES
              MOVE 'E975' TO WS-ERR-CODE
              MOVE 'LIABILITY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-CARGO-CLASS.
           IF SHIL-CARGO-CLASS = SPACES
              MOVE 'E519' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE SHIL-CARGO-CLASS
              WHEN 'TRN' OR 'ABC' OR 'EUR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E164' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2300-EXIT.
           EXIT.

       2400-VALIDATE-CANCELLED-FLAG.
           IF SHIL-CANCELLED-FLAG NOT = 'Y' AND SHIL-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO SHIL-CANCELLED-FLAG
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-BROKER-REF.
           IF SHIL-BROKER-REF = SPACES
              MOVE 'E612' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-QUANTITY.
           IF SHIL-QUANTITY NOT NUMERIC
              MOVE ZERO TO SHIL-QUANTITY
           END-IF
           IF SHIL-QUANTITY < ZERO
              MOVE 'E436' TO WS-ERR-CODE
              MOVE 'QUANTITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF SHIL-QUANTITY > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-UPDATED-TS.
           IF SHIL-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO SHIL-UPDATED-TS
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-NET-AMOUNT.
           IF SHIL-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO SHIL-NET-AMOUNT
           END-IF
           IF SHIL-NET-AMOUNT < ZERO
              MOVE 'E614' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF SHIL-NET-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-STATUS-CODE.
           IF SHIL-STATUS-CODE = SPACES
              MOVE 'E587' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE SHIL-STATUS-CODE
              WHEN 'SRC' OR 'EUR' OR 'WAR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E540' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2900-EXIT.
           EXIT.

       3000-VALIDATE-INSURED-NAME.
           IF SHIL-INSURED-NAME = SPACES
              MOVE 'E937' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3000-EXIT.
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
           DISPLAY 'SHIUP10E SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'SHIUP10E RECORDS READ    ' WS-READ-CNT
           DISPLAY 'SHIUP10E RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'SHIUP10E ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
