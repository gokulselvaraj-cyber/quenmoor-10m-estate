      * ==================================================================
      * PROGRAM  : DOCUP3T6
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM RECALCULATES THE NORDIC MARINE DOCUMENT FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1994.04.05  TVO   QN14436  ADD CURRENCY EDIT
      * 2012.02.23  SJT   QN86548  Y2K DATE EXPANSION
      * 2014.05.26  CRH   QN56443  SUPPORT NEW TREATY YEAR
      * 2020.12.16  BGE   QN89222  INITIAL VERSION
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. DOCUP3T6.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2022-05-07.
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
           COPY DOCM02C0.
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
           EXEC SQL INCLUDE SQLCA END-EXEC.
       01  HV-RECORD-NO             PIC X(12).
       01  HV-REFERENCE             PIC X(16).
       01  HV-DOCUMENT-NO              PIC X(12).
       01  HV-MARINE-REF               PIC X(12).
       01  HV-CURRENCY-CODE            PIC X(3).
       01  HV-UPDATED-TS               PIC X(26).
       01  HV-CONTAINER-COUNT          PIC S9(9) COMP.
       01  HV-PORT-OF-LOADING          PIC X(5).
           EXEC SQL DECLARE C1 CURSOR FOR
              SELECT DOCUMENT_NO, MARINE_REF, CURRENCY_CODE, UPDATED_TS
                FROM QNM.NORDIC_MARINE_DOCUMENT
               WHERE STATUS_CODE = 'N'
               ORDER BY DOCUMENT_NO
           END-EXEC.

       PROCEDURE DIVISION.
       0000-MAIN.
           PERFORM 1000-INITIALISE
           PERFORM 2000-PROCESS-RECORD UNTIL WS-EOF
           PERFORM 9000-TERMINATE
           STOP RUN.

       1000-INITIALISE.
      * THIS STEP FLAGS THE NORDIC MARINE DOCUMENT AFTER THE BROKER AMENDS THE SLIP
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'DOCUP3T6 OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-DOCUMENT-NO
           PERFORM 2200-VALIDATE-MARINE-REF
           PERFORM 2300-VALIDATE-CURRENCY-CODE
           PERFORM 2400-VALIDATE-UPDATED-TS
           PERFORM 2500-VALIDATE-CONTAINER-COUNT
           PERFORM 2600-VALIDATE-PORT-OF-LOADING
           PERFORM 2700-VALIDATE-REMARKS
           PERFORM 2800-VALIDATE-STATUS-CODE
           PERFORM 2900-VALIDATE-SURVEYOR-REF
           PERFORM 3000-VALIDATE-VESSEL-NAME
           PERFORM 3100-VALIDATE-INSURED-NAME
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE DOCM02C0 TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-DOCUMENT-NO.
           IF DOCM-DOCUMENT-NO = SPACES
              MOVE 'E521' TO WS-ERR-CODE
              MOVE 'DOCUMENT NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-MARINE-REF.
           IF DOCM-MARINE-REF = SPACES
              MOVE 'E164' TO WS-ERR-CODE
              MOVE 'MARINE REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-CURRENCY-CODE.
           IF DOCM-CURRENCY-CODE = SPACES
              MOVE 'E429' TO WS-ERR-CODE
              MOVE 'CURRENCY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE DOCM-CURRENCY-CODE
              WHEN 'SRC' OR 'USD' OR 'WAR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E933' TO WS-ERR-CODE
                 MOVE 'INVALID CURRENCY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2300-EXIT.
           EXIT.

       2400-VALIDATE-UPDATED-TS.
           IF DOCM-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO DOCM-UPDATED-TS
           END-IF
       2400-EXIT.
           EXIT.

       2500-VALIDATE-CONTAINER-COUNT.
           IF DOCM-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO DOCM-CONTAINER-COUNT
           END-IF
           IF DOCM-CONTAINER-COUNT < ZERO
              MOVE 'E103' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF DOCM-CONTAINER-COUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-PORT-OF-LOADING.
           IF DOCM-PORT-OF-LOADING = SPACES
              MOVE 'E311' TO WS-ERR-CODE
              MOVE 'PORT OF LOADING IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-REMARKS.
           IF DOCM-REMARKS = SPACES
              MOVE 'E197' TO WS-ERR-CODE
              MOVE 'REMARKS IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-STATUS-CODE.
           IF DOCM-STATUS-CODE = SPACES
              MOVE 'E548' TO WS-ERR-CODE
              MOVE 'STATUS CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE DOCM-STATUS-CODE
              WHEN 'XOL' OR 'TRN' OR 'EUR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E395' TO WS-ERR-CODE
                 MOVE 'INVALID STATUS CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2800-EXIT.
           EXIT.

       2900-VALIDATE-SURVEYOR-REF.
           IF DOCM-SURVEYOR-REF = SPACES
              MOVE 'E738' TO WS-ERR-CODE
              MOVE 'SURVEYOR REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-VESSEL-NAME.
           IF DOCM-VESSEL-NAME = SPACES
              MOVE 'E706' TO WS-ERR-CODE
              MOVE 'VESSEL NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-INSURED-NAME.
           IF DOCM-INSURED-NAME = SPACES
              MOVE 'E867' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3100-EXIT.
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
           DISPLAY 'DOCUP3T6 SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'DOCUP3T6 RECORDS READ    ' WS-READ-CNT
           DISPLAY 'DOCUP3T6 RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'DOCUP3T6 ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
