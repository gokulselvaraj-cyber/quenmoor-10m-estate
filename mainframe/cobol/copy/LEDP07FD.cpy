      * ==================================================================
      * COPYBOOK : LEDP07FD - IBERIA1PROJECT LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDP07FD.
           05  LEDP-REC-TYPE        PIC X(2).
           05  LEDP-LEDGER-NO             PIC X(12).
           05  LEDP-PROJECT-REF           PIC X(12).
           05  LEDP-LIEN-FLAG             PIC X.
           05  LEDP-CANCELLED-FLAG        PIC X.
           05  LEDP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDP-STATUS-CODE           PIC X(3).
           05  LEDP-VESSEL-NAME           PIC X(40).
           05  LEDP-SETTLEMENT-DATE       PIC 9(8).
           05  LEDP-SETTLEMENT-DATE-R REDEFINES LEDP-SETTLEMENT-DATE.
               10  LEDP-YYYY  PIC 9(4).
               10  LEDP-MM    PIC 99.
               10  LEDP-DD    PIC 99.
           05  LEDP-VOYAGE-REF            PIC X(16).
           05  LEDP-FILLER          PIC X(17).
