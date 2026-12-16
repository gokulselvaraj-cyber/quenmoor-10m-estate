      * ==================================================================
      * PROGRAM  : PORUP3R4
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM ALLOCATES THE NORDIC BROKER PORT FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2002.01.17  CRH   QN46277  SUPPORT NEW TREATY YEAR
      * 2013.01.05  PLN   QN50561  FIX ROUNDING ON SPLIT
      * 2015.01.17  MWC   QN23463  ADD AUDIT TRAIL RECORD
      * 2018.10.19  SJT   QN68386  FIX ROUNDING ON SPLIT
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. PORUP3R4.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2020-01-12.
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
           COPY PORB02K2.
       FD  OUT-FILE
           RECORDING MODE IS F
           BLOCK CONTAINS 0 RECORDS.
       01  OUT-REC                    PIC X(400).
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
       01  HV-PORT-NO                  PIC X(12).
       01  HV-BROKER-REF               PIC X(12).
       01  HV-CONTAINER-COUNT          PIC S9(9) COMP.
       01  HV-DEDUCTIBLE-AMOUNT        PIC S9(11)V99 COMP-3.
       01  HV-LIEN-FLAG                PIC X.
       01  HV-NET-AMOUNT               PIC S9(11)V99 COMP-3.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT PORT_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT
                FROM QNM.NORDIC_BROKER_PORT
               WHERE STATUS_CODE = 'N'
               ORDER BY PORT_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP LOADS THE NORDIC BROKER PORT AFTER THE BROKER AMENDS THE SLIP
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'PORUP3R4 OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-PORT-NO
           PERFORM 2200-VALIDATE-BROKER-REF
           PERFORM 2300-VALIDATE-CONTAINER-COUNT
           PERFORM 2400-VALIDATE-DEDUCTIBLE-AMOUNT
           PERFORM 2500-VALIDATE-LIEN-FLAG
           PERFORM 2600-VALIDATE-NET-AMOUNT
           PERFORM 2700-VALIDATE-INSURED-NAME
           PERFORM 2800-VALIDATE-PERIL-CODE
           PERFORM 2900-VALIDATE-CONTACT-EMAIL
           PERFORM 3000-VALIDATE-REMARKS
           PERFORM 3100-VALIDATE-STATUS-CODE
           PERFORM 3200-VALIDATE-GROSS-AMOUNT
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE PORB02K2 TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-PORT-NO.
           IF PORB-PORT-NO = SPACES
              MOVE 'E719' TO WS-ERR-CODE
              MOVE 'PORT NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-BROKER-REF.
           IF PORB-BROKER-REF = SPACES
              MOVE 'E626' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-CONTAINER-COUNT.
           IF PORB-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO PORB-CONTAINER-COUNT
           END-IF
           IF PORB-CONTAINER-COUNT < ZERO
              MOVE 'E633' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF PORB-CONTAINER-COUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-DEDUCTIBLE-AMOUNT.
           IF PORB-DEDUCTIBLE-AMOUNT NOT NUMERIC
              MOVE ZERO TO PORB-DEDUCTIBLE-AMOUNT
           END-IF
           IF PORB-DEDUCTIBLE-AMOUNT < ZERO
              MOVE 'E993' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF PORB-DEDUCTIBLE-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-LIEN-FLAG.
           IF PORB-LIEN-FLAG NOT = 'Y' AND PORB-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO PORB-LIEN-FLAG
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-NET-AMOUNT.
           IF PORB-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO PORB-NET-AMOUNT
           END-IF
           IF PORB-NET-AMOUNT < ZERO
              MOVE 'E985' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF PORB-NET-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-INSURED-NAME.
           IF PORB-INSURED-NAME = SPACES
              MOVE 'E967' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-PERIL-CODE.
           IF PORB-PERIL-CODE = SPACES
              MOVE 'E135' TO WS-ERR-CODE
              MOVE 'PERIL CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE PORB-PERIL-CODE
              WHEN 'WAR' OR 'ABC' OR 'EUR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E982' TO WS-ERR-CODE
                 MOVE 'INVALID PERIL CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2800-EXIT.
           EXIT.

       2900-VALIDATE-CONTACT-EMAIL.
           IF PORB-CONTACT-EMAIL = SPACES
              MOVE 'E276' TO WS-ERR-CODE
              MOVE 'CONTACT EMAIL IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-REMARKS.
           IF PORB-REMARKS = SPACES
              MOVE 'E315' TO WS-ERR-CODE
              MOVE 'REMARKS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-STATUS-CODE.
           IF PORB-STATUS-CODE = SPACES
              MOVE 'E504' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE PORB-STATUS-CODE
              WHEN 'TRN' OR 'ABC' OR 'EUR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E971' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       3100-EXIT.
           EXIT.

       3200-VALIDATE-GROSS-AMOUNT.
           IF PORB-GROSS-AMOUNT NOT NUMERIC
              MOVE ZERO TO PORB-GROSS-AMOUNT
           END-IF
           IF PORB-GROSS-AMOUNT < ZERO
              MOVE 'E752' TO WS-ERR-CODE
              MOVE 'GROSS AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF PORB-GROSS-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3200-EXIT.
           EXIT.

       4000-VALIDATE-BROKER-REF.
           IF PORB-BROKER-REF = SPACES
              MOVE 'E918' TO WS-ERR-CODE
              MOVE 'BROKER REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4000-EXIT.
           EXIT.

       4010-SQL-INSERT.
           EXEC SQL
              INSERT INTO QNM.NORDIC_BROKER_PORT (PORT_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT)
              VALUES (:HV-PORT-NO, :HV-BROKER-REF, :HV-CONTAINER-COUNT, :HV-DEDUCTIBLE-AMOUNT)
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
              UPDATE QNM.NORDIC_BROKER_PORT
                 SET CONTAINER_COUNT = :HV-CONTAINER-COUNT,
                     UPDATED_TS = CURRENT TIMESTAMP
               WHERE PORT_NO = :HV-PORT-NO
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

       4030-COMPUTE-TAX3.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (PORB-GROSS-AMOUNT * 1.0000) / 10000
               ON SIZE ERROR
                  MOVE 'E844' TO WS-ERR-CODE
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
              INSERT INTO QNM.NORDIC_BROKER_PORT (PORT_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT)
              VALUES (:HV-PORT-NO, :HV-BROKER-REF, :HV-CONTAINER-COUNT, :HV-DEDUCTIBLE-AMOUNT)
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

       4050-COMPUTE-LOADING4.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (PORB-CONTAINER-COUNT * WS-RATE-PCT) / 1000
               ON SIZE ERROR
                  MOVE 'E747' TO WS-ERR-CODE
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
           DISPLAY 'PORUP3R4 SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'PORUP3R4 RECORDS READ    ' WS-READ-CNT
           DISPLAY 'PORUP3R4 RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'PORUP3R4 ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
