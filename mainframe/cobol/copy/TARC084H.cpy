      * ==================================================================
      * COPYBOOK : TARC084H - GULF1CARGO TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARC084H.
           05  TARC-REC-TYPE        PIC X(2).
           05  TARC-TARIFF-NO             PIC X(12).
           05  TARC-CARGO-REF             PIC X(12).
           05  TARC-SETTLEMENT-DATE       PIC 9(8).
           05  TARC-SETTLEMENT-DATE-R REDEFINES TARC-SETTLEMENT-DATE.
               10  TARC-YYYY  PIC 9(4).
               10  TARC-MM    PIC 99.
               10  TARC-DD    PIC 99.
           05  TARC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARC-TREATY-REF            PIC X(12).
           05  TARC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARC-QUANTITY              PIC S9(9) COMP.
           05  TARC-PERIL-CODE            PIC X(4).
           05  TARC-REMARKS               PIC X(120).
           05  TARC-CURRENCY-CODE         PIC X(3).
           05  TARC-STATUS-CODE           PIC X(3).
           05  TARC-INSURED-NAME          PIC X(60).
           05  TARC-CANCELLED-FLAG        PIC X.
           05  TARC-FILLER          PIC X(33).
