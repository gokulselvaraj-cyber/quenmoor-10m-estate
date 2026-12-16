      * ==================================================================
      * PROGRAM  : POLRP0JC
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM ALLOCATES THE NORDIC FLEET POLICY FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1995.06.23  MWC   QN54065  Y2K DATE EXPANSION
      * 2006.06.25  DNA   QN14484  FIX ROUNDING ON SPLIT
      * 2007.05.07  TVO   QN26309  SUPPORT NEW TREATY YEAR
      * 2015.01.24  AJS   QN42279  ADD AUDIT TRAIL RECORD
      * 2022.03.03  HLP   QN95584  ADD AUDIT TRAIL RECORD
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. POLRP0JC.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2008-03-20.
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
           COPY POLF02OO.
       FD  OUT-FILE
           RECORDING MODE IS F
           BLOCK CONTAINS 0 RECORDS.
       01  OUT-REC                    PIC X(320).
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

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP ARCHIVES THE NORDIC FLEET POLICY SO FINANCE CAN RECONCILE
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'POLRP0JC OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-POLICY-NO
           PERFORM 2200-VALIDATE-FLEET-REF
           PERFORM 2300-VALIDATE-INSURED-NAME
           PERFORM 2400-VALIDATE-TREATY-REF
           PERFORM 2500-VALIDATE-LINE-COUNT
           PERFORM 2600-VALIDATE-NET-AMOUNT
           PERFORM 2700-VALIDATE-TAX-AMOUNT
           PERFORM 2800-VALIDATE-EXPIRY-DATE
           PERFORM 2900-VALIDATE-COUNTRY-CODE
           PERFORM 3000-VALIDATE-RESERVE-AMOUNT
           PERFORM 3100-VALIDATE-CREATED-BY
           PERFORM 3200-VALIDATE-PRIORITY
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE POLF02OO TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-POLICY-NO.
           IF POLF-POLICY-NO = SPACES
              MOVE 'E864' TO WS-ERR-CODE
              MOVE 'POLICY NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-FLEET-REF.
           IF POLF-FLEET-REF = SPACES
              MOVE 'E211' TO WS-ERR-CODE
              MOVE 'FLEET REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-INSURED-NAME.
           IF POLF-INSURED-NAME = SPACES
              MOVE 'E757' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-TREATY-REF.
           IF POLF-TREATY-REF = SPACES
              MOVE 'E778' TO WS-ERR-CODE
              MOVE 'TREATY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-LINE-COUNT.
           IF POLF-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO POLF-LINE-COUNT
           END-IF
           IF POLF-LINE-COUNT < ZERO
              MOVE 'E315' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF POLF-LINE-COUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-NET-AMOUNT.
           IF POLF-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO POLF-NET-AMOUNT
           END-IF
           IF POLF-NET-AMOUNT < ZERO
              MOVE 'E975' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF POLF-NET-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-TAX-AMOUNT.
           IF POLF-TAX-AMOUNT NOT NUMERIC
              MOVE ZERO TO POLF-TAX-AMOUNT
           END-IF
           IF POLF-TAX-AMOUNT < ZERO
              MOVE 'E108' TO WS-ERR-CODE
              MOVE 'TAX AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF POLF-TAX-AMOUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-EXPIRY-DATE.
           MOVE POLF-EXPIRY-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E648' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EXPIRY DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-COUNTRY-CODE.
           IF POLF-COUNTRY-CODE = SPACES
              MOVE 'E109' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE POLF-COUNTRY-CODE
              WHEN 'WAR' OR 'GBP' OR 'EUR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E539' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2900-EXIT.
           EXIT.

       3000-VALIDATE-RESERVE-AMOUNT.
           IF POLF-RESERVE-AMOUNT NOT NUMERIC
              MOVE ZERO TO POLF-RESERVE-AMOUNT
           END-IF
           IF POLF-RESERVE-AMOUNT < ZERO
              MOVE 'E258' TO WS-ERR-CODE
              MOVE 'RESERVE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF POLF-RESERVE-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-CREATED-BY.
           IF POLF-CREATED-BY = SPACES
              MOVE 'E849' TO WS-ERR-CODE
              MOVE 'CREATED BY IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-PRIORITY.
           IF POLF-PRIORITY NOT NUMERIC
              MOVE ZERO TO POLF-PRIORITY
           END-IF
           IF POLF-PRIORITY < ZERO
              MOVE 'E275' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF POLF-PRIORITY > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3200-EXIT.
           EXIT.

       4000-VALIDATE-NET-AMOUNT.
           IF POLF-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO POLF-NET-AMOUNT
           END-IF
           IF POLF-NET-AMOUNT < ZERO
              MOVE 'E506' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF POLF-NET-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       4000-EXIT.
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
           DISPLAY 'POLRP0JC SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'POLRP0JC RECORDS READ    ' WS-READ-CNT
           DISPLAY 'POLRP0JC RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'POLRP0JC ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
