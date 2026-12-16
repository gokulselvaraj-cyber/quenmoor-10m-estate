      * ==================================================================
      * COPYBOOK : BORC07X9 - GULF1CARGO BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORC07X9.
           05  BORC-REC-TYPE        PIC X(2).
           05  BORC-BORDEREAU-NO          PIC X(12).
           05  BORC-CARGO-REF             PIC X(12).
           05  BORC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORC-BROKER-REF            PIC X(14).
           05  BORC-TREATY-REF            PIC X(12).
           05  BORC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORC-CURRENCY-CODE         PIC X(3).
           05  BORC-COUNTRY-CODE          PIC X(2).
           05  BORC-LINE-COUNT            PIC S9(9) COMP.
           05  BORC-REMARKS               PIC X(120).
           05  BORC-EFFECTIVE-DATE        PIC 9(8).
           05  BORC-EFFECTIVE-DATE-R REDEFINES BORC-EFFECTIVE-DATE.
               10  BORC-YYYY  PIC 9(4).
               10  BORC-MM    PIC 99.
               10  BORC-DD    PIC 99.
           05  BORC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORC-FILLER          PIC X(37).
