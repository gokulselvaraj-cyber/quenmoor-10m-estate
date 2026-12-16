      * ==================================================================
      * PROGRAM  : CESEX135
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM POSTS THE EMEA1CARGO CESSION FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1999.04.13  PLN   QN72226  ADD CURRENCY EDIT
      * 2023.01.14  TVO   QN46170  SUPPORT NEW TREATY YEAR
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CESEX135.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2013-03-18.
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
           COPY CESC059V.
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
       01  HV-CESSION-NO               PIC X(12).
       01  HV-CARGO-REF                PIC X(12).
       01  HV-RATE-PCT                 PIC S9(11)V99 COMP-3.
       01  HV-CREATED-TS               PIC X(26).
       01  HV-EXPIRY-DATE              PIC 9(8).
       01  HV-PORT-OF-LOADING          PIC X(5).
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT CESSION_NO, CARGO_REF, RATE_PCT, CREATED_TS
                FROM QNM.EMEA1CARGO_CESSION
               WHERE STATUS_CODE = 'N'
               ORDER BY CESSION_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP VALIDATES THE EMEA1CARGO CESSION WHEN THE VESSEL CHANGES FLAG
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'CESEX135 OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-CESSION-NO
           PERFORM 2200-VALIDATE-CARGO-REF
           PERFORM 2300-VALIDATE-RATE-PCT
           PERFORM 2400-VALIDATE-CREATED-TS
           PERFORM 2500-VALIDATE-EXPIRY-DATE
           PERFORM 2600-VALIDATE-PORT-OF-LOADING
           PERFORM 2700-VALIDATE-NET-AMOUNT
           PERFORM 2800-VALIDATE-TAX-AMOUNT
           PERFORM 2900-VALIDATE-STATUS-CODE
           PERFORM 3000-VALIDATE-TREATY-REF
           PERFORM 3100-VALIDATE-LINE-COUNT
           PERFORM 3200-VALIDATE-REMARKS
           PERFORM 3300-VALIDATE-LIEN-FLAG
           PERFORM 3400-VALIDATE-UPDATED-TS
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE CESC059V TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-CESSION-NO.
           IF CESC-CESSION-NO = SPACES
              MOVE 'E707' TO WS-ERR-CODE
              MOVE 'CESSION NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-CARGO-REF.
           IF CESC-CARGO-REF = SPACES
              MOVE 'E662' TO WS-ERR-CODE
              MOVE 'CARGO REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-RATE-PCT.
           IF CESC-RATE-PCT NOT NUMERIC
              MOVE ZERO TO CESC-RATE-PCT
           END-IF
           IF CESC-RATE-PCT < ZERO
              MOVE 'E464' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CESC-RATE-PCT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-CREATED-TS.
           IF CESC-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO CESC-CREATED-TS
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-EXPIRY-DATE.
           MOVE CESC-EXPIRY-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E860' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EXPIRY DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-PORT-OF-LOADING.
           IF CESC-PORT-OF-LOADING = SPACES
              MOVE 'E140' TO WS-ERR-CODE
              MOVE 'PORT OF LOADING IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-NET-AMOUNT.
           IF CESC-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO CESC-NET-AMOUNT
           END-IF
           IF CESC-NET-AMOUNT < ZERO
              MOVE 'E943' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CESC-NET-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-TAX-AMOUNT.
           IF CESC-TAX-AMOUNT NOT NUMERIC
              MOVE ZERO TO CESC-TAX-AMOUNT
           END-IF
           IF CESC-TAX-AMOUNT < ZERO
              MOVE 'E544' TO WS-ERR-CODE
              MOVE 'TAX AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CESC-TAX-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-STATUS-CODE.
           IF CESC-STATUS-CODE = SPACES
              MOVE 'E777' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE CESC-STATUS-CODE
              WHEN 'NOR' OR 'WAR' OR 'SRC'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E177' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2900-EXIT.
           EXIT.

       3000-VALIDATE-TREATY-REF.
           IF CESC-TREATY-REF = SPACES
              MOVE 'E981' TO WS-ERR-CODE
              MOVE 'TREATY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-LINE-COUNT.
           IF CESC-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO CESC-LINE-COUNT
           END-IF
           IF CESC-LINE-COUNT < ZERO
              MOVE 'E110' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CESC-LINE-COUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-REMARKS.
           IF CESC-REMARKS = SPACES
              MOVE 'E957' TO WS-ERR-CODE
              MOVE 'REMARKS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-LIEN-FLAG.
           IF CESC-LIEN-FLAG NOT = 'Y' AND CESC-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO CESC-LIEN-FLAG
           END-IF
       3300-EXIT.
           EXIT.

       3400-VALIDATE-UPDATED-TS.
           IF CESC-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO CESC-UPDATED-TS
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
           DISPLAY 'CESEX135 SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'CESEX135 RECORDS READ    ' WS-READ-CNT
           DISPLAY 'CESEX135 RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'CESEX135 ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
