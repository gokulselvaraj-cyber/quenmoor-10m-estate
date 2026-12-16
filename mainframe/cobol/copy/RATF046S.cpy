      * ==================================================================
      * COPYBOOK : RATF046S - BALTIC FLEET RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATF046S.
           05  RATF-REC-TYPE        PIC X(2).
           05  RATF-RATE-NO               PIC X(12).
           05  RATF-FLEET-REF             PIC X(10).
           05  RATF-EXPIRY-DATE           PIC 9(8).
           05  RATF-EXPIRY-DATE-R REDEFINES RATF-EXPIRY-DATE.
               10  RATF-YYYY  PIC 9(4).
               10  RATF-MM    PIC 99.
               10  RATF-DD    PIC 99.
           05  RATF-CANCELLED-FLAG        PIC X.
           05  RATF-BROKER-REF            PIC X(14).
           05  RATF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATF-UPDATED-TS            PIC X(26).
           05  RATF-SETTLEMENT-DATE       PIC 9(8).
           05  RATF-SETTLEMENT-DATE-R REDEFINES RATF-SETTLEMENT-DATE.
               10  RATF-YYYY  PIC 9(4).
               10  RATF-MM    PIC 99.
               10  RATF-DD    PIC 99.
           05  RATF-QUANTITY              PIC S9(9) COMP.
           05  RATF-FILLER          PIC X(20).
