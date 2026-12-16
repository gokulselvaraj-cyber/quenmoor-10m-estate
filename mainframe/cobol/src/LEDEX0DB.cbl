      * ==================================================================
      * PROGRAM  : LEDEX0DB
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM RE-RATES THE AMER STORAGE LEDGER FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2005.12.04  PLN   QN19930  INITIAL VERSION
      * 2015.02.22  BGE   QN26089  REMOVE OBSOLETE BRANCH
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. LEDEX0DB.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 1998-03-28.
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
           COPY LEDS01TP.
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
       01  HV-LEDGER-NO                PIC X(12).
       01  HV-STORAGE-REF              PIC X(10).
       01  HV-LIEN-FLAG                PIC X.
       01  HV-CONTACT-EMAIL            PIC X(80).
       01  HV-GROSS-AMOUNT             PIC S9(11)V99 COMP-3.
       01  HV-EXPIRY-DATE              PIC 9(8).
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT LEDGER_NO, STORAGE_REF, LIEN_FLAG, CONTACT_EMAIL
                FROM QNM.AMER_STORAGE_LEDGER
               WHERE STATUS_CODE = 'N'
               ORDER BY LEDGER_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP ALLOCATES THE AMER STORAGE LEDGER AHEAD OF THE AUDIT CUT-OFF
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'LEDEX0DB OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-LEDGER-NO
           PERFORM 2200-VALIDATE-STORAGE-REF
           PERFORM 2300-VALIDATE-LIEN-FLAG
           PERFORM 2400-VALIDATE-CONTACT-EMAIL
           PERFORM 2500-VALIDATE-GROSS-AMOUNT
           PERFORM 2600-VALIDATE-EXPIRY-DATE
           PERFORM 2700-VALIDATE-STATUS-CODE
           PERFORM 2800-VALIDATE-APPROVED-FLAG
           PERFORM 2900-VALIDATE-RATE-PCT
           PERFORM 3000-VALIDATE-TAX-AMOUNT
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE LEDS01TP TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-LEDGER-NO.
           IF LEDS-LEDGER-NO = SPACES
              MOVE 'E662' TO WS-ERR-CODE
              MOVE 'LEDGER NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-STORAGE-REF.
           IF LEDS-STORAGE-REF = SPACES
              MOVE 'E293' TO WS-ERR-CODE
              MOVE 'STORAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-LIEN-FLAG.
           IF LEDS-LIEN-FLAG NOT = 'Y' AND LEDS-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO LEDS-LIEN-FLAG
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-CONTACT-EMAIL.
           IF LEDS-CONTACT-EMAIL = SPACES
              MOVE 'E229' TO WS-ERR-CODE
              MOVE 'CONTACT EMAIL IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-GROSS-AMOUNT.
           IF LEDS-GROSS-AMOUNT NOT NUMERIC
              MOVE ZERO TO LEDS-GROSS-AMOUNT
           END-IF
           IF LEDS-GROSS-AMOUNT < ZERO
              MOVE 'E317' TO WS-ERR-CODE
              MOVE 'GROSS AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDS-GROSS-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-EXPIRY-DATE.
           MOVE LEDS-EXPIRY-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E434' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EXPIRY DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-STATUS-CODE.
           IF LEDS-STATUS-CODE = SPACES
              MOVE 'E548' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE LEDS-STATUS-CODE
              WHEN 'ABC' OR 'NOR' OR 'WAR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E248' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2700-EXIT.
           EXIT.

       2800-VALIDATE-APPROVED-FLAG.
           IF LEDS-APPROVED-FLAG NOT = 'Y' AND LEDS-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO LEDS-APPROVED-FLAG
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-RATE-PCT.
           IF LEDS-RATE-PCT NOT NUMERIC
              MOVE ZERO TO LEDS-RATE-PCT
           END-IF
           IF LEDS-RATE-PCT < ZERO
              MOVE 'E999' TO WS-ERR-CODE
              MOVE 'RATE PCT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDS-RATE-PCT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-TAX-AMOUNT.
           IF LEDS-TAX-AMOUNT NOT NUMERIC
              MOVE ZERO TO LEDS-TAX-AMOUNT
           END-IF
           IF LEDS-TAX-AMOUNT < ZERO
              MOVE 'E256' TO WS-ERR-CODE
              MOVE 'TAX AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDS-TAX-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       4000-SQL-UPDATE.
           EXEC SQL
              UPDATE QNM.AMER_STORAGE_LEDGER
                 SET LIEN_FLAG = :HV-LIEN-FLAG,
                     UPDATED_TS = CURRENT TIMESTAMP
               WHERE LEDGER_NO = :HV-LEDGER-NO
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

       4010-VALIDATE-EXPIRY-DATE.
           MOVE LEDS-EXPIRY-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E508' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EXPIRY DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       4010-EXIT.
           EXIT.

       4020-VALIDATE-TAX-AMOUNT.
           IF LEDS-TAX-AMOUNT NOT NUMERIC
              MOVE ZERO TO LEDS-TAX-AMOUNT
           END-IF
           IF LEDS-TAX-AMOUNT < ZERO
              MOVE 'E503' TO WS-ERR-CODE
              MOVE 'TAX AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LEDS-TAX-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       4020-EXIT.
           EXIT.

       4030-SQL-INSERT.
           EXEC SQL
              INSERT INTO QNM.AMER_STORAGE_LEDGER (LEDGER_NO, STORAGE_REF, LIEN_FLAG, CONTACT_EMAIL)
              VALUES (:HV-LEDGER-NO, :HV-STORAGE-REF, :HV-LIEN-FLAG, :HV-CONTACT-EMAIL)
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

       4040-SQL-INSERT.
           EXEC SQL
              INSERT INTO QNM.AMER_STORAGE_LEDGER (LEDGER_NO, STORAGE_REF, LIEN_FLAG, CONTACT_EMAIL)
              VALUES (:HV-LEDGER-NO, :HV-STORAGE-REF, :HV-LIEN-FLAG, :HV-CONTACT-EMAIL)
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

       4050-COMPUTE-RESERVE4.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (LEDS-GROSS-AMOUNT * WS-SHARE-PCT) / 10000
               ON SIZE ERROR
                  MOVE 'E592' TO WS-ERR-CODE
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
           DISPLAY 'LEDEX0DB SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'LEDEX0DB RECORDS READ    ' WS-READ-CNT
           DISPLAY 'LEDEX0DB RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'LEDEX0DB ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
