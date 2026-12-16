      * ==================================================================
      * PROGRAM  : WARVL1VY
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM APPROVES THE APAC FLEET WARRANTY FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 2002.03.03  MWC   QN34536  ADD AUDIT TRAIL RECORD
      * 2007.06.19  HLP   QN87397  ADD CURRENCY EDIT
      * 2016.11.18  RKM   QN70383  SUPPORT NEW TREATY YEAR
      * 2019.02.24  CRH   QN98652  SUPPORT NEW TREATY YEAR
      * 2025.08.01  RKM   QN14731  ADD CURRENCY EDIT
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. WARVL1VY.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2001-05-22.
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
           COPY WARF01NN.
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
      * THIS STEP FLAGS THE APAC FLEET WARRANTY FOR THE MONTHLY BORDEREAU
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'WARVL1VY OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-WARRANTY-NO
           PERFORM 2200-VALIDATE-FLEET-REF
           PERFORM 2300-VALIDATE-INSURED-NAME
           PERFORM 2400-VALIDATE-CURRENCY-CODE
           PERFORM 2500-VALIDATE-PRIORITY
           PERFORM 2600-VALIDATE-PERIL-CODE
           PERFORM 2700-VALIDATE-CREATED-BY
           PERFORM 2800-VALIDATE-LIEN-FLAG
           PERFORM 2900-VALIDATE-UPDATED-TS
           PERFORM 3000-VALIDATE-CONTAINER-COUNT
           PERFORM 3100-VALIDATE-EXPIRY-DATE
           PERFORM 3200-VALIDATE-TREATY-REF
           PERFORM 3300-VALIDATE-DEDUCTIBLE-AMOUNT
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE WARF01NN TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-WARRANTY-NO.
           IF WARF-WARRANTY-NO = SPACES
              MOVE 'E695' TO WS-ERR-CODE
              MOVE 'WARRANTY NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-FLEET-REF.
           IF WARF-FLEET-REF = SPACES
              MOVE 'E331' TO WS-ERR-CODE
              MOVE 'FLEET REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-INSURED-NAME.
           IF WARF-INSURED-NAME = SPACES
              MOVE 'E915' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-CURRENCY-CODE.
           IF WARF-CURRENCY-CODE = SPACES
              MOVE 'E313' TO WS-ERR-CODE
              MOVE 'CURRENCY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE WARF-CURRENCY-CODE
              WHEN 'AAA' OR 'GBP' OR 'EUR'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E974' TO WS-ERR-CODE
                 MOVE 'INVALID CURRENCY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2400-EXIT.
           EXIT.

       2500-VALIDATE-PRIORITY.
           IF WARF-PRIORITY NOT NUMERIC
              MOVE ZERO TO WARF-PRIORITY
           END-IF
           IF WARF-PRIORITY < ZERO
              MOVE 'E285' TO WS-ERR-CODE
              MOVE 'PRIORITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WARF-PRIORITY > 25000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-PERIL-CODE.
           IF WARF-PERIL-CODE = SPACES
              MOVE 'E215' TO WS-ERR-CODE
              MOVE 'PERIL CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE WARF-PERIL-CODE
              WHEN 'NOR' OR 'AAA' OR 'GBP'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E307' TO WS-ERR-CODE
                 MOVE 'INVALID PERIL CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2600-EXIT.
           EXIT.

       2700-VALIDATE-CREATED-BY.
           IF WARF-CREATED-BY = SPACES
              MOVE 'E933' TO WS-ERR-CODE
              MOVE 'CREATED BY IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-LIEN-FLAG.
           IF WARF-LIEN-FLAG NOT = 'Y' AND WARF-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO WARF-LIEN-FLAG
           END-IF
       2800-EXIT.
           EXIT.

       2900-VALIDATE-UPDATED-TS.
           IF WARF-UPDATED-TS = SPACES OR LOW-VALUES
              MOVE FUNCTION CURRENT-DATE TO WARF-UPDATED-TS
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-CONTAINER-COUNT.
           IF WARF-CONTAINER-COUNT NOT NUMERIC
              MOVE ZERO TO WARF-CONTAINER-COUNT
           END-IF
           IF WARF-CONTAINER-COUNT < ZERO
              MOVE 'E250' TO WS-ERR-CODE
              MOVE 'CONTAINER COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WARF-CONTAINER-COUNT > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-EXPIRY-DATE.
           MOVE WARF-EXPIRY-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E341' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EXPIRY DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-TREATY-REF.
           IF WARF-TREATY-REF = SPACES
              MOVE 'E939' TO WS-ERR-CODE
              MOVE 'TREATY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-DEDUCTIBLE-AMOUNT.
           IF WARF-DEDUCTIBLE-AMOUNT NOT NUMERIC
              MOVE ZERO TO WARF-DEDUCTIBLE-AMOUNT
           END-IF
           IF WARF-DEDUCTIBLE-AMOUNT < ZERO
              MOVE 'E107' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WARF-DEDUCTIBLE-AMOUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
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
           DISPLAY 'WARVL1VY SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'WARVL1VY RECORDS READ    ' WS-READ-CNT
           DISPLAY 'WARVL1VY RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'WARVL1VY ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
