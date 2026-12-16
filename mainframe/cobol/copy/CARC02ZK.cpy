      * ==================================================================
      * COPYBOOK : CARC02ZK - IBERIA CARGO CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARC02ZK.
           05  CARC-REC-TYPE        PIC X(2).
           05  CARC-CARRIER-NO            PIC X(12).
           05  CARC-CARGO-REF             PIC X(16).
           05  CARC-CREATED-BY            PIC X(12).
           05  CARC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARC-CURRENCY-CODE         PIC X(3).
           05  CARC-EFFECTIVE-DATE        PIC 9(8).
           05  CARC-EFFECTIVE-DATE-R REDEFINES CARC-EFFECTIVE-DATE.
               10  CARC-YYYY  PIC 9(4).
               10  CARC-MM    PIC 99.
               10  CARC-DD    PIC 99.
           05  CARC-SURVEYOR-REF          PIC X(12).
           05  CARC-SETTLEMENT-DATE       PIC 9(8).
           05  CARC-SETTLEMENT-DATE-R REDEFINES CARC-SETTLEMENT-DATE.
               10  CARC-YYYY  PIC 9(4).
               10  CARC-MM    PIC 99.
               10  CARC-DD    PIC 99.
           05  CARC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARC-FILLER          PIC X(24).
