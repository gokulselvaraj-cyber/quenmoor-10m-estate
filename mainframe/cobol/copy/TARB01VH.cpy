      * ==================================================================
      * COPYBOOK : TARB01VH - AMER BROKER TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARB01VH.
           05  TARB-REC-TYPE        PIC X(2).
           05  TARB-TARIFF-NO             PIC X(12).
           05  TARB-BROKER-REF            PIC X(16).
           05  TARB-SURVEYOR-REF          PIC X(12).
           05  TARB-EFFECTIVE-DATE        PIC 9(8).
           05  TARB-EFFECTIVE-DATE-R REDEFINES TARB-EFFECTIVE-DATE.
               10  TARB-YYYY  PIC 9(4).
               10  TARB-MM    PIC 99.
               10  TARB-DD    PIC 99.
           05  TARB-LINE-COUNT            PIC S9(9) COMP.
           05  TARB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARB-PORT-OF-DISCHARGE     PIC X(5).
           05  TARB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARB-CURRENCY-CODE         PIC X(3).
           05  TARB-SETTLEMENT-DATE       PIC 9(8).
           05  TARB-SETTLEMENT-DATE-R REDEFINES TARB-SETTLEMENT-DATE.
               10  TARB-YYYY  PIC 9(4).
               10  TARB-MM    PIC 99.
               10  TARB-DD    PIC 99.
           05  TARB-CARGO-CLASS           PIC X(4).
           05  TARB-FILLER          PIC X(21).
