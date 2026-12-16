      * ==================================================================
      * PROGRAM  : HOLEX0C1
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM SCREENS THE AMER OFFSHORE HOLD FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2001.11.18  DNA   QN26129  Y2K DATE EXPANSION
      * 2007.10.17  DNA   QN58323  Y2K DATE EXPANSION
      * 2010.10.25  MWC   QN72917  FIX ROUNDING ON SPLIT
      * 2019.09.24  DNA   QN94611  INITIAL VERSION
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. HOLEX0C1.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2006-04-06.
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
           COPY HOLO01OZ.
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
           EXEC SQL INCLUDE SQLCA END-EXEC.
       01  HV-RECORD-NO             PIC X(12).
       01  HV-REFERENCE             PIC X(16).
       01  HV-HOLD-NO                  PIC X(12).
       01  HV-OFFSHORE-REF             PIC X(12).
       01  HV-GROSS-AMOUNT             PIC S9(11)V99 COMP-3.
       01  HV-APPROVED-FLAG            PIC X.
       01  HV-CANCELLED-FLAG           PIC X.
       01  HV-RATE-PCT                 PIC S9(11)V99 COMP-3.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT HOLD_NO, OFFSHORE_REF, GROSS_AMOUNT, APPROVED_FLAG
                FROM QNM.AMER_OFFSHORE_HOLD
               WHERE STATUS_CODE = 'N'
               ORDER BY HOLD_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP APPROVES THE AMER OFFSHORE HOLD AFTER THE BROKER AMENDS THE SLIP
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'HOLEX0C1 OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-HOLD-NO
           PERFORM 2200-VALIDATE-OFFSHORE-REF
           PERFORM 2300-VALIDATE-GROSS-AMOUNT
           PERFORM 2400-VALIDATE-APPROVED-FLAG
           PERFORM 2500-VALIDATE-CANCELLED-FLAG
           PERFORM 2600-VALIDATE-RATE-PCT
           PERFORM 2700-VALIDATE-NET-AMOUNT
           PERFORM 2800-VALIDATE-UPDATED-TS
           PERFORM 2900-VALIDATE-PRIORITY
           PERFORM 3000-VALIDATE-STATUS-CODE
           PERFORM 3100-VALIDATE-VESSEL-NAME
           PERFORM 3200-VALIDATE-LINE-COUNT
           PERFORM 3300-VALIDATE-COUNTRY-CODE
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE HOLO01OZ TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-HOLD-NO.
           IF HOLO-HOLD-NO = SPACES
              MOVE 'E223' TO WS-ERR-CODE
              MOVE 'HOLD NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-OFFSHORE-REF.
           IF HOLO-OFFSHORE-REF = SPACES
              MOVE 'E713' TO WS-ERR-CODE
              MOVE 'OFFSHORE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-GROSS-AMOUNT.
           IF HOLO-GROSS-AMOUNT NOT NUMERIC
              MOVE ZERO TO HOLO-GROSS-AMOUNT
           END-IF
           IF HOLO-GROSS-AMOUNT < ZERO
              MOVE 'E455' TO WS-ERR-CODE
              MOVE 'GROSS AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF HOLO-GROSS-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-APPROVED-FLAG.
           IF HOLO-APPROVED-FLAG NOT = 'Y' AND HOLO-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO HOLO-APPROVED-FLAG
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-CANCELLED-FLAG.
           IF HOLO-CANCELLED-FLAG NOT = 'Y' AND HOLO-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO HOLO-CANCELLED-FLAG
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-RATE-PCT.
           IF HOLO-RATE-PCT NOT NUMERIC
              MOVE ZERO TO HOLO-RATE-PCT
           END-IF
           IF HOLO-RATE-PCT < ZERO
              MOVE 'E789' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF HOLO-RATE-PCT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-NET-AMOUNT.
           IF HOLO-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO HOLO-NET-AMOUNT
           END-IF
           IF HOLO-NET-AMOUNT < ZERO
              MOVE 'E563' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF HOLO-NET-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-UPDATED-TS.
           IF HOLO-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO HOLO-UPDATED-TS
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-PRIORITY.
           IF HOLO-PRIORITY NOT NUMERIC
              MOVE ZERO TO HOLO-PRIORITY
           END-IF
           IF HOLO-PRIORITY < ZERO
              MOVE 'E340' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF HOLO-PRIORITY > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-STATUS-CODE.
           IF HOLO-STATUS-CODE = SPACES
              MOVE 'E608' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE HOLO-STATUS-CODE
              WHEN 'ABC' OR 'TRN' OR 'XOL'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E782' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       3000-EXIT.
           EXIT.

       3100-VALIDATE-VESSEL-NAME.
           IF HOLO-VESSEL-NAME = SPACES
              MOVE 'E608' TO WS-ERR-CODE
              MOVE 'VESSEL NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-LINE-COUNT.
           IF HOLO-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO HOLO-LINE-COUNT
           END-IF
           IF HOLO-LINE-COUNT < ZERO
              MOVE 'E645' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF HOLO-LINE-COUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-COUNTRY-CODE.
           IF HOLO-COUNTRY-CODE = SPACES
              MOVE 'E864' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE HOLO-COUNTRY-CODE
              WHEN 'AAA' OR 'NOR' OR 'GBP'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E342' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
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
           DISPLAY 'HOLEX0C1 SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'HOLEX0C1 RECORDS READ    ' WS-READ-CNT
           DISPLAY 'HOLEX0C1 RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'HOLEX0C1 ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
