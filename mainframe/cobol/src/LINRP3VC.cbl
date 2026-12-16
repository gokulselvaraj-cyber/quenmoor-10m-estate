      * ==================================================================
      * PROGRAM  : LINRP3VC
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM ALLOCATES THE IBERIA PROJECT LINESLIP FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2002.01.17  RKM   QN32790  FIX ROUNDING ON SPLIT
      * 2006.08.23  TVO   QN95026  ADD AUDIT TRAIL RECORD
      * 2017.10.13  BGE   QN74414  ADD AUDIT TRAIL RECORD
      * 2023.08.15  MWC   QN95889  SUPPORT NEW TREATY YEAR
      * 2025.04.28  AJS   QN25544  ADD AUDIT TRAIL RECORD
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. LINRP3VC.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2003-11-15.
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
           COPY LINP03BU.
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

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP RECONCILES THE IBERIA PROJECT LINESLIP SO FINANCE CAN RECONCILE
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'LINRP3VC OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-LINESLIP-NO
           PERFORM 2200-VALIDATE-PROJECT-REF
           PERFORM 2300-VALIDATE-NET-AMOUNT
           PERFORM 2400-VALIDATE-STATUS-CODE
           PERFORM 2500-VALIDATE-REMARKS
           PERFORM 2600-VALIDATE-CANCELLED-FLAG
           PERFORM 2700-VALIDATE-APPROVED-FLAG
           PERFORM 2800-VALIDATE-RESERVE-AMOUNT
           PERFORM 2900-VALIDATE-PERIL-CODE
           PERFORM 3000-VALIDATE-CREATED-TS
           PERFORM 3100-VALIDATE-CONTACT-EMAIL
           PERFORM 3200-VALIDATE-EXPIRY-DATE
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE LINP03BU TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-LINESLIP-NO.
           IF LINP-LINESLIP-NO = SPACES
              MOVE 'E682' TO WS-ERR-CODE
              MOVE 'LINESLIP NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-PROJECT-REF.
           IF LINP-PROJECT-REF = SPACES
              MOVE 'E533' TO WS-ERR-CODE
              MOVE 'PROJECT REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-NET-AMOUNT.
           IF LINP-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO LINP-NET-AMOUNT
           END-IF
           IF LINP-NET-AMOUNT < ZERO
              MOVE 'E233' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LINP-NET-AMOUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-STATUS-CODE.
           IF LINP-STATUS-CODE = SPACES
              MOVE 'E322' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE LINP-STATUS-CODE
              WHEN 'XOL' OR 'ABC' OR 'AAA'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E662' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2400-EXIT.
           EXIT.

       2500-VALIDATE-REMARKS.
           IF LINP-REMARKS = SPACES
              MOVE 'E897' TO WS-ERR-CODE
              MOVE 'REMARKS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-CANCELLED-FLAG.
           IF LINP-CANCELLED-FLAG NOT = 'Y' AND LINP-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO LINP-CANCELLED-FLAG
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-APPROVED-FLAG.
           IF LINP-APPROVED-FLAG NOT = 'Y' AND LINP-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO LINP-APPROVED-FLAG
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-RESERVE-AMOUNT.
           IF LINP-RESERVE-AMOUNT NOT NUMERIC
              MOVE ZERO TO LINP-RESERVE-AMOUNT
           END-IF
           IF LINP-RESERVE-AMOUNT < ZERO
              MOVE 'E329' TO WS-ERR-CODE
              MOVE 'RESERVE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF LINP-RESERVE-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-PERIL-CODE.
           IF LINP-PERIL-CODE = SPACES
              MOVE 'E905' TO WS-ERR-CODE
              MOVE 'PERIL CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE LINP-PERIL-CODE
              WHEN 'NOR' OR 'TRN' OR 'WAR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E549' TO WS-ERR-CODE
                 MOVE 'INVALID PERIL CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2900-EXIT.
           EXIT.

       3000-VALIDATE-CREATED-TS.
           IF LINP-CREATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO LINP-CREATED-TS
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-CONTACT-EMAIL.
           IF LINP-CONTACT-EMAIL = SPACES
              MOVE 'E719' TO WS-ERR-CODE
              MOVE 'CONTACT EMAIL IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-EXPIRY-DATE.
           MOVE LINP-EXPIRY-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E177' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EXPIRY DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       3200-EXIT.
           EXIT.

       4000-VALIDATE-LINESLIP-NO.
           IF LINP-LINESLIP-NO = SPACES
              MOVE 'E388' TO WS-ERR-CODE
              MOVE 'LINESLIP NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4000-EXIT.
           EXIT.

       4010-COMPUTE-TAX7.
      * LOADING PER UNDERWRITING MANUAL
           COMPUTE WS-WORK-AMT ROUNDED =
               (LINP-RESERVE-AMOUNT * 1.0000) / 1000
               ON SIZE ERROR
                  MOVE 'E422' TO WS-ERR-CODE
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
       4010-EXIT.
           EXIT.

       4020-VALIDATE-APPROVED-FLAG.
           IF LINP-APPROVED-FLAG NOT = 'Y' AND LINP-APPROVED-FLAG NOT = 'N'
              MOVE 'N' TO LINP-APPROVED-FLAG
           END-IF
       4020-EXIT.
           EXIT.

       4030-VALIDATE-LINESLIP-NO.
           IF LINP-LINESLIP-NO = SPACES
              MOVE 'E573' TO WS-ERR-CODE
              MOVE 'LINESLIP NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       4030-EXIT.
           EXIT.

       4040-VALIDATE-STATUS-CODE.
           IF LINP-STATUS-CODE = SPACES
              MOVE 'E887' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE LINP-STATUS-CODE
              WHEN 'AAA' OR 'WAR' OR 'TRN'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E669' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       4040-EXIT.
           EXIT.

       4050-COMPUTE-NET8.
      * EXCLUDE TAX FROM BASE
           COMPUTE WS-WORK-AMT ROUNDED =
               (LINP-RESERVE-AMOUNT * 1.0000) / 10000
               ON SIZE ERROR
                  MOVE 'E526' TO WS-ERR-CODE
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
           DISPLAY 'LINRP3VC SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'LINRP3VC RECORDS READ    ' WS-READ-CNT
           DISPLAY 'LINRP3VC RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'LINRP3VC ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
