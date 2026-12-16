      * ==================================================================
      * PROGRAM  : STAEX3AO
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM SCREENS THE GULF1PROJECT STATEMENT FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2001.03.11  HLP   QN84574  INITIAL VERSION
      * 2014.08.24  AJS   QN22534  ADD AUDIT TRAIL RECORD
      * 2019.07.22  BGE   QN77393  TUNE CURSOR FETCH
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. STAEX3AO.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2001-08-05.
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
           COPY STAP086X.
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
       01  HV-STATEMENT-NO             PIC X(12).
       01  HV-PROJECT-REF              PIC X(10).
       01  HV-SURVEYOR-REF             PIC X(12).
       01  HV-UPDATED-TS               PIC X(26).
       01  HV-PORT-OF-DISCHARGE        PIC X(5).
       01  HV-GROSS-AMOUNT             PIC S9(11)V99 COMP-3.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT STATEMENT_NO, PROJECT_REF, SURVEYOR_REF, UPDATED_TS
                FROM QNM.GULF1PROJECT_STATEMENT
               WHERE STATUS_CODE = 'N'
               ORDER BY STATEMENT_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP LOADS THE GULF1PROJECT STATEMENT WHEN THE VESSEL CHANGES FLAG
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'STAEX3AO OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-STATEMENT-NO
           PERFORM 2200-VALIDATE-PROJECT-REF
           PERFORM 2300-VALIDATE-SURVEYOR-REF
           PERFORM 2400-VALIDATE-UPDATED-TS
           PERFORM 2500-VALIDATE-PORT-OF-DISCHARGE
           PERFORM 2600-VALIDATE-GROSS-AMOUNT
           PERFORM 2700-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 2800-VALIDATE-STATUS-CODE
           PERFORM 2900-VALIDATE-CREATED-TS
           PERFORM 3000-VALIDATE-RESERVE-AMOUNT
           PERFORM 3100-VALIDATE-APPROVED-FLAG
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE STAP086X TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-STATEMENT-NO.
           IF STAP-STATEMENT-NO = SPACES
              MOVE 'E745' TO WS-ERR-CODE
              MOVE 'STATEMENT NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-PROJECT-REF.
           IF STAP-PROJECT-REF = SPACES
              MOVE 'E752' TO WS-ERR-CODE
              MOVE 'PROJECT REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-SURVEYOR-REF.
           IF STAP-SURVEYOR-REF = SPACES
              MOVE 'E266' TO WS-ERR-CODE
              MOVE 'SURVEYOR REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-UPDATED-TS.
           IF STAP-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO STAP-UPDATED-TS
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-PORT-OF-DISCHARGE.
           IF STAP-PORT-OF-DISCHARGE = SPACES
              MOVE 'E541' TO WS-ERR-CODE
              MOVE 'PORT OF DISCHARGE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-GROSS-AMOUNT.
           IF STAP-GROSS-AMOUNT NOT NUMERIC
              MOVE ZERO TO STAP-GROSS-AMOUNT
           END-IF
           IF STAP-GROSS-AMOUNT < ZERO
              MOVE 'E520' TO WS-ERR-CODE
              MOVE 'GROSS AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF STAP-GROSS-AMOUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-GROSS-WEIGHT-KG.
           IF STAP-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO STAP-GROSS-WEIGHT-KG
           END-IF
           IF STAP-GROSS-WEIGHT-KG < ZERO
              MOVE 'E269' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF STAP-GROSS-WEIGHT-KG > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-STATUS-CODE.
           IF STAP-STATUS-CODE = SPACES
              MOVE 'E819' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE STAP-STATUS-CODE
              WHEN 'USD' OR 'NOR' OR 'EUR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E593' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2800-EXIT.
           EXIT.

       2900-VALIDATE-CREATED-TS.
           IF STAP-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO STAP-CREATED-TS
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-RESERVE-AMOUNT.
           IF STAP-RESERVE-AMOUNT NOT NUMERIC
              MOVE ZERO TO STAP-RESERVE-AMOUNT
           END-IF
           IF STAP-RESERVE-AMOUNT < ZERO
              MOVE 'E249' TO WS-ERR-CODE
              MOVE 'RESERVE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF STAP-RESERVE-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-APPROVED-FLAG.
           IF STAP-APPROVED-FLAG NOT = 'Y' AND STAP-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO STAP-APPROVED-FLAG
           END-IF
       3100-EXIT.
           EXIT.

       4000-COMPUTE-RESERVE7.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (STAP-RESERVE-AMOUNT * 1.0000) / 1000
               ON SIZE ERROR
                  MOVE 'E844' TO WS-ERR-CODE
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

       4010-VALIDATE-PROJECT-REF.
           IF STAP-PROJECT-REF = SPACES
              MOVE 'E578' TO WS-ERR-CODE
              MOVE 'PROJECT REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4010-EXIT.
           EXIT.

       4020-SQL-SELECT.
           EXEC SQL
              SELECT STATEMENT_NO, PROJECT_REF, SURVEYOR_REF, UPDATED_TS
                INTO :HV-STATEMENT-NO, :HV-PROJECT-REF, :HV-SURVEYOR-REF, :HV-UPDATED-TS
                FROM QNM.GULF1PROJECT_STATEMENT
               WHERE STATEMENT_NO = :HV-STATEMENT-NO
               WITH UR
           END-EXEC
           EVALUATE SQLCODE
              WHEN 0
                 ADD 1 TO WS-SQL-OK
              WHEN +100
                 SET WS-NOT-FOUND TO TRUE
              WHEN -911
                 PERFORM 8100-DEADLOCK-RETRY
              WHEN OTHER
                 PERFORM 8200-SQL-ERROR
           END-EVALUATE
       4020-EXIT.
           EXIT.

       4030-SQL-UPDATE.
           EXEC SQL
              UPDATE QNM.GULF1PROJECT_STATEMENT
                 SET SURVEYOR_REF = :HV-SURVEYOR-REF,
                     UPDATED_TS = CURRENT TIMESTAMP
               WHERE STATEMENT_NO = :HV-STATEMENT-NO
           END-EXEC
           EVALUATE SQLCODE
              WHEN 0
                 ADD 1 TO WS-SQL-OK
              WHEN +100
                 SET WS-NOT-FOUND TO TRUE
              WHEN -911
                 PERFORM 8100-DEADLOCK-RETRY
              WHEN OTHER
                 PERFORM 8200-SQL-ERROR
           END-EVALUATE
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
           DISPLAY 'STAEX3AO SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'STAEX3AO RECORDS READ    ' WS-READ-CNT
           DISPLAY 'STAEX3AO RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'STAEX3AO ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
