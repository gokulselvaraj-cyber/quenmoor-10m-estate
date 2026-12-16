      * ==================================================================
      * PROGRAM  : RESRP3CN
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM RE-RATES THE FLEET RESERVE FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2014.12.15  AJS   QN16235  TUNE CURSOR FETCH
      * 2016.07.28  BGE   QN61031  REMOVE OBSOLETE BRANCH
      * 2018.07.28  TVO   QN45691  Y2K DATE EXPANSION
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. RESRP3CN.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2002-02-13.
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
           COPY RESF005J.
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
      * THIS STEP REVERSES THE FLEET RESERVE FOR THE MONTHLY BORDEREAU
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'RESRP3CN OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-RESERVE-NO
           PERFORM 2200-VALIDATE-FLEET-REF
           PERFORM 2300-VALIDATE-CREATED-BY
           PERFORM 2400-VALIDATE-CANCELLED-FLAG
           PERFORM 2500-VALIDATE-VESSEL-NAME
           PERFORM 2600-VALIDATE-REMARKS
           PERFORM 2700-VALIDATE-GROSS-WEIGHT-KG
           PERFORM 2800-VALIDATE-NET-AMOUNT
           PERFORM 2900-VALIDATE-LIEN-FLAG
           PERFORM 3000-VALIDATE-UPDATED-TS
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE RESF005J TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-RESERVE-NO.
           IF RESF-RESERVE-NO = SPACES
              MOVE 'E546' TO WS-ERR-CODE
              MOVE 'RESERVE NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-FLEET-REF.
           IF RESF-FLEET-REF = SPACES
              MOVE 'E896' TO WS-ERR-CODE
              MOVE 'FLEET REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-CREATED-BY.
           IF RESF-CREATED-BY = SPACES
              MOVE 'E933' TO WS-ERR-CODE
              MOVE 'CREATED BY IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-CANCELLED-FLAG.
           IF RESF-CANCELLED-FLAG NOT = 'Y' AND RESF-CANCELLED-FLAG NOT = 'N'
              MOVE 'N' TO RESF-CANCELLED-FLAG
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-VESSEL-NAME.
           IF RESF-VESSEL-NAME = SPACES
              MOVE 'E115' TO WS-ERR-CODE
              MOVE 'VESSEL NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-REMARKS.
           IF RESF-REMARKS = SPACES
              MOVE 'E356' TO WS-ERR-CODE
              MOVE 'REMARKS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-GROSS-WEIGHT-KG.
           IF RESF-GROSS-WEIGHT-KG NOT NUMERIC
              MOVE ZERO TO RESF-GROSS-WEIGHT-KG
           END-IF
           IF RESF-GROSS-WEIGHT-KG < ZERO
              MOVE 'E672' TO WS-ERR-CODE
              MOVE 'GROSS WEIGHT KG NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF RESF-GROSS-WEIGHT-KG > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-NET-AMOUNT.
           IF RESF-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO RESF-NET-AMOUNT
           END-IF
           IF RESF-NET-AMOUNT < ZERO
              MOVE 'E853' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF RESF-NET-AMOUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-LIEN-FLAG.
           IF RESF-LIEN-FLAG NOT = 'Y' AND RESF-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO RESF-LIEN-FLAG
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-UPDATED-TS.
           IF RESF-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO RESF-UPDATED-TS
           END-IF
       3000-EXIT.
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
           DISPLAY 'RESRP3CN SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'RESRP3CN RECORDS READ    ' WS-READ-CNT
           DISPLAY 'RESRP3CN RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'RESRP3CN ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
