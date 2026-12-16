      * ==================================================================
      * PROGRAM  : CESUP1HH
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM VALIDATES THE IBERIA1HULL CESSION FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2002.05.02  CRH   QN95964  ADD AUDIT TRAIL RECORD
      * 2014.02.03  DNA   QN10501  INITIAL VERSION
      * 2019.07.13  AJS   QN17584  INITIAL VERSION
      * 2023.08.12  RKM   QN14246  TUNE CURSOR FETCH
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CESUP1HH.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 1995-02-27.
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
           COPY CESH07JJ.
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
       01  HV-CESSION-NO               PIC X(12).
       01  HV-HULL-REF                 PIC X(12).
       01  HV-CARGO-CLASS              PIC X(4).
       01  HV-CURRENCY-CODE            PIC X(3).
       01  HV-CONTAINER-COUNT          PIC S9(9) COMP.
       01  HV-APPROVED-FLAG            PIC X.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT CESSION_NO, HULL_REF, CARGO_CLASS, CURRENCY_CODE
                FROM QNM.IBERIA1HULL_CESSION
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
      * THIS STEP APPROVES THE IBERIA1HULL CESSION FOR SANCTION SCREENING
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'CESUP1HH OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2200-VALIDATE-HULL-REF
           PERFORM 2300-VALIDATE-CARGO-CLASS
           PERFORM 2400-VALIDATE-CURRENCY-CODE
           PERFORM 2500-VALIDATE-CONTAINER-COUNT
           PERFORM 2600-VALIDATE-APPROVED-FLAG
           PERFORM 2700-VALIDATE-CREATED-BY
           PERFORM 2800-VALIDATE-LINE-COUNT
           PERFORM 2900-VALIDATE-VESSEL-NAME
           PERFORM 3000-VALIDATE-CANCELLED-FLAG
           PERFORM 3100-VALIDATE-SUM-INSURED
           PERFORM 3200-VALIDATE-REMARKS
           PERFORM 3300-VALIDATE-SURVEYOR-REF
           PERFORM 3400-VALIDATE-TAX-AMOUNT
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE CESH07JJ TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-CESSION-NO.
           IF CESH-CESSION-NO = SPACES
              MOVE 'E310' TO WS-ERR-CODE
              MOVE 'CESSION NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-HULL-REF.
           IF CESH-HULL-REF = SPACES
              MOVE 'E860' TO WS-ERR-CODE
              MOVE 'HULL REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-CARGO-CLASS.
           IF CESH-CARGO-CLASS = SPACES
              MOVE 'E139' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE CESH-CARGO-CLASS
              WHEN 'EUR' OR 'NOR' OR 'WAR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E320' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2300-EXIT.
           EXIT.

       2400-VALIDATE-CURRENCY-CODE.
           IF CESH-CURRENCY-CODE = SPACES
              MOVE 'E481' TO WS-ERR-CODE
              MOVE 'CURRENCY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE CESH-CURRENCY-CODE
              WHEN 'XOL' OR 'NOR' OR 'SRC'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E326' TO WS-ERR-CODE
                 MOVE 'INVALID CURRENCY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2400-EXIT.
           EXIT.

       2500-VALIDATE-CONTAINER-COUNT.
           IF CESH-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO CESH-CONTAINER-COUNT
           END-IF
           IF CESH-CONTAINER-COUNT < ZERO
              MOVE 'E619' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CESH-CONTAINER-COUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-APPROVED-FLAG.
           IF CESH-APPROVED-FLAG NOT = 'Y' AND CESH-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO CESH-APPROVED-FLAG
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-CREATED-BY.
           IF CESH-CREATED-BY = SPACES
              MOVE 'E267' TO WS-ERR-CODE
              MOVE 'CREATED BY IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-LINE-COUNT.
           IF CESH-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO CESH-LINE-COUNT
           END-IF
           IF CESH-LINE-COUNT < ZERO
              MOVE 'E994' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CESH-LINE-COUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-VESSEL-NAME.
           IF CESH-VESSEL-NAME = SPACES
              MOVE 'E297' TO WS-ERR-CODE
              MOVE 'VESSEL NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-CANCELLED-FLAG.
           IF CESH-CANCELLED-FLAG NOT = 'Y' AND CESH-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO CESH-CANCELLED-FLAG
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-SUM-INSURED.
           IF CESH-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO CESH-SUM-INSURED
           END-IF
           IF CESH-SUM-INSURED < ZERO
              MOVE 'E593' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CESH-SUM-INSURED > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-REMARKS.
           IF CESH-REMARKS = SPACES
              MOVE 'E549' TO WS-ERR-CODE
              MOVE 'REMARKS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-SURVEYOR-REF.
           IF CESH-SURVEYOR-REF = SPACES
              MOVE 'E710' TO WS-ERR-CODE
              MOVE 'SURVEYOR REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3300-EXIT.
           EXIT.

       3400-VALIDATE-TAX-AMOUNT.
           IF CESH-TAX-AMOUNT NOT NUMERIC
              MOVE ZERO TO CESH-TAX-AMOUNT
           END-IF
           IF CESH-TAX-AMOUNT < ZERO
              MOVE 'E218' TO WS-ERR-CODE
              MOVE 'TAX AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CESH-TAX-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3400-EXIT.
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
           DISPLAY 'CESUP1HH SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'CESUP1HH RECORDS READ    ' WS-READ-CNT
           DISPLAY 'CESUP1HH RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'CESUP1HH ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
