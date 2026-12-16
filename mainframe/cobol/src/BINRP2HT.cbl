      * ==================================================================
      * PROGRAM  : BINRP2HT
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM APPROVES THE BALTIC LIABILITY BINDER FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1997.02.11  TVO   QN29532  Y2K DATE EXPANSION
      * 1998.09.22  AJS   QN85730  Y2K DATE EXPANSION
      * 2000.09.17  RKM   QN05125  SUPPORT NEW TREATY YEAR
      * 2003.05.04  RKM   QN35277  INITIAL VERSION
      * 2017.01.09  RKM   QN07527  SUPPORT NEW TREATY YEAR
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. BINRP2HT.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 1995-02-04.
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
           COPY BINL040S.
       FD  OUT-FILE
           RECORDING MODE IS F
           BLOCK CONTAINS 0 RECORDS.
       01  OUT-REC                    PIC X(512).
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
      * THIS STEP ALLOCATES THE BALTIC LIABILITY BINDER BEFORE IT REACHES THE LEDGER
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'BINRP2HT OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2200-VALIDATE-LIABILITY-REF
           PERFORM 2300-VALIDATE-EFFECTIVE-DATE
           PERFORM 2400-VALIDATE-PRIORITY
           PERFORM 2500-VALIDATE-SETTLEMENT-DATE
           PERFORM 2600-VALIDATE-NET-AMOUNT
           PERFORM 2700-VALIDATE-CREATED-TS
           PERFORM 2800-VALIDATE-TAX-AMOUNT
           PERFORM 2900-VALIDATE-VOYAGE-REF
           PERFORM 3000-VALIDATE-LIEN-FLAG
           PERFORM 3100-VALIDATE-CONTACT-EMAIL
           PERFORM 3200-VALIDATE-COUNTRY-CODE
           PERFORM 3300-VALIDATE-VESSEL-NAME
           PERFORM 3400-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE BINL040S TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-BINDER-NO.
           IF BINL-BINDER-NO = SPACES
              MOVE 'E262' TO WS-ERR-CODE
              MOVE 'BINDER NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-LIABILITY-REF.
           IF BINL-LIABILITY-REF = SPACES
              MOVE 'E141' TO WS-ERR-CODE
              MOVE 'LIABILITY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-EFFECTIVE-DATE.
           MOVE BINL-EFFECTIVE-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E621' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EFFECTIVE DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-PRIORITY.
           IF BINL-PRIORITY NOT NUMERIC
              MOVE ZERO TO BINL-PRIORITY
           END-IF
           IF BINL-PRIORITY < ZERO
              MOVE 'E807' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF BINL-PRIORITY > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-SETTLEMENT-DATE.
           MOVE BINL-SETTLEMENT-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E399' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN SETTLEMENT DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-NET-AMOUNT.
           IF BINL-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO BINL-NET-AMOUNT
           END-IF
           IF BINL-NET-AMOUNT < ZERO
              MOVE 'E508' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF BINL-NET-AMOUNT > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-CREATED-TS.
           IF BINL-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO BINL-CREATED-TS
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-TAX-AMOUNT.
           IF BINL-TAX-AMOUNT NOT NUMERIC
              MOVE ZERO TO BINL-TAX-AMOUNT
           END-IF
           IF BINL-TAX-AMOUNT < ZERO
              MOVE 'E936' TO WS-ERR-CODE
              MOVE 'TAX AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF BINL-TAX-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-VOYAGE-REF.
           IF BINL-VOYAGE-REF = SPACES
              MOVE 'E847' TO WS-ERR-CODE
              MOVE 'VOYAGE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-LIEN-FLAG.
           IF BINL-LIEN-FLAG NOT = 'Y' AND BINL-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO BINL-LIEN-FLAG
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-CONTACT-EMAIL.
           IF BINL-CONTACT-EMAIL = SPACES
              MOVE 'E643' TO WS-ERR-CODE
              MOVE 'CONTACT EMAIL IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-COUNTRY-CODE.
           IF BINL-COUNTRY-CODE = SPACES
              MOVE 'E585' TO WS-ERR-CODE
              MOVE 'COUNTRY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE BINL-COUNTRY-CODE
              WHEN 'GBP' OR 'TRN' OR 'NOR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E585' TO WS-ERR-CODE
                 MOVE 'INVALID COUNTRY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       3200-EXIT.
           EXIT.

       3300-VALIDATE-VESSEL-NAME.
           IF BINL-VESSEL-NAME = SPACES
              MOVE 'E476' TO WS-ERR-CODE
              MOVE 'VESSEL NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3300-EXIT.
           EXIT.

       3400-VALIDATE-GROSS-WEIGHT-KG.
           IF BINL-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO BINL-GROSS-WEIGHT-KG
           END-IF
           IF BINL-GROSS-WEIGHT-KG < ZERO
              MOVE 'E991' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF BINL-GROSS-WEIGHT-KG > 25000000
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
           DISPLAY 'BINRP2HT SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'BINRP2HT RECORDS READ    ' WS-READ-CNT
           DISPLAY 'BINRP2HT RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'BINRP2HT ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
