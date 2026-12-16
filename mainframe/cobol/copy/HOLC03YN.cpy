      * ==================================================================
      * COPYBOOK : HOLC03YN - BALTIC CARGO HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLC03YN.
           05  HOLC-REC-TYPE        PIC X(2).
           05  HOLC-HOLD-NO               PIC X(12).
           05  HOLC-CARGO-REF             PIC X(10).
           05  HOLC-CARGO-CLASS           PIC X(4).
           05  HOLC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLC-CURRENCY-CODE         PIC X(3).
           05  HOLC-APPROVED-FLAG         PIC X.
           05  HOLC-CANCELLED-FLAG        PIC X.
           05  HOLC-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLC-INSURED-NAME          PIC X(60).
           05  HOLC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLC-LINE-COUNT            PIC S9(9) COMP.
           05  HOLC-EXPIRY-DATE           PIC 9(8).
           05  HOLC-EXPIRY-DATE-R REDEFINES HOLC-EXPIRY-DATE.
               10  HOLC-YYYY  PIC 9(4).
               10  HOLC-MM    PIC 99.
               10  HOLC-DD    PIC 99.
           05  HOLC-FILLER          PIC X(39).
