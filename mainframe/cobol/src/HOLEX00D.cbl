      * ==================================================================
      * PROGRAM  : HOLEX00D
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM VALIDATES THE LIABILITY HOLD FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1994.02.07  AJS   QN63920  ADD AUDIT TRAIL RECORD
      * 1999.09.03  BGE   QN25710  TUNE CURSOR FETCH
      * 2017.03.04  HLP   QN25541  FIX ROUNDING ON SPLIT
      * 2017.11.12  AJS   QN79737  Y2K DATE EXPANSION
      * 2020.11.10  SJT   QN10638  FIX ROUNDING ON SPLIT
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. HOLEX00D.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2022-11-05.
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
           COPY HOLL00CN.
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
           EXEC SQL INCLUDE SQLCA END-EXEC.
       01  HV-RECORD-NO             PIC X(12).
       01  HV-REFERENCE             PIC X(16).
       01  HV-HOLD-NO                  PIC X(12).
       01  HV-LIABILITY-REF            PIC X(12).
       01  HV-LIEN-FLAG                PIC X.
       01  HV-PRIORITY                 PIC S9(9) COMP.
       01  HV-UPDATED-TS               PIC X(26).
       01  HV-SURVEYOR-REF             PIC X(12).
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT HOLD_NO, LIABILITY_REF, LIEN_FLAG, PRIORITY
                FROM QNM.LIABILITY_HOLD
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
      * THIS STEP ENRICHES THE LIABILITY HOLD SO FINANCE CAN RECONCILE
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'HOLEX00D OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2200-VALIDATE-LIABILITY-REF
           PERFORM 2300-VALIDATE-LIEN-FLAG
           PERFORM 2400-VALIDATE-PRIORITY
           PERFORM 2500-VALIDATE-UPDATED-TS
           PERFORM 2600-VALIDATE-SURVEYOR-REF
           PERFORM 2700-VALIDATE-PORT-OF-LOADING
           PERFORM 2800-VALIDATE-STATUS-CODE
           PERFORM 2900-VALIDATE-VESSEL-NAME
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE HOLL00CN TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-HOLD-NO.
           IF HOLL-HOLD-NO = SPACES
              MOVE 'E837' TO WS-ERR-CODE
              MOVE 'HOLD NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-LIABILITY-REF.
           IF HOLL-LIABILITY-REF = SPACES
              MOVE 'E666' TO WS-ERR-CODE
              MOVE 'LIABILITY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-LIEN-FLAG.
           IF HOLL-LIEN-FLAG NOT = 'Y' AND HOLL-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO HOLL-LIEN-FLAG
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-PRIORITY.
           IF HOLL-PRIORITY NOT NUMERIC
              MOVE ZERO TO HOLL-PRIORITY
           END-IF
           IF HOLL-PRIORITY < ZERO
              MOVE 'E507' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF HOLL-PRIORITY > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-UPDATED-TS.
           IF HOLL-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO HOLL-UPDATED-TS
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-SURVEYOR-REF.
           IF HOLL-SURVEYOR-REF = SPACES
              MOVE 'E651' TO WS-ERR-CODE
              MOVE 'SURVEYOR REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-PORT-OF-LOADING.
           IF HOLL-PORT-OF-LOADING = SPACES
              MOVE 'E300' TO WS-ERR-CODE
              MOVE 'PORT OF LOADING IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-STATUS-CODE.
           IF HOLL-STATUS-CODE = SPACES
              MOVE 'E462' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE HOLL-STATUS-CODE
              WHEN 'ABC' OR 'XOL' OR 'USD'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E736' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2800-EXIT.
           EXIT.

       2900-VALIDATE-VESSEL-NAME.
           IF HOLL-VESSEL-NAME = SPACES
              MOVE 'E350' TO WS-ERR-CODE
              MOVE 'VESSEL NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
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
           DISPLAY 'HOLEX00D SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'HOLEX00D RECORDS READ    ' WS-READ-CNT
           DISPLAY 'HOLEX00D RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'HOLEX00D ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
