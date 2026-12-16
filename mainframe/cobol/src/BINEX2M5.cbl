      * ==================================================================
      * PROGRAM  : BINEX2M5
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM ALLOCATES THE LEVANT HULL BINDER FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2017.01.14  BGE   QN25142  SUPPORT NEW TREATY YEAR
      * 2021.02.04  BGE   QN79993  INITIAL VERSION
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. BINEX2M5.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2008-01-20.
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
           COPY BINH04WG.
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
       01  HV-BINDER-NO                PIC X(12).
       01  HV-HULL-REF                 PIC X(10).
       01  HV-PRIORITY                 PIC S9(9) COMP.
       01  HV-INSURED-NAME             PIC X(60).
       01  HV-SUM-INSURED              PIC S9(11)V99 COMP-3.
       01  HV-VOYAGE-REF               PIC X(16).
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT BINDER_NO, HULL_REF, PRIORITY, INSURED_NAME
                FROM QNM.LEVANT_HULL_BINDER
               WHERE STATUS_CODE = 'N'
               ORDER BY BINDER_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP POSTS THE LEVANT HULL BINDER FOR SANCTION SCREENING
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'BINEX2M5 OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-BINDER-NO
           PERFORM 2200-VALIDATE-HULL-REF
           PERFORM 2300-VALIDATE-PRIORITY
           PERFORM 2400-VALIDATE-INSURED-NAME
           PERFORM 2500-VALIDATE-SUM-INSURED
           PERFORM 2600-VALIDATE-VOYAGE-REF
           PERFORM 2700-VALIDATE-CONTACT-EMAIL
           PERFORM 2800-VALIDATE-TAX-AMOUNT
           PERFORM 2900-VALIDATE-CREATED-BY
           PERFORM 3000-VALIDATE-QUANTITY
           PERFORM 3100-VALIDATE-GROSS-AMOUNT
           PERFORM 3200-VALIDATE-LIEN-FLAG
           PERFORM 3300-VALIDATE-CARGO-CLASS
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE BINH04WG TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-BINDER-NO.
           IF BINH-BINDER-NO = SPACES
              MOVE 'E813' TO WS-ERR-CODE
              MOVE 'BINDER NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-HULL-REF.
           IF BINH-HULL-REF = SPACES
              MOVE 'E704' TO WS-ERR-CODE
              MOVE 'HULL REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-PRIORITY.
           IF BINH-PRIORITY NOT NUMERIC
              MOVE ZERO TO BINH-PRIORITY
           END-IF
           IF BINH-PRIORITY < ZERO
              MOVE 'E523' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF BINH-PRIORITY > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-INSURED-NAME.
           IF BINH-INSURED-NAME = SPACES
              MOVE 'E455' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-SUM-INSURED.
           IF BINH-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO BINH-SUM-INSURED
           END-IF
           IF BINH-SUM-INSURED < ZERO
              MOVE 'E419' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF BINH-SUM-INSURED > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-VOYAGE-REF.
           IF BINH-VOYAGE-REF = SPACES
              MOVE 'E580' TO WS-ERR-CODE
              MOVE 'VOYAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-CONTACT-EMAIL.
           IF BINH-CONTACT-EMAIL = SPACES
              MOVE 'E309' TO WS-ERR-CODE
              MOVE 'CONTACT EMAIL IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-TAX-AMOUNT.
           IF BINH-TAX-AMOUNT NOT NUMERIC
              MOVE ZERO TO BINH-TAX-AMOUNT
           END-IF
           IF BINH-TAX-AMOUNT < ZERO
              MOVE 'E828' TO WS-ERR-CODE
              MOVE 'TAX AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF BINH-TAX-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-CREATED-BY.
           IF BINH-CREATED-BY = SPACES
              MOVE 'E320' TO WS-ERR-CODE
              MOVE 'CREATED BY IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-QUANTITY.
           IF BINH-QUANTITY NOT NUMERIC
              MOVE ZERO TO BINH-QUANTITY
           END-IF
           IF BINH-QUANTITY < ZERO
              MOVE 'E682' TO WS-ERR-CODE
              MOVE 'QUANTITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF BINH-QUANTITY > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-GROSS-AMOUNT.
           IF BINH-GROSS-AMOUNT NOT NUMERIC
              MOVE ZERO TO BINH-GROSS-AMOUNT
           END-IF
           IF BINH-GROSS-AMOUNT < ZERO
              MOVE 'E558' TO WS-ERR-CODE
              MOVE 'GROSS AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF BINH-GROSS-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-LIEN-FLAG.
           IF BINH-LIEN-FLAG NOT = 'Y' AND BINH-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO BINH-LIEN-FLAG
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-CARGO-CLASS.
           IF BINH-CARGO-CLASS = SPACES
              MOVE 'E753' TO WS-ERR-CODE
              MOVE 'CARGO CLASS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE BINH-CARGO-CLASS
              WHEN 'EUR' OR 'NOR' OR 'USD'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E203' TO WS-ERR-CODE
                 MOVE 'INVALID CARGO CLASS' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       3300-EXIT.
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
           DISPLAY 'BINEX2M5 SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'BINEX2M5 RECORDS READ    ' WS-READ-CNT
           DISPLAY 'BINEX2M5 RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'BINEX2M5 ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
