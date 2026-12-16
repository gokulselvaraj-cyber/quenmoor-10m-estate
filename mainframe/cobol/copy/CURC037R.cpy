      * ==================================================================
      * COPYBOOK : CURC037R - IBERIA CARGO CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURC037R.
           05  CURC-REC-TYPE        PIC X(2).
           05  CURC-CURRENCY-NO           PIC X(12).
           05  CURC-CARGO-REF             PIC X(16).
           05  CURC-SURVEYOR-REF          PIC X(12).
           05  CURC-CURRENCY-CODE         PIC X(3).
           05  CURC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURC-COUNTRY-CODE          PIC X(2).
           05  CURC-SETTLEMENT-DATE       PIC 9(8).
           05  CURC-SETTLEMENT-DATE-R REDEFINES CURC-SETTLEMENT-DATE.
               10  CURC-YYYY  PIC 9(4).
               10  CURC-MM    PIC 99.
               10  CURC-DD    PIC 99.
           05  CURC-REMARKS               PIC X(120).
           05  CURC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURC-CREATED-TS            PIC X(26).
           05  CURC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURC-EXPIRY-DATE           PIC 9(8).
           05  CURC-EXPIRY-DATE-R REDEFINES CURC-EXPIRY-DATE.
               10  CURC-YYYY  PIC 9(4).
               10  CURC-MM    PIC 99.
               10  CURC-DD    PIC 99.
           05  CURC-FILLER          PIC X(31).
