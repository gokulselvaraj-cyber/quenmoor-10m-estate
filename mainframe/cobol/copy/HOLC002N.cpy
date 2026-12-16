      * ==================================================================
      * COPYBOOK : HOLC002N - CARGO HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLC002N.
           05  HOLC-REC-TYPE        PIC X(2).
           05  HOLC-HOLD-NO               PIC X(12).
           05  HOLC-CARGO-REF             PIC X(10).
           05  HOLC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLC-LINE-COUNT            PIC S9(9) COMP.
           05  HOLC-SETTLEMENT-DATE       PIC 9(8).
           05  HOLC-SETTLEMENT-DATE-R REDEFINES HOLC-SETTLEMENT-DATE.
               10  HOLC-YYYY  PIC 9(4).
               10  HOLC-MM    PIC 99.
               10  HOLC-DD    PIC 99.
           05  HOLC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLC-CREATED-BY            PIC X(12).
           05  HOLC-APPROVED-FLAG         PIC X.
           05  HOLC-REMARKS               PIC X(120).
           05  HOLC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLC-LIEN-FLAG             PIC X.
           05  HOLC-CANCELLED-FLAG        PIC X.
           05  HOLC-FILLER          PIC X(39).
