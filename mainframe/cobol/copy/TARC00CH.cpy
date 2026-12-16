      * ==================================================================
      * COPYBOOK : TARC00CH - CARGO TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARC00CH.
           05  TARC-REC-TYPE        PIC X(2).
           05  TARC-TARIFF-NO             PIC X(12).
           05  TARC-CARGO-REF             PIC X(12).
           05  TARC-EFFECTIVE-DATE        PIC 9(8).
           05  TARC-EFFECTIVE-DATE-R REDEFINES TARC-EFFECTIVE-DATE.
               10  TARC-YYYY  PIC 9(4).
               10  TARC-MM    PIC 99.
               10  TARC-DD    PIC 99.
           05  TARC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARC-CARGO-CLASS           PIC X(4).
           05  TARC-LINE-COUNT            PIC S9(9) COMP.
           05  TARC-SETTLEMENT-DATE       PIC 9(8).
           05  TARC-SETTLEMENT-DATE-R REDEFINES TARC-SETTLEMENT-DATE.
               10  TARC-YYYY  PIC 9(4).
               10  TARC-MM    PIC 99.
               10  TARC-DD    PIC 99.
           05  TARC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARC-EXPIRY-DATE           PIC 9(8).
           05  TARC-EXPIRY-DATE-R REDEFINES TARC-EXPIRY-DATE.
               10  TARC-YYYY  PIC 9(4).
               10  TARC-MM    PIC 99.
               10  TARC-DD    PIC 99.
           05  TARC-VOYAGE-REF            PIC X(16).
           05  TARC-CURRENCY-CODE         PIC X(3).
           05  TARC-FILLER          PIC X(33).
