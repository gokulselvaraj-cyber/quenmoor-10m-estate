      * ==================================================================
      * COPYBOOK : CURM07R3 - IBERIA1MARINE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURM07R3.
           05  CURM-REC-TYPE        PIC X(2).
           05  CURM-CURRENCY-NO           PIC X(12).
           05  CURM-MARINE-REF            PIC X(10).
           05  CURM-EXPIRY-DATE           PIC 9(8).
           05  CURM-EXPIRY-DATE-R REDEFINES CURM-EXPIRY-DATE.
               10  CURM-YYYY  PIC 9(4).
               10  CURM-MM    PIC 99.
               10  CURM-DD    PIC 99.
           05  CURM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURM-CREATED-BY            PIC X(12).
           05  CURM-CREATED-TS            PIC X(26).
           05  CURM-CARGO-CLASS           PIC X(4).
           05  CURM-SETTLEMENT-DATE       PIC 9(8).
           05  CURM-SETTLEMENT-DATE-R REDEFINES CURM-SETTLEMENT-DATE.
               10  CURM-YYYY  PIC 9(4).
               10  CURM-MM    PIC 99.
               10  CURM-DD    PIC 99.
           05  CURM-CANCELLED-FLAG        PIC X.
           05  CURM-FILLER          PIC X(31).
