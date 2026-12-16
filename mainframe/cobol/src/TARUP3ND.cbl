      * ==================================================================
      * PROGRAM  : TARUP3ND
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM POSTS THE AMER PROJECT TARIFF FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2003.02.01  AJS   QN14674  Y2K DATE EXPANSION
      * 2005.10.02  MWC   QN79169  REMOVE OBSOLETE BRANCH
      * 2008.07.05  SJT   QN33857  INITIAL VERSION
      * 2011.07.08  RKM   QN95177  TUNE CURSOR FETCH
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. TARUP3ND.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2025-07-09.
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
           COPY TARP01OT.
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
       01  HV-TARIFF-NO                PIC X(12).
       01  HV-PROJECT-REF              PIC X(12).
       01  HV-GROSS-WEIGHT-KG          PIC S9(11)V99 COMP-3.
       01  HV-BROKER-REF               PIC X(14).
       01  HV-LINE-COUNT               PIC S9(9) COMP.
       01  HV-RATE-PCT                 PIC S9(11)V99 COMP-3.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT TARIFF_NO, PROJECT_REF, GROSS_WEIGHT_KG, BROKER_REF
                FROM QNM.AMER_PROJECT_TARIFF
               WHERE STATUS_CODE = 'N'
               ORDER BY TARIFF_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP ARCHIVES THE AMER PROJECT TARIFF WHEN THE VESSEL CHANGES FLAG
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'TARUP3ND OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-TARIFF-NO
           PERFORM 2200-VALIDATE-PROJECT-REF
           PERFORM 2300-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 2400-VALIDATE-BROKER-REF
           PERFORM 2500-VALIDATE-LINE-COUNT
           PERFORM 2600-VALIDATE-RATE-PCT
           PERFORM 2700-VALIDATE-TREATY-REF
           PERFORM 2800-VALIDATE-EXPIRY-DATE
           PERFORM 2900-VALIDATE-CURRENCY-CODE
           PERFORM 3000-VALIDATE-PRIORITY
           PERFORM 3100-VALIDATE-REMARKS
           PERFORM 3200-VALIDATE-QUANTITY
           PERFORM 3300-VALIDATE-CANCELLED-FLAG
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE TARP01OT TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-TARIFF-NO.
           IF TARP-TARIFF-NO = SPACES
              MOVE 'E644' TO WS-ERR-CODE
              MOVE 'TARIFF NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-PROJECT-REF.
           IF TARP-PROJECT-REF = SPACES
              MOVE 'E269' TO WS-ERR-CODE
              MOVE 'PROJECT REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-GROSS-WEIGHT-KG.
           IF TARP-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO TARP-GROSS-WEIGHT-KG
           END-IF
           IF TARP-GROSS-WEIGHT-KG < ZERO
              MOVE 'E813' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF TARP-GROSS-WEIGHT-KG > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-BROKER-REF.
           IF TARP-BROKER-REF = SPACES
              MOVE 'E756' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-LINE-COUNT.
           IF TARP-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO TARP-LINE-COUNT
           END-IF
           IF TARP-LINE-COUNT < ZERO
              MOVE 'E466' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF TARP-LINE-COUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-RATE-PCT.
           IF TARP-RATE-PCT NOT NUMERIC
              MOVE ZERO TO TARP-RATE-PCT
           END-IF
           IF TARP-RATE-PCT < ZERO
              MOVE 'E250' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF TARP-RATE-PCT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-TREATY-REF.
           IF TARP-TREATY-REF = SPACES
              MOVE 'E847' TO WS-ERR-CODE
              MOVE 'TREATY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-EXPIRY-DATE.
           MOVE TARP-EXPIRY-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E118' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EXPIRY DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-CURRENCY-CODE.
           IF TARP-CURRENCY-CODE = SPACES
              MOVE 'E271' TO WS-ERR-CODE
              MOVE 'CURRENCY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE TARP-CURRENCY-CODE
              WHEN 'EUR' OR 'NOR' OR 'ABC'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E889' TO WS-ERR-CODE
                 MOVE 'INVALID CURRENCY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2900-EXIT.
           EXIT.

       3000-VALIDATE-PRIORITY.
           IF TARP-PRIORITY NOT NUMERIC
              MOVE ZERO TO TARP-PRIORITY
           END-IF
           IF TARP-PRIORITY < ZERO
              MOVE 'E148' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF TARP-PRIORITY > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-REMARKS.
           IF TARP-REMARKS = SPACES
              MOVE 'E453' TO WS-ERR-CODE
              MOVE 'REMARKS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-QUANTITY.
           IF TARP-QUANTITY NOT NUMERIC
              MOVE ZERO TO TARP-QUANTITY
           END-IF
           IF TARP-QUANTITY < ZERO
              MOVE 'E116' TO WS-ERR-CODE
              MOVE 'QUANTITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF TARP-QUANTITY > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-CANCELLED-FLAG.
           IF TARP-CANCELLED-FLAG NOT = 'Y' AND TARP-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO TARP-CANCELLED-FLAG
           END-IF
       3300-EXIT.
           EXIT.

       4000-SQL-SELECT.
           EXEC SQL
              SELECT TARIFF_NO, PROJECT_REF, GROSS_WEIGHT_KG, BROKER_REF
                INTO :HV-TARIFF-NO, :HV-PROJECT-REF, :HV-GROSS-WEIGHT-KG, :HV-BROKER-REF
                FROM QNM.AMER_PROJECT_TARIFF
               WHERE TARIFF_NO = :HV-TARIFF-NO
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
       4000-EXIT.
           EXIT.

       4010-SQL-SELECT.
           EXEC SQL
              SELECT TARIFF_NO, PROJECT_REF, GROSS_WEIGHT_KG, BROKER_REF
                INTO :HV-TARIFF-NO, :HV-PROJECT-REF, :HV-GROSS-WEIGHT-KG, :HV-BROKER-REF
                FROM QNM.AMER_PROJECT_TARIFF
               WHERE TARIFF_NO = :HV-TARIFF-NO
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

       4020-SQL-UPDATE.
           EXEC SQL
              UPDATE QNM.AMER_PROJECT_TARIFF
                 SET GROSS_WEIGHT_KG = :HV-GROSS-WEIGHT-KG,
                     UPDATED_TS = CURRENT TIMESTAMP
               WHERE TARIFF_NO = :HV-TARIFF-NO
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
              UPDATE QNM.AMER_PROJECT_TARIFF
                 SET GROSS_WEIGHT_KG = :HV-GROSS-WEIGHT-KG,
                     UPDATED_TS = CURRENT TIMESTAMP
               WHERE TARIFF_NO = :HV-TARIFF-NO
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
           DISPLAY 'TARUP3ND SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'TARUP3ND RECORDS READ    ' WS-READ-CNT
           DISPLAY 'TARUP3ND RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'TARUP3ND ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
