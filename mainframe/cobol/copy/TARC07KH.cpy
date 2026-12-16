      * ==================================================================
      * COPYBOOK : TARC07KH - IBERIA1CARGO TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARC07KH.
           05  TARC-REC-TYPE        PIC X(2).
           05  TARC-TARIFF-NO             PIC X(12).
           05  TARC-CARGO-REF             PIC X(10).
           05  TARC-PORT-OF-DISCHARGE     PIC X(5).
           05  TARC-CURRENCY-CODE         PIC X(3).
           05  TARC-PERIL-CODE            PIC X(4).
           05  TARC-CARGO-CLASS           PIC X(4).
           05  TARC-REMARKS               PIC X(120).
           05  TARC-SETTLEMENT-DATE       PIC 9(8).
           05  TARC-SETTLEMENT-DATE-R REDEFINES TARC-SETTLEMENT-DATE.
               10  TARC-YYYY  PIC 9(4).
               10  TARC-MM    PIC 99.
               10  TARC-DD    PIC 99.
           05  TARC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARC-LINE-COUNT            PIC S9(9) COMP.
           05  TARC-FILLER          PIC X(33).
