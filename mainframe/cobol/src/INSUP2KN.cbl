      * ==================================================================
      * PROGRAM  : INSUP2KN
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM REVERSES THE LEVANT CARGO INSPECTION FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2001.12.25  BGE   QN74457  ADD CURRENCY EDIT
      * 2003.06.17  SJT   QN41217  ADD AUDIT TRAIL RECORD
      * 2009.01.25  RKM   QN81256  REMOVE OBSOLETE BRANCH
      * 2020.10.23  TVO   QN15385  ADD CURRENCY EDIT
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. INSUP2KN.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2021-10-04.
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
           COPY INSC04JY.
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
       01  HV-INSPECTION-NO            PIC X(12).
       01  HV-CARGO-REF                PIC X(10).
       01  HV-CANCELLED-FLAG           PIC X.
       01  HV-RATE-PCT                 PIC S9(11)V99 COMP-3.
       01  HV-CREATED-BY               PIC X(12).
       01  HV-STATUS-CODE              PIC X(3).
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, RATE_PCT
                FROM QNM.LEVANT_CARGO_INSPECTION
               WHERE STATUS_CODE = 'N'
               ORDER BY INSPECTION_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP APPROVES THE LEVANT CARGO INSPECTION SO FINANCE CAN RECONCILE
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'INSUP2KN OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2200-VALIDATE-CARGO-REF
           PERFORM 2300-VALIDATE-CANCELLED-FLAG
           PERFORM 2400-VALIDATE-RATE-PCT
           PERFORM 2500-VALIDATE-CREATED-BY
           PERFORM 2600-VALIDATE-STATUS-CODE
           PERFORM 2700-VALIDATE-LIEN-FLAG
           PERFORM 2800-VALIDATE-VESSEL-NAME
           PERFORM 2900-VALIDATE-BROKER-REF
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE INSC04JY TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-INSPECTION-NO.
           IF INSC-INSPECTION-NO = SPACES
              MOVE 'E835' TO WS-ERR-CODE
              MOVE 'INSPECTION NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-CARGO-REF.
           IF INSC-CARGO-REF = SPACES
              MOVE 'E762' TO WS-ERR-CODE
              MOVE 'CARGO REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-CANCELLED-FLAG.
           IF INSC-CANCELLED-FLAG NOT = 'Y' AND INSC-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO INSC-CANCELLED-FLAG
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-RATE-PCT.
           IF INSC-RATE-PCT NOT NUMERIC
              MOVE ZERO TO INSC-RATE-PCT
           END-IF
           IF INSC-RATE-PCT < ZERO
              MOVE 'E818' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF INSC-RATE-PCT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-CREATED-BY.
           IF INSC-CREATED-BY = SPACES
              MOVE 'E417' TO WS-ERR-CODE
              MOVE 'CREATED BY IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-STATUS-CODE.
           IF INSC-STATUS-CODE = SPACES
              MOVE 'E123' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE INSC-STATUS-CODE
              WHEN 'XOL' OR 'GBP' OR 'WAR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E553' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2600-EXIT.
           EXIT.

       2700-VALIDATE-LIEN-FLAG.
           IF INSC-LIEN-FLAG NOT = 'Y' AND INSC-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO INSC-LIEN-FLAG
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-VESSEL-NAME.
           IF INSC-VESSEL-NAME = SPACES
              MOVE 'E767' TO WS-ERR-CODE
              MOVE 'VESSEL NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-BROKER-REF.
           IF INSC-BROKER-REF = SPACES
              MOVE 'E300' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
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
           DISPLAY 'INSUP2KN SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'INSUP2KN RECORDS READ    ' WS-READ-CNT
           DISPLAY 'INSUP2KN RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'INSUP2KN ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
