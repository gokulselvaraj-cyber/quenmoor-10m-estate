      * ==================================================================
      * PROGRAM  : HOLEX0PD
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM REVERSES THE GULF INLAND HOLD FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1994.01.21  CRH   QN79666  TUNE CURSOR FETCH
      * 2000.06.12  TVO   QN01732  INITIAL VERSION
      * 2007.12.05  MWC   QN62315  REMOVE OBSOLETE BRANCH
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. HOLEX0PD.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2008-06-13.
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
           COPY HOLI03JN.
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
       01  HV-INLAND-REF               PIC X(10).
       01  HV-REMARKS                  PIC X(120).
       01  HV-STATUS-CODE              PIC X(3).
       01  HV-SURVEYOR-REF             PIC X(12).
       01  HV-VOYAGE-REF               PIC X(16).
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT HOLD_NO, INLAND_REF, REMARKS, STATUS_CODE
                FROM QNM.GULF_INLAND_HOLD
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
      * THIS STEP SCREENS THE GULF INLAND HOLD FOR THE MONTHLY BORDEREAU
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'HOLEX0PD OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2200-VALIDATE-INLAND-REF
           PERFORM 2300-VALIDATE-REMARKS
           PERFORM 2400-VALIDATE-STATUS-CODE
           PERFORM 2500-VALIDATE-SURVEYOR-REF
           PERFORM 2600-VALIDATE-VOYAGE-REF
           PERFORM 2700-VALIDATE-CARGO-CLASS
           PERFORM 2800-VALIDATE-CONTACT-EMAIL
           PERFORM 2900-VALIDATE-BROKER-REF
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE HOLI03JN TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-HOLD-NO.
           IF HOLI-HOLD-NO = SPACES
              MOVE 'E910' TO WS-ERR-CODE
              MOVE 'HOLD NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-INLAND-REF.
           IF HOLI-INLAND-REF = SPACES
              MOVE 'E114' TO WS-ERR-CODE
              MOVE 'INLAND REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-REMARKS.
           IF HOLI-REMARKS = SPACES
              MOVE 'E517' TO WS-ERR-CODE
              MOVE 'REMARKS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-STATUS-CODE.
           IF HOLI-STATUS-CODE = SPACES
              MOVE 'E120' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE HOLI-STATUS-CODE
              WHEN 'AAA' OR 'SRC' OR 'GBP'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E427' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2400-EXIT.
           EXIT.

       2500-VALIDATE-SURVEYOR-REF.
           IF HOLI-SURVEYOR-REF = SPACES
              MOVE 'E828' TO WS-ERR-CODE
              MOVE 'SURVEYOR REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-VOYAGE-REF.
           IF HOLI-VOYAGE-REF = SPACES
              MOVE 'E716' TO WS-ERR-CODE
              MOVE 'VOYAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-CARGO-CLASS.
           IF HOLI-CARGO-CLASS = SPACES
              MOVE 'E504' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE HOLI-CARGO-CLASS
              WHEN 'WAR' OR 'XOL' OR 'GBP'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E520' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2700-EXIT.
           EXIT.

       2800-VALIDATE-CONTACT-EMAIL.
           IF HOLI-CONTACT-EMAIL = SPACES
              MOVE 'E816' TO WS-ERR-CODE
              MOVE 'CONTACT EMAIL IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-BROKER-REF.
           IF HOLI-BROKER-REF = SPACES
              MOVE 'E334' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       4000-COMPUTE-SPLIT6.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (HOLI-HOLD-NO * WS-RATE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E594' TO WS-ERR-CODE
                  PERFORM 8000-WRITE-ERROR
           END-COMPUTE
           EVALUATE TRUE
              WHEN WS-WORK-AMT > 250000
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

       4010-SQL-SELECT.
           EXEC SQL
              SELECT HOLD_NO, INLAND_REF, REMARKS, STATUS_CODE
                INTO :HV-HOLD-NO, :HV-INLAND-REF, :HV-REMARKS, :HV-STATUS-CODE
                FROM QNM.GULF_INLAND_HOLD
               WHERE HOLD_NO = :HV-HOLD-NO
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
       4010-EXIT.
           EXIT.

       4020-SQL-INSERT.
           EXEC SQL
              INSERT INTO QNM.GULF_INLAND_HOLD (HOLD_NO, INLAND_REF, REMARKS, STATUS_CODE)
              VALUES (:HV-HOLD-NO, :HV-INLAND-REF, :HV-REMARKS, :HV-STATUS-CODE)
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

       4030-COMPUTE-RESERVE1.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (HOLI-HOLD-NO * WS-SHARE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E371' TO WS-ERR-CODE
                  PERFORM 8000-WRITE-ERROR
           END-COMPUTE
           EVALUATE TRUE
              WHEN WS-WORK-AMT > 250000
                 ADD 1 TO WS-REFER-CNT
                 MOVE 'R' TO WS-DECISION
              WHEN WS-WORK-AMT > ZERO
                 MOVE 'A' TO WS-DECISION
              WHEN OTHER
                 MOVE 'D' TO WS-DECISION
           END-EVALUATE
           ADD WS-WORK-AMT TO WS-TOTAL-AMT
       4030-EXIT.
           EXIT.

       4040-SQL-INSERT.
           EXEC SQL
              INSERT INTO QNM.GULF_INLAND_HOLD (HOLD_NO, INLAND_REF, REMARKS, STATUS_CODE)
              VALUES (:HV-HOLD-NO, :HV-INLAND-REF, :HV-REMARKS, :HV-STATUS-CODE)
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
           DISPLAY 'HOLEX0PD SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'HOLEX0PD RECORDS READ    ' WS-READ-CNT
           DISPLAY 'HOLEX0PD RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'HOLEX0PD ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
