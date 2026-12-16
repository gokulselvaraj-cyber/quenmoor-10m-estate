      * ==================================================================
      * PROGRAM  : SHIUP0I2
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM EXTRACTS THE NORDIC PROJECT SHIPMENT FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2017.06.01  TVO   QN61071  REMOVE OBSOLETE BRANCH
      * 2017.09.23  DNA   QN07972  Y2K DATE EXPANSION
      * 2018.02.07  SJT   QN40462  FIX ROUNDING ON SPLIT
      * 2018.10.15  PLN   QN76118  FIX ROUNDING ON SPLIT
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. SHIUP0I2.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2000-01-21.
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
           COPY SHIP02JY.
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
       01  HV-SHIPMENT-NO              PIC X(12).
       01  HV-PROJECT-REF              PIC X(16).
       01  HV-PORT-OF-LOADING          PIC X(5).
       01  HV-LINE-COUNT               PIC S9(9) COMP.
       01  HV-CREATED-BY               PIC X(12).
       01  HV-CONTACT-EMAIL            PIC X(80).
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT SHIPMENT_NO, PROJECT_REF, PORT_OF_LOADING, LINE_COUNT
                FROM QNM.NORDIC_PROJECT_SHIPMENT
               WHERE STATUS_CODE = 'N'
               ORDER BY SHIPMENT_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP ENRICHES THE NORDIC PROJECT SHIPMENT AFTER THE BROKER AMENDS THE SLIP
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'SHIUP0I2 OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-SHIPMENT-NO
           PERFORM 2200-VALIDATE-PROJECT-REF
           PERFORM 2300-VALIDATE-PORT-OF-LOADING
           PERFORM 2400-VALIDATE-LINE-COUNT
           PERFORM 2500-VALIDATE-CREATED-BY
           PERFORM 2600-VALIDATE-CONTACT-EMAIL
           PERFORM 2700-VALIDATE-TREATY-REF
           PERFORM 2800-VALIDATE-CREATED-TS
           PERFORM 2900-VALIDATE-QUANTITY
           PERFORM 3000-VALIDATE-DEDUCTIBLE-AMOUNT
           PERFORM 3100-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE SHIP02JY TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-SHIPMENT-NO.
           IF SHIP-SHIPMENT-NO = SPACES
              MOVE 'E898' TO WS-ERR-CODE
              MOVE 'SHIPMENT NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-PROJECT-REF.
           IF SHIP-PROJECT-REF = SPACES
              MOVE 'E254' TO WS-ERR-CODE
              MOVE 'PROJECT REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-PORT-OF-LOADING.
           IF SHIP-PORT-OF-LOADING = SPACES
              MOVE 'E635' TO WS-ERR-CODE
              MOVE 'PORT OF LOADING IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-LINE-COUNT.
           IF SHIP-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO SHIP-LINE-COUNT
           END-IF
           IF SHIP-LINE-COUNT < ZERO
              MOVE 'E264' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF SHIP-LINE-COUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-CREATED-BY.
           IF SHIP-CREATED-BY = SPACES
              MOVE 'E647' TO WS-ERR-CODE
              MOVE 'CREATED BY IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-CONTACT-EMAIL.
           IF SHIP-CONTACT-EMAIL = SPACES
              MOVE 'E526' TO WS-ERR-CODE
              MOVE 'CONTACT EMAIL IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-TREATY-REF.
           IF SHIP-TREATY-REF = SPACES
              MOVE 'E215' TO WS-ERR-CODE
              MOVE 'TREATY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-CREATED-TS.
           IF SHIP-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO SHIP-CREATED-TS
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-QUANTITY.
           IF SHIP-QUANTITY NOT NUMERIC
              MOVE ZERO TO SHIP-QUANTITY
           END-IF
           IF SHIP-QUANTITY < ZERO
              MOVE 'E990' TO WS-ERR-CODE
              MOVE 'QUANTITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF SHIP-QUANTITY > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-DEDUCTIBLE-AMOUNT.
           IF SHIP-DEDUCTIBLE-AMOUNT NOT NUMERIC
              MOVE ZERO TO SHIP-DEDUCTIBLE-AMOUNT
           END-IF
           IF SHIP-DEDUCTIBLE-AMOUNT < ZERO
              MOVE 'E109' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF SHIP-DEDUCTIBLE-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-GROSS-WEIGHT-KG.
           IF SHIP-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO SHIP-GROSS-WEIGHT-KG
           END-IF
           IF SHIP-GROSS-WEIGHT-KG < ZERO
              MOVE 'E859' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF SHIP-GROSS-WEIGHT-KG > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
           EXIT.

       4000-VALIDATE-CREATED-TS.
           IF SHIP-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO SHIP-CREATED-TS
           END-IF
       4000-EXIT.
           EXIT.

       4010-SQL-SELECT.
           EXEC SQL
              SELECT SHIPMENT_NO, PROJECT_REF, PORT_OF_LOADING, LINE_COUNT
                INTO :HV-SHIPMENT-NO, :HV-PROJECT-REF, :HV-PORT-OF-LOADING, :HV-LINE-COUNT
                FROM QNM.NORDIC_PROJECT_SHIPMENT
               WHERE SHIPMENT_NO = :HV-SHIPMENT-NO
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

       4020-VALIDATE-SHIPMENT-NO.
           IF SHIP-SHIPMENT-NO = SPACES
              MOVE 'E542' TO WS-ERR-CODE
              MOVE 'SHIPMENT NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4020-EXIT.
           EXIT.

       4030-SQL-SELECT.
           EXEC SQL
              SELECT SHIPMENT_NO, PROJECT_REF, PORT_OF_LOADING, LINE_COUNT
                INTO :HV-SHIPMENT-NO, :HV-PROJECT-REF, :HV-PORT-OF-LOADING, :HV-LINE-COUNT
                FROM QNM.NORDIC_PROJECT_SHIPMENT
               WHERE SHIPMENT_NO = :HV-SHIPMENT-NO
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
       4030-EXIT.
           EXIT.

       4040-SQL-UPDATE.
           EXEC SQL
              UPDATE QNM.NORDIC_PROJECT_SHIPMENT
                 SET PORT_OF_LOADING = :HV-PORT-OF-LOADING,
                     UPDATED_TS = CURRENT TIMESTAMP
               WHERE SHIPMENT_NO = :HV-SHIPMENT-NO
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

       4050-VALIDATE-TREATY-REF.
           IF SHIP-TREATY-REF = SPACES
              MOVE 'E106' TO WS-ERR-CODE
              MOVE 'TREATY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4050-EXIT.
           EXIT.

       4060-COMPUTE-SPLIT5.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (SHIP-DEDUCTIBLE-AMOUNT * WS-SHARE-PCT) / 10000
               ON SIZE ERROR
                  MOVE 'E574' TO WS-ERR-CODE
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
       4060-EXIT.
           EXIT.

       4070-SQL-SELECT.
           EXEC SQL
              SELECT SHIPMENT_NO, PROJECT_REF, PORT_OF_LOADING, LINE_COUNT
                INTO :HV-SHIPMENT-NO, :HV-PROJECT-REF, :HV-PORT-OF-LOADING, :HV-LINE-COUNT
                FROM QNM.NORDIC_PROJECT_SHIPMENT
               WHERE SHIPMENT_NO = :HV-SHIPMENT-NO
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
       4070-EXIT.
           EXIT.

       4080-COMPUTE-RESERVE7.
      * ROUND HALF UP PER FINANCE RULING
           COMPUTE WS-WORK-AMT ROUNDED =
               (SHIP-LINE-COUNT * WS-SHARE-PCT) / 10000
               ON SIZE ERROR
                  MOVE 'E889' TO WS-ERR-CODE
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
       4080-EXIT.
           EXIT.

       4090-COMPUTE-RESERVE8.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (SHIP-GROSS-WEIGHT-KG * WS-SHARE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E278' TO WS-ERR-CODE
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
       4090-EXIT.
           EXIT.

       4100-SQL-INSERT.
           EXEC SQL
              INSERT INTO QNM.NORDIC_PROJECT_SHIPMENT (SHIPMENT_NO, PROJECT_REF, PORT_OF_LOADING, LINE_COUNT)
              VALUES (:HV-SHIPMENT-NO, :HV-PROJECT-REF, :HV-PORT-OF-LOADING, :HV-LINE-COUNT)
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
       4100-EXIT.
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
           DISPLAY 'SHIUP0I2 SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'SHIUP0I2 RECORDS READ    ' WS-READ-CNT
           DISPLAY 'SHIUP0I2 RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'SHIUP0I2 ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
