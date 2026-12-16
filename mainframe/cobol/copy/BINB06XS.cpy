      * ==================================================================
      * COPYBOOK : BINB06XS - NORDIC1BROKER BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINB06XS.
           05  BINB-REC-TYPE        PIC X(2).
           05  BINB-BINDER-NO             PIC X(12).
           05  BINB-BROKER-REF            PIC X(12).
           05  BINB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINB-QUANTITY              PIC S9(9) COMP.
           05  BINB-CARGO-CLASS           PIC X(4).
           05  BINB-LINE-COUNT            PIC S9(9) COMP.
           05  BINB-INSURED-NAME          PIC X(60).
           05  BINB-SETTLEMENT-DATE       PIC 9(8).
           05  BINB-SETTLEMENT-DATE-R REDEFINES BINB-SETTLEMENT-DATE.
               10  BINB-YYYY  PIC 9(4).
               10  BINB-MM    PIC 99.
               10  BINB-DD    PIC 99.
           05  BINB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINB-PRIORITY              PIC S9(9) COMP.
           05  BINB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINB-FILLER          PIC X(32).
