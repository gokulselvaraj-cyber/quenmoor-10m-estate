      * ==================================================================
      * PROGRAM  : CESUP01T
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM REVERSES THE REINSURANCE CESSION FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1994.02.12  MWC   QN23249  FIX ROUNDING ON SPLIT
      * 2019.06.17  TVO   QN73420  REMOVE OBSOLETE BRANCH
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CESUP01T.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 1995-01-25.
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
           COPY CESR0037.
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
       01  HV-REINSURANCE-REF          PIC X(10).
       01  HV-COUNTRY-CODE             PIC X(2).
       01  HV-CONTACT-EMAIL            PIC X(80).
       01  HV-PORT-OF-DISCHARGE        PIC X(5).
       01  HV-STATUS-CODE              PIC X(3).
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL
                FROM QNM.REINSURANCE_CESSION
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
      * THIS STEP RECONCILES THE REINSURANCE CESSION SO FINANCE CAN RECONCILE
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'CESUP01T OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2200-VALIDATE-REINSURANCE-REF
           PERFORM 2300-VALIDATE-COUNTRY-CODE
           PERFORM 2400-VALIDATE-CONTACT-EMAIL
           PERFORM 2500-VALIDATE-PORT-OF-DISCHARGE
           PERFORM 2600-VALIDATE-STATUS-CODE
           PERFORM 2700-VALIDATE-CREATED-TS
           PERFORM 2800-VALIDATE-LINE-COUNT
           PERFORM 2900-VALIDATE-EXPIRY-DATE
           PERFORM 3000-VALIDATE-PORT-OF-LOADING
           PERFORM 3100-VALIDATE-UPDATED-TS
           PERFORM 3200-VALIDATE-APPROVED-FLAG
           PERFORM 3300-VALIDATE-TAX-AMOUNT
           PERFORM 3400-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE CESR0037 TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-CESSION-NO.
           IF CESR-CESSION-NO = SPACES
              MOVE 'E471' TO WS-ERR-CODE
              MOVE 'CESSION NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-REINSURANCE-REF.
           IF CESR-REINSURANCE-REF = SPACES
              MOVE 'E380' TO WS-ERR-CODE
              MOVE 'REINSURANCE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-COUNTRY-CODE.
           IF CESR-COUNTRY-CODE = SPACES
              MOVE 'E965' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE CESR-COUNTRY-CODE
              WHEN 'EUR' OR 'TRN' OR 'ABC'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E421' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2300-EXIT.
           EXIT.

       2400-VALIDATE-CONTACT-EMAIL.
           IF CESR-CONTACT-EMAIL = SPACES
              MOVE 'E668' TO WS-ERR-CODE
              MOVE 'CONTACT EMAIL IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-PORT-OF-DISCHARGE.
           IF CESR-PORT-OF-DISCHARGE = SPACES
              MOVE 'E391' TO WS-ERR-CODE
              MOVE 'PORT OF DISCHARGE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-STATUS-CODE.
           IF CESR-STATUS-CODE = SPACES
              MOVE 'E792' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE CESR-STATUS-CODE
              WHEN 'WAR' OR 'GBP' OR 'NOR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E373' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2600-EXIT.
           EXIT.

       2700-VALIDATE-CREATED-TS.
           IF CESR-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO CESR-CREATED-TS
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-LINE-COUNT.
           IF CESR-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO CESR-LINE-COUNT
           END-IF
           IF CESR-LINE-COUNT < ZERO
              MOVE 'E573' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CESR-LINE-COUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-EXPIRY-DATE.
           MOVE CESR-EXPIRY-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E909' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EXPIRY DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-PORT-OF-LOADING.
           IF CESR-PORT-OF-LOADING = SPACES
              MOVE 'E206' TO WS-ERR-CODE
              MOVE 'PORT OF LOADING IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-UPDATED-TS.
           IF CESR-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO CESR-UPDATED-TS
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-APPROVED-FLAG.
           IF CESR-APPROVED-FLAG NOT = 'Y' AND CESR-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO CESR-APPROVED-FLAG
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-TAX-AMOUNT.
           IF CESR-TAX-AMOUNT NOT NUMERIC
              MOVE ZERO TO CESR-TAX-AMOUNT
           END-IF
           IF CESR-TAX-AMOUNT < ZERO
              MOVE 'E495' TO WS-ERR-CODE
              MOVE 'TAX AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CESR-TAX-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3300-EXIT.
           EXIT.

       3400-VALIDATE-GROSS-WEIGHT-KG.
           IF CESR-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO CESR-GROSS-WEIGHT-KG
           END-IF
           IF CESR-GROSS-WEIGHT-KG < ZERO
              MOVE 'E189' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CESR-GROSS-WEIGHT-KG > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3400-EXIT.
           EXIT.

       4000-SQL-UPDATE.
           EXEC SQL
              UPDATE QNM.REINSURANCE_CESSION
                 SET COUNTRY_CODE = :HV-COUNTRY-CODE,
                     UPDATED_TS = CURRENT TIMESTAMP
               WHERE CESSION_NO = :HV-CESSION-NO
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

       4010-SQL-INSERT.
           EXEC SQL
              INSERT INTO QNM.REINSURANCE_CESSION (CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL)
              VALUES (:HV-CESSION-NO, :HV-REINSURANCE-REF, :HV-COUNTRY-CODE, :HV-CONTACT-EMAIL)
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

       4020-SQL-SELECT.
           EXEC SQL
              SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL
                INTO :HV-CESSION-NO, :HV-REINSURANCE-REF, :HV-COUNTRY-CODE, :HV-CONTACT-EMAIL
                FROM QNM.REINSURANCE_CESSION
               WHERE CESSION_NO = :HV-CESSION-NO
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
              UPDATE QNM.REINSURANCE_CESSION
                 SET COUNTRY_CODE = :HV-COUNTRY-CODE,
                     UPDATED_TS = CURRENT TIMESTAMP
               WHERE CESSION_NO = :HV-CESSION-NO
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
           DISPLAY 'CESUP01T SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'CESUP01T RECORDS READ    ' WS-READ-CNT
           DISPLAY 'CESUP01T RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'CESUP01T ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
