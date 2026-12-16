      * ==================================================================
      * PROGRAM  : ENDEX067
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM ENRICHES THE EMEA INLAND ENDORSEMENT FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1997.12.07  SJT   QN02825  ADD CURRENCY EDIT
      * 2009.06.12  AJS   QN90317  REMOVE OBSOLETE BRANCH
      * 2011.03.18  BGE   QN90258  TUNE CURSOR FETCH
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. ENDEX067.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2020-11-15.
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
           COPY ENDI010T.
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
       01  HV-ENDORSEMENT-NO           PIC X(12).
       01  HV-INLAND-REF               PIC X(12).
       01  HV-EXPIRY-DATE              PIC 9(8).
       01  HV-CREATED-TS               PIC X(26).
       01  HV-SETTLEMENT-DATE          PIC 9(8).
       01  HV-VOYAGE-REF               PIC X(16).
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT ENDORSEMENT_NO, INLAND_REF, EXPIRY_DATE, CREATED_TS
                FROM QNM.EMEA_INLAND_ENDORSEMENT
               WHERE STATUS_CODE = 'N'
               ORDER BY ENDORSEMENT_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP APPROVES THE EMEA INLAND ENDORSEMENT AFTER THE BROKER AMENDS THE SLIP
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'ENDEX067 OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-ENDORSEMENT-NO
           PERFORM 2200-VALIDATE-INLAND-REF
           PERFORM 2300-VALIDATE-EXPIRY-DATE
           PERFORM 2400-VALIDATE-CREATED-TS
           PERFORM 2500-VALIDATE-SETTLEMENT-DATE
           PERFORM 2600-VALIDATE-VOYAGE-REF
           PERFORM 2700-VALIDATE-APPROVED-FLAG
           PERFORM 2800-VALIDATE-CARGO-CLASS
           PERFORM 2900-VALIDATE-INSURED-NAME
           PERFORM 3000-VALIDATE-SUM-INSURED
           PERFORM 3100-VALIDATE-CANCELLED-FLAG
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE ENDI010T TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-ENDORSEMENT-NO.
           IF ENDI-ENDORSEMENT-NO = SPACES
              MOVE 'E819' TO WS-ERR-CODE
              MOVE 'ENDORSEMENT NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-INLAND-REF.
           IF ENDI-INLAND-REF = SPACES
              MOVE 'E172' TO WS-ERR-CODE
              MOVE 'INLAND REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-EXPIRY-DATE.
           MOVE ENDI-EXPIRY-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E120' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EXPIRY DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-CREATED-TS.
           IF ENDI-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO ENDI-CREATED-TS
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-SETTLEMENT-DATE.
           MOVE ENDI-SETTLEMENT-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E343' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN SETTLEMENT DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-VOYAGE-REF.
           IF ENDI-VOYAGE-REF = SPACES
              MOVE 'E610' TO WS-ERR-CODE
              MOVE 'VOYAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-APPROVED-FLAG.
           IF ENDI-APPROVED-FLAG NOT = 'Y' AND ENDI-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO ENDI-APPROVED-FLAG
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-CARGO-CLASS.
           IF ENDI-CARGO-CLASS = SPACES
              MOVE 'E319' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE ENDI-CARGO-CLASS
              WHEN 'XOL' OR 'EUR' OR 'GBP'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E664' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2800-EXIT.
           EXIT.

       2900-VALIDATE-INSURED-NAME.
           IF ENDI-INSURED-NAME = SPACES
              MOVE 'E185' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-SUM-INSURED.
           IF ENDI-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO ENDI-SUM-INSURED
           END-IF
           IF ENDI-SUM-INSURED < ZERO
              MOVE 'E943' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF ENDI-SUM-INSURED > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-CANCELLED-FLAG.
           IF ENDI-CANCELLED-FLAG NOT = 'Y' AND ENDI-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO ENDI-CANCELLED-FLAG
           END-IF
       3100-EXIT.
           EXIT.

       4000-SQL-UPDATE.
           EXEC SQL
              UPDATE QNM.EMEA_INLAND_ENDORSEMENT
                 SET EXPIRY_DATE = :HV-EXPIRY-DATE,
                     UPDATED_TS = CURRENT TIMESTAMP
               WHERE ENDORSEMENT_NO = :HV-ENDORSEMENT-NO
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
       4000-EXIT.
           EXIT.

       4010-COMPUTE-LOADING5.
      * APPLY TREATY SHARE TO GROSS
           COMPUTE WS-WORK-AMT ROUNDED =
               (ENDI-SUM-INSURED * WS-SHARE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E401' TO WS-ERR-CODE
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

       4020-COMPUTE-RESERVE7.
      * APPLY TREATY SHARE TO GROSS
           COMPUTE WS-WORK-AMT ROUNDED =
               (ENDI-SUM-INSURED * WS-RATE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E812' TO WS-ERR-CODE
                  PERFORM 8000-WRITE-ERROR
           END-COMPUTE
           EVALUATE TRUE
              WHEN WS-WORK-AMT > 1000
                 ADD 1 TO WS-REFER-CNT
                 MOVE 'R' TO WS-DECISION
              WHEN WS-WORK-AMT > ZERO
                 MOVE 'A' TO WS-DECISION
              WHEN OTHER
                 MOVE 'D' TO WS-DECISION
           END-EVALUATE
           ADD WS-WORK-AMT TO WS-TOTAL-AMT
       4020-EXIT.
           EXIT.

       4030-VALIDATE-CARGO-CLASS.
           IF ENDI-CARGO-CLASS = SPACES
              MOVE 'E291' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE ENDI-CARGO-CLASS
              WHEN 'XOL' OR 'NOR' OR 'TRN'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E242' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       4030-EXIT.
           EXIT.

       4040-SQL-SELECT.
           EXEC SQL
              SELECT ENDORSEMENT_NO, INLAND_REF, EXPIRY_DATE, CREATED_TS
                INTO :HV-ENDORSEMENT-NO, :HV-INLAND-REF, :HV-EXPIRY-DATE, :HV-CREATED-TS
                FROM QNM.EMEA_INLAND_ENDORSEMENT
               WHERE ENDORSEMENT_NO = :HV-ENDORSEMENT-NO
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
       4040-EXIT.
           EXIT.

       4050-VALIDATE-APPROVED-FLAG.
           IF ENDI-APPROVED-FLAG NOT = 'Y' AND ENDI-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO ENDI-APPROVED-FLAG
           END-IF
       4050-EXIT.
           EXIT.

       4060-SQL-SELECT.
           EXEC SQL
              SELECT ENDORSEMENT_NO, INLAND_REF, EXPIRY_DATE, CREATED_TS
                INTO :HV-ENDORSEMENT-NO, :HV-INLAND-REF, :HV-EXPIRY-DATE, :HV-CREATED-TS
                FROM QNM.EMEA_INLAND_ENDORSEMENT
               WHERE ENDORSEMENT_NO = :HV-ENDORSEMENT-NO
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
       4060-EXIT.
           EXIT.

       4070-VALIDATE-CARGO-CLASS.
           IF ENDI-CARGO-CLASS = SPACES
              MOVE 'E807' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE ENDI-CARGO-CLASS
              WHEN 'EUR' OR 'SRC' OR 'NOR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E915' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       4070-EXIT.
           EXIT.

       4080-COMPUTE-NET7.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (ENDI-SUM-INSURED * WS-SHARE-PCT) / 100
               ON SIZE ERROR
                  MOVE 'E266' TO WS-ERR-CODE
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
       4080-EXIT.
           EXIT.

       4090-SQL-INSERT.
           EXEC SQL
              INSERT INTO QNM.EMEA_INLAND_ENDORSEMENT (ENDORSEMENT_NO, INLAND_REF, EXPIRY_DATE, CREATED_TS)
              VALUES (:HV-ENDORSEMENT-NO, :HV-INLAND-REF, :HV-EXPIRY-DATE, :HV-CREATED-TS)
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
       4090-EXIT.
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
           DISPLAY 'ENDEX067 SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'ENDEX067 RECORDS READ    ' WS-READ-CNT
           DISPLAY 'ENDEX067 RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'ENDEX067 ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
