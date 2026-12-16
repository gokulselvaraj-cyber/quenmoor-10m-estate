      * ==================================================================
      * PROGRAM  : CARCL2AD
      * ==================================================================
      * SYSTEM   : QUENMOOR MARINE & CARGO - POLICY ADMINISTRATION
      * PURPOSE  : THIS PROGRAM RECONCILES THE IBERIA FLEET CARRIER FILE
      * ------------------------------------------------------------------
      * DATE        INIT  REQUEST   DESCRIPTION
      * 1996.01.24  BGE   QN61684  Y2K DATE EXPANSION
      * 2003.03.11  DNA   QN89955  Y2K DATE EXPANSION
      * ==================================================================
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CARCL2AD.
       AUTHOR. QNM MARINE SYSTEMS.
       DATE-WRITTEN. 2020-06-18.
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
           COPY CARF02W8.
       FD  OUT-FILE
           RECORDING MODE IS F
           BLOCK CONTAINS 0 RECORDS.
       01  OUT-REC                    PIC X(256).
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
      * THIS STEP APPROVES THE IBERIA FLEET CARRIER SO FINANCE CAN RECONCILE
           OPEN INPUT  IN-FILE
                OUTPUT OUT-FILE ERR-FILE
           IF WS-IN-STATUS NOT = '00'
              DISPLAY 'CARCL2AD OPEN FAILED, STATUS ' WS-IN-STATUS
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
           PERFORM 2100-VALIDATE-CARRIER-NO
           PERFORM 2200-VALIDATE-FLEET-REF
           PERFORM 2300-VALIDATE-INSURED-NAME
           PERFORM 2400-VALIDATE-PERIL-CODE
           PERFORM 2500-VALIDATE-TREATY-REF
           PERFORM 2600-VALIDATE-QUANTITY
           PERFORM 2700-VALIDATE-EXPIRY-DATE
           PERFORM 2800-VALIDATE-CURRENCY-CODE
           PERFORM 2900-VALIDATE-LIEN-FLAG
           PERFORM 3000-VALIDATE-NET-AMOUNT
           PERFORM 3100-VALIDATE-LINE-COUNT
           PERFORM 3200-VALIDATE-VESSEL-NAME
           PERFORM 3300-VALIDATE-EFFECTIVE-DATE
           PERFORM 3400-VALIDATE-DEDUCTIBLE-AMOUNT
           PERFORM 4000-COMPUTE-RATE1
           PERFORM 2900-WRITE-OUTPUT
           PERFORM 1100-READ-INPUT.
       2000-EXIT.
           EXIT.

       2900-WRITE-OUTPUT.
           MOVE CARF02W8 TO OUT-REC
           WRITE OUT-REC
           ADD 1 TO WS-WRITE-CNT.

       2100-VALIDATE-CARRIER-NO.
           IF CARF-CARRIER-NO = SPACES
              MOVE 'E632' TO WS-ERR-CODE
              MOVE 'CARRIER NO IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2100-EXIT.
           EXIT.

       2200-VALIDATE-FLEET-REF.
           IF CARF-FLEET-REF = SPACES
              MOVE 'E549' TO WS-ERR-CODE
              MOVE 'FLEET REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2200-EXIT.
           EXIT.

       2300-VALIDATE-INSURED-NAME.
           IF CARF-INSURED-NAME = SPACES
              MOVE 'E608' TO WS-ERR-CODE
              MOVE 'INSURED NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2300-EXIT.
           EXIT.

       2400-VALIDATE-PERIL-CODE.
           IF CARF-PERIL-CODE = SPACES
              MOVE 'E608' TO WS-ERR-CODE
              MOVE 'PERIL CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE CARF-PERIL-CODE
              WHEN 'TRN' OR 'AAA' OR 'ABC'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E880' TO WS-ERR-CODE
                 MOVE 'INVALID PERIL CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2400-EXIT.
           EXIT.

       2500-VALIDATE-TREATY-REF.
           IF CARF-TREATY-REF = SPACES
              MOVE 'E236' TO WS-ERR-CODE
              MOVE 'TREATY REF IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       2500-EXIT.
           EXIT.

       2600-VALIDATE-QUANTITY.
           IF CARF-QUANTITY NOT NUMERIC
              MOVE ZERO TO CARF-QUANTITY
           END-IF
           IF CARF-QUANTITY < ZERO
              MOVE 'E784' TO WS-ERR-CODE
              MOVE 'QUANTITY NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CARF-QUANTITY > 99999
              ADD 1 TO WS-WARN-CNT
           END-IF
       2600-EXIT.
           EXIT.

       2700-VALIDATE-EXPIRY-DATE.
           MOVE CARF-EXPIRY-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E292' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EXPIRY DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       2700-EXIT.
           EXIT.

       2800-VALIDATE-CURRENCY-CODE.
           IF CARF-CURRENCY-CODE = SPACES
              MOVE 'E691' TO WS-ERR-CODE
              MOVE 'CURRENCY CODE IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           EVALUATE CARF-CURRENCY-CODE
              WHEN 'GBP' OR 'XOL' OR 'USD'
                 CONTINUE
              WHEN OTHER
                 MOVE 'E279' TO WS-ERR-CODE
                 MOVE 'INVALID CURRENCY CODE' TO WS-ERR-TEXT
                 PERFORM 8000-WRITE-ERROR
           END-EVALUATE
       2800-EXIT.
           EXIT.

       2900-VALIDATE-LIEN-FLAG.
           IF CARF-LIEN-FLAG NOT = 'Y' AND CARF-LIEN-FLAG NOT = 'N'
              MOVE 'N' TO CARF-LIEN-FLAG
           END-IF
       2900-EXIT.
           EXIT.

       3000-VALIDATE-NET-AMOUNT.
           IF CARF-NET-AMOUNT NOT NUMERIC
              MOVE ZERO TO CARF-NET-AMOUNT
           END-IF
           IF CARF-NET-AMOUNT < ZERO
              MOVE 'E881' TO WS-ERR-CODE
              MOVE 'NET AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CARF-NET-AMOUNT > 1000000
              ADD 1 TO WS-WARN-CNT
           END-IF
       3000-EXIT.
           EXIT.

       3100-VALIDATE-LINE-COUNT.
           IF CARF-LINE-COUNT NOT NUMERIC
              MOVE ZERO TO CARF-LINE-COUNT
           END-IF
           IF CARF-LINE-COUNT < ZERO
              MOVE 'E812' TO WS-ERR-CODE
              MOVE 'LINE COUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CARF-LINE-COUNT > 999999999
              ADD 1 TO WS-WARN-CNT
           END-IF
       3100-EXIT.
           EXIT.

       3200-VALIDATE-VESSEL-NAME.
           IF CARF-VESSEL-NAME = SPACES
              MOVE 'E908' TO WS-ERR-CODE
              MOVE 'VESSEL NAME IS MISSING' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
       3200-EXIT.
           EXIT.

       3300-VALIDATE-EFFECTIVE-DATE.
           MOVE CARF-EFFECTIVE-DATE TO WS-DATE-WORK
           IF WS-DATE-MM < 01 OR WS-DATE-MM > 12
              MOVE 'E993' TO WS-ERR-CODE
              MOVE 'BAD MONTH IN EFFECTIVE DATE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF WS-DATE-DD < 01 OR WS-DATE-DD > 31
              PERFORM 8000-WRITE-ERROR
           END-IF
       3300-EXIT.
           EXIT.

       3400-VALIDATE-DEDUCTIBLE-AMOUNT.
           IF CARF-DEDUCTIBLE-AMOUNT NOT NUMERIC
              MOVE ZERO TO CARF-DEDUCTIBLE-AMOUNT
           END-IF
           IF CARF-DEDUCTIBLE-AMOUNT < ZERO
              MOVE 'E872' TO WS-ERR-CODE
              MOVE 'DEDUCTIBLE AMOUNT NEGATIVE' TO WS-ERR-TEXT
              PERFORM 8000-WRITE-ERROR
           END-IF
           IF CARF-DEDUCTIBLE-AMOUNT > 999999999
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
           DISPLAY 'CARCL2AD SQL ERROR, SQLCODE ' SQLCODE
           MOVE 12 TO RETURN-CODE.

       9000-TERMINATE.
           CLOSE IN-FILE OUT-FILE ERR-FILE
           DISPLAY 'CARCL2AD RECORDS READ    ' WS-READ-CNT
           DISPLAY 'CARCL2AD RECORDS WRITTEN ' WS-WRITE-CNT
           DISPLAY 'CARCL2AD ERRORS          ' WS-ERR-CNT
           IF WS-ERR-CNT > ZERO
              MOVE 4 TO RETURN-CODE
           END-IF.
