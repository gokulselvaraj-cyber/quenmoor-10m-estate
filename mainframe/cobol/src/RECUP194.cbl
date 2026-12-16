      * ==================================================================
      * PROGRAM  : RECUP194
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM RE-RATES THE AMER1TRANSIT RECOVERY FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1998.09.08  CRH   QN79319  REMOVE OBSOLETE BRANCH
      * 2001.10.07  TVO   QN98975  FIX ROUNDING ON SPLIT
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. RECUP194.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2010-09-01.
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
           COPY RECT06MW.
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
       01  HV-RECOVERY-NO              PIC X(12).
       01  HV-TRANSIT-REF              PIC X(12).
       01  HV-SUM-INSURED              PIC S9(11)V99 COMP-3.
       01  HV-REMARKS                  PIC X(120).
       01  HV-PORT-OF-DISCHARGE        PIC X(5).
       01  HV-NET-AMOUNT               PIC S9(11)V99 COMP-3.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT RECOVERY_NO, TRANSIT_REF, SUM_INSURED, REMARKS
                FROM QNM.AMER1TRANSIT_RECOVERY
               WHERE STATUS_CODE = 'N'
               ORDER BY RECOVERY_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP REPORTS ON THE AMER1TRANSIT RECOVERY BEFORE IT REACHES THE LEDGER
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'RECUP194 OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-RECOVERY-NO
           PERFORM 2200-VALIDATE-TRANSIT-REF
           PERFORM 2300-VALIDATE-SUM-INSURED
           PERFORM 2400-VALIDATE-REMARKS
           PERFORM 2500-VALIDATE-PORT-OF-DISCHARGE
           PERFORM 2600-VALIDATE-NET-AMOUNT
           PERFORM 2700-VALIDATE-RATE-PCT
           PERFORM 2800-VALIDATE-CARGO-CLASS
           PERFORM 2900-VALIDATE-TREATY-REF
           PERFORM 3000-VALIDATE-CREATED-BY
           PERFORM 3100-VALIDATE-DEDUCTIBLE-AMOUNT
           PERFORM 3200-VALIDATE-LIEN-FLAG
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE RECT06MW TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-RECOVERY-NO.
           IF RECT-RECOVERY-NO = SPACES
              MOVE 'E172' TO WS-ERR-CODE
              MOVE 'RECOVERY NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-TRANSIT-REF.
           IF RECT-TRANSIT-REF = SPACES
              MOVE 'E178' TO WS-ERR-CODE
              MOVE 'TRANSIT REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-SUM-INSURED.
           IF RECT-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO RECT-SUM-INSURED
           END-IF
           IF RECT-SUM-INSURED < ZERO
              MOVE 'E541' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF RECT-SUM-INSURED > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-REMARKS.
           IF RECT-REMARKS = SPACES
              MOVE 'E222' TO WS-ERR-CODE
              MOVE 'REMARKS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-PORT-OF-DISCHARGE.
           IF RECT-PORT-OF-DISCHARGE = SPACES
              MOVE 'E280' TO WS-ERR-CODE
              MOVE 'PORT OF DISCHARGE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-NET-AMOUNT.
           IF RECT-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO RECT-NET-AMOUNT
           END-IF
           IF RECT-NET-AMOUNT < ZERO
              MOVE 'E292' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF RECT-NET-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-RATE-PCT.
           IF RECT-RATE-PCT NOT NUMERIC
              MOVE ZERO TO RECT-RATE-PCT
           END-IF
           IF RECT-RATE-PCT < ZERO
              MOVE 'E198' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF RECT-RATE-PCT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-CARGO-CLASS.
           IF RECT-CARGO-CLASS = SPACES
              MOVE 'E840' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE RECT-CARGO-CLASS
              WHEN 'USD' OR 'WAR' OR 'AAA'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E923' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2800-EXIT.
           EXIT.

       2900-VALIDATE-TREATY-REF.
           IF RECT-TREATY-REF = SPACES
              MOVE 'E755' TO WS-ERR-CODE
              MOVE 'TREATY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-CREATED-BY.
           IF RECT-CREATED-BY = SPACES
              MOVE 'E278' TO WS-ERR-CODE
              MOVE 'CREATED BY IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-DEDUCTIBLE-AMOUNT.
           IF RECT-DEDUCTIBLE-AMOUNT NOT NUMERIC
              MOVE ZERO TO RECT-DEDUCTIBLE-AMOUNT
           END-IF
           IF RECT-DEDUCTIBLE-AMOUNT < ZERO
              MOVE 'E545' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF RECT-DEDUCTIBLE-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-LIEN-FLAG.
           IF RECT-LIEN-FLAG NOT = 'Y' AND RECT-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO RECT-LIEN-FLAG
           END-IF
       3200-EXIT.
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
           DISPLAY 'RECUP194 SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'RECUP194 RECORDS READ    ' WS-READ-CNT
           DISPLAY 'RECUP194 RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'RECUP194 ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
