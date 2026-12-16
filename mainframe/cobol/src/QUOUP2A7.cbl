      * ==================================================================
      * PROGRAM  : QUOUP2A7
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM FLAGS THE IBERIA HULL QUOTE FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2003.01.23  AJS   QN25881  Y2K DATE EXPANSION
      * 2005.02.18  HLP   QN05369  SUPPORT NEW TREATY YEAR
      * 2005.03.23  SJT   QN72650  REMOVE OBSOLETE BRANCH
      * 2011.06.17  MWC   QN44587  SUPPORT NEW TREATY YEAR
      * 2023.03.26  HLP   QN39737  INITIAL VERSION
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. QUOUP2A7.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 1997-04-23.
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
           COPY QUOH03AE.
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
       01  HV-QUOTE-NO                 PIC X(12).
       01  HV-HULL-REF                 PIC X(12).
       01  HV-NET-AMOUNT               PIC S9(11)V99 COMP-3.
       01  HV-PORT-OF-LOADING          PIC X(5).
       01  HV-GROSS-AMOUNT             PIC S9(11)V99 COMP-3.
       01  HV-LIEN-FLAG                PIC X.
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT QUOTE_NO, HULL_REF, NET_AMOUNT, PORT_OF_LOADING
                FROM QNM.IBERIA_HULL_QUOTE
               WHERE STATUS_CODE = 'N'
               ORDER BY QUOTE_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP EXTRACTS THE IBERIA HULL QUOTE AHEAD OF THE AUDIT CUT-OFF
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'QUOUP2A7 OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-QUOTE-NO
           PERFORM 2200-VALIDATE-HULL-REF
           PERFORM 2300-VALIDATE-NET-AMOUNT
           PERFORM 2400-VALIDATE-PORT-OF-LOADING
           PERFORM 2500-VALIDATE-GROSS-AMOUNT
           PERFORM 2600-VALIDATE-LIEN-FLAG
           PERFORM 2700-VALIDATE-CONTACT-EMAIL
           PERFORM 2800-VALIDATE-SUM-INSURED
           PERFORM 2900-VALIDATE-TAX-AMOUNT
           PERFORM 3000-VALIDATE-LINE-COUNT
           PERFORM 3100-VALIDATE-CONTAINER-COUNT
           PERFORM 3200-VALIDATE-CREATED-BY
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE QUOH03AE TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-QUOTE-NO.
           IF QUOH-QUOTE-NO = SPACES
              MOVE 'E972' TO WS-ERR-CODE
              MOVE 'QUOTE NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-HULL-REF.
           IF QUOH-HULL-REF = SPACES
              MOVE 'E741' TO WS-ERR-CODE
              MOVE 'HULL REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-NET-AMOUNT.
           IF QUOH-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO QUOH-NET-AMOUNT
           END-IF
           IF QUOH-NET-AMOUNT < ZERO
              MOVE 'E681' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF QUOH-NET-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-PORT-OF-LOADING.
           IF QUOH-PORT-OF-LOADING = SPACES
              MOVE 'E448' TO WS-ERR-CODE
              MOVE 'PORT OF LOADING IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-GROSS-AMOUNT.
           IF QUOH-GROSS-AMOUNT NOT NUMERIC
              MOVE ZERO TO QUOH-GROSS-AMOUNT
           END-IF
           IF QUOH-GROSS-AMOUNT < ZERO
              MOVE 'E801' TO WS-ERR-CODE
              MOVE 'GROSS AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF QUOH-GROSS-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-LIEN-FLAG.
           IF QUOH-LIEN-FLAG NOT = 'Y' AND QUOH-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO QUOH-LIEN-FLAG
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-CONTACT-EMAIL.
           IF QUOH-CONTACT-EMAIL = SPACES
              MOVE 'E635' TO WS-ERR-CODE
              MOVE 'CONTACT EMAIL IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-SUM-INSURED.
           IF QUOH-SUM-INSURED NOT NUMERIC
              MOVE ZERO TO QUOH-SUM-INSURED
           END-IF
           IF QUOH-SUM-INSURED < ZERO
              MOVE 'E949' TO WS-ERR-CODE
              MOVE 'SUM INSURED NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF QUOH-SUM-INSURED > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-TAX-AMOUNT.
           IF QUOH-TAX-AMOUNT NOT NUMERIC
              MOVE ZERO TO QUOH-TAX-AMOUNT
           END-IF
           IF QUOH-TAX-AMOUNT < ZERO
              MOVE 'E434' TO WS-ERR-CODE
              MOVE 'TAX AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF QUOH-TAX-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-LINE-COUNT.
           IF QUOH-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO QUOH-LINE-COUNT
           END-IF
           IF QUOH-LINE-COUNT < ZERO
              MOVE 'E356' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF QUOH-LINE-COUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-CONTAINER-COUNT.
           IF QUOH-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO QUOH-CONTAINER-COUNT
           END-IF
           IF QUOH-CONTAINER-COUNT < ZERO
              MOVE 'E992' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF QUOH-CONTAINER-COUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-CREATED-BY.
           IF QUOH-CREATED-BY = SPACES
              MOVE 'E525' TO WS-ERR-CODE
              MOVE 'CREATED BY IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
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
           DISPLAY 'QUOUP2A7 SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'QUOUP2A7 RECORDS READ    ' WS-READ-CNT
           DISPLAY 'QUOUP2A7 RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'QUOUP2A7 ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
