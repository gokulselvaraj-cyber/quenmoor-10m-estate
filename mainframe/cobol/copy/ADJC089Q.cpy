      * ==================================================================
      * COPYBOOK : ADJC089Q - GULF1CARGO ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJC089Q.
           05  ADJC-REC-TYPE        PIC X(2).
           05  ADJC-ADJUSTER-NO           PIC X(12).
           05  ADJC-CARGO-REF             PIC X(10).
           05  ADJC-CARGO-CLASS           PIC X(4).
           05  ADJC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJC-CREATED-BY            PIC X(12).
           05  ADJC-QUANTITY              PIC S9(9) COMP.
           05  ADJC-SETTLEMENT-DATE       PIC 9(8).
           05  ADJC-SETTLEMENT-DATE-R REDEFINES ADJC-SETTLEMENT-DATE.
               10  ADJC-YYYY  PIC 9(4).
               10  ADJC-MM    PIC 99.
               10  ADJC-DD    PIC 99.
           05  ADJC-CREATED-TS            PIC X(26).
           05  ADJC-SURVEYOR-REF          PIC X(12).
           05  ADJC-FILLER          PIC X(30).
