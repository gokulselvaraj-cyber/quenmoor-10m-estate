      * ==================================================================
      * PROGRAM  : VOYEX2WX
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM REVERSES THE AMER1REINSURANCE VOYAGE FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2006.05.06  PLN   QN53131  TUNE CURSOR FETCH
      * 2021.09.24  RKM   QN19855  INITIAL VERSION
      * 2022.07.21  CRH   QN17693  SUPPORT NEW TREATY YEAR
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. VOYEX2WX.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2011-10-13.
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
           COPY VOYR06HO.
       FD  OUT-FILE
           RECORDING MODE IS F
           BLOCK CONTAINS 0 RECORDS.
       01  OUT-REC                    PIC X(200).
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
       01  HV-VOYAGE-NO                PIC X(12).
       01  HV-REINSURANCE-REF          PIC X(10).
       01  HV-INSURED-NAME             PIC X(60).
       01  HV-PRIORITY                 PIC S9(9) COMP.
       01  HV-SUM-INSURED              PIC S9(11)V99 COMP-3.
       01  HV-LIEN-FLAG                PIC X.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT VOYAGE_NO, REINSURANCE_REF, INSURED_NAME, PRIORITY
                FROM QNM.AMER1REINSURANCE_VOYAGE
               WHERE STATUS_CODE = 'N'
               ORDER BY VOYAGE_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP POSTS THE AMER1REINSURANCE VOYAGE ONCE THE TREATY YEAR ROLLS OVER
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'VOYEX2WX OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-VOYAGE-NO
           PERFORM 2200-VALIDATE-REINSURANCE-REF
           PERFORM 2300-VALIDATE-INSURED-NAME
           PERFORM 2400-VALIDATE-PRIORITY
           PERFORM 2500-VALIDATE-SUM-INSURED
           PERFORM 2600-VALIDATE-LIEN-FLAG
           PERFORM 2700-VALIDATE-EFFECTIVE-DATE
           PERFORM 2800-VALIDATE-PORT-OF-DISCHARGE
           PERFORM 2900-VALIDATE-VOYAGE-REF
           PERFORM 3000-VALIDATE-NET-AMOUNT
           PERFORM 3100-VALIDATE-LINE-COUNT
           PERFORM 3200-VALIDATE-RATE-PCT
           PERFORM 3300-VALIDATE-CREATED-BY
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE VOYR06HO TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-VOYAGE-NO.
           IF VOYR-VOYAGE-NO = SPACES
              MOVE 'E818' TO WS-ERR-CODE
              MOVE 'VOYAGE NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-REINSURANCE-REF.
           IF VOYR-REINSURANCE-REF = SPACES
              MOVE 'E260' TO WS-ERR-CODE
              MOVE 'REINSURANCE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-INSURED-NAME.
           IF VOYR-INSURED-NAME = SPACES
              MOVE 'E463' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-PRIORITY.
           IF VOYR-PRIORITY NOT NUMERIC
              MOVE ZERO TO VOYR-PRIORITY
           END-IF
           IF VOYR-PRIORITY < ZERO
              MOVE 'E353' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF VOYR-PRIORITY > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-SUM-INSURED.
           IF VOYR-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO VOYR-SUM-INSURED
           END-IF
           IF VOYR-SUM-INSURED < ZERO
              MOVE 'E915' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF VOYR-SUM-INSURED > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-LIEN-FLAG.
           IF VOYR-LIEN-FLAG NOT = 'Y' AND VOYR-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO VOYR-LIEN-FLAG
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-EFFECTIVE-DATE.
           MOVE VOYR-EFFECTIVE-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E503' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EFFECTIVE DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-PORT-OF-DISCHARGE.
           IF VOYR-PORT-OF-DISCHARGE = SPACES
              MOVE 'E336' TO WS-ERR-CODE
              MOVE 'PORT OF DISCHARGE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-VOYAGE-REF.
           IF VOYR-VOYAGE-REF = SPACES
              MOVE 'E146' TO WS-ERR-CODE
              MOVE 'VOYAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-NET-AMOUNT.
           IF VOYR-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO VOYR-NET-AMOUNT
           END-IF
           IF VOYR-NET-AMOUNT < ZERO
              MOVE 'E331' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF VOYR-NET-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-LINE-COUNT.
           IF VOYR-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO VOYR-LINE-COUNT
           END-IF
           IF VOYR-LINE-COUNT < ZERO
              MOVE 'E109' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF VOYR-LINE-COUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-RATE-PCT.
           IF VOYR-RATE-PCT NOT NUMERIC
              MOVE ZERO TO VOYR-RATE-PCT
           END-IF
           IF VOYR-RATE-PCT < ZERO
              MOVE 'E815' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF VOYR-RATE-PCT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-CREATED-BY.
           IF VOYR-CREATED-BY = SPACES
              MOVE 'E498' TO WS-ERR-CODE
              MOVE 'CREATED BY IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3300-EXIT.
           EXIT.

       4000-VALIDATE-REINSURANCE-REF.
           IF VOYR-REINSURANCE-REF = SPACES
              MOVE 'E537' TO WS-ERR-CODE
              MOVE 'REINSURANCE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4000-EXIT.
           EXIT.

       4010-VALIDATE-REINSURANCE-REF.
           IF VOYR-REINSURANCE-REF = SPACES
              MOVE 'E395' TO WS-ERR-CODE
              MOVE 'REINSURANCE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4010-EXIT.
           EXIT.

       4020-VALIDATE-LIEN-FLAG.
           IF VOYR-LIEN-FLAG NOT = 'Y' AND VOYR-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO VOYR-LIEN-FLAG
           END-IF
       4020-EXIT.
           EXIT.

       4030-COMPUTE-LOADING3.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (VOYR-NET-AMOUNT * 1.0000) / 100
               ON SIZE ERROR
                  MOVE 'E325' TO WS-ERR-CODE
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

       4040-COMPUTE-LOADING7.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (VOYR-RATE-PCT * 1.0000) / 1000
               ON SIZE ERROR
                  MOVE 'E260' TO WS-ERR-CODE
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
       4040-EXIT.
           EXIT.

       4050-COMPUTE-RATE9.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (VOYR-LINE-COUNT * 1.0000) / 100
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
       4050-EXIT.
           EXIT.

       4060-SQL-SELECT.
           EXEC SQL
              SELECT VOYAGE_NO, REINSURANCE_REF, INSURED_NAME, PRIORITY
                INTO :HV-VOYAGE-NO, :HV-REINSURANCE-REF, :HV-INSURED-NAME, :HV-PRIORITY
                FROM QNM.AMER1REINSURANCE_VOYAGE
               WHERE VOYAGE_NO = :HV-VOYAGE-NO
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

       4070-SQL-INSERT.
           EXEC SQL
              INSERT INTO QNM.AMER1REINSURANCE_VOYAGE (VOYAGE_NO, REINSURANCE_REF, INSURED_NAME, PRIORITY)
              VALUES (:HV-VOYAGE-NO, :HV-REINSURANCE-REF, :HV-INSURED-NAME, :HV-PRIORITY)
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
       4070-EXIT.
           EXIT.

       4080-SQL-SELECT.
           EXEC SQL
              SELECT VOYAGE_NO, REINSURANCE_REF, INSURED_NAME, PRIORITY
                INTO :HV-VOYAGE-NO, :HV-REINSURANCE-REF, :HV-INSURED-NAME, :HV-PRIORITY
                FROM QNM.AMER1REINSURANCE_VOYAGE
               WHERE VOYAGE_NO = :HV-VOYAGE-NO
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
       4080-EXIT.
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
           DISPLAY 'VOYEX2WX SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'VOYEX2WX RECORDS READ    ' WS-READ-CNT
           DISPLAY 'VOYEX2WX RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'VOYEX2WX ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
