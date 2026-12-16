      * ==================================================================
      * COPYBOOK : LEDP057D - EMEA1PROJECT LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDP057D.
           05  LEDP-REC-TYPE        PIC X(2).
           05  LEDP-LEDGER-NO             PIC X(12).
           05  LEDP-PROJECT-REF           PIC X(10).
           05  LEDP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDP-CONTACT-EMAIL         PIC X(80).
           05  LEDP-EXPIRY-DATE           PIC 9(8).
           05  LEDP-EXPIRY-DATE-R REDEFINES LEDP-EXPIRY-DATE.
               10  LEDP-YYYY  PIC 9(4).
               10  LEDP-MM    PIC 99.
               10  LEDP-DD    PIC 99.
           05  LEDP-CARGO-CLASS           PIC X(4).
           05  LEDP-SETTLEMENT-DATE       PIC 9(8).
           05  LEDP-SETTLEMENT-DATE-R REDEFINES LEDP-SETTLEMENT-DATE.
               10  LEDP-YYYY  PIC 9(4).
               10  LEDP-MM    PIC 99.
               10  LEDP-DD    PIC 99.
           05  LEDP-COUNTRY-CODE          PIC X(2).
           05  LEDP-SURVEYOR-REF          PIC X(12).
           05  LEDP-FILLER          PIC X(17).
