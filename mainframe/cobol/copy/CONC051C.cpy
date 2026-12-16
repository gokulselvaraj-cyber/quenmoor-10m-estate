      * ==================================================================
      * COPYBOOK : CONC051C - EMEA1CARGO CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONC051C.
           05  CONC-REC-TYPE        PIC X(2).
           05  CONC-CONDITION-NO          PIC X(12).
           05  CONC-CARGO-REF             PIC X(10).
           05  CONC-EXPIRY-DATE           PIC 9(8).
           05  CONC-EXPIRY-DATE-R REDEFINES CONC-EXPIRY-DATE.
               10  CONC-YYYY  PIC 9(4).
               10  CONC-MM    PIC 99.
               10  CONC-DD    PIC 99.
           05  CONC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONC-CURRENCY-CODE         PIC X(3).
           05  CONC-BROKER-REF            PIC X(14).
           05  CONC-PRIORITY              PIC S9(9) COMP.
           05  CONC-CARGO-CLASS           PIC X(4).
           05  CONC-FILLER          PIC X(16).
