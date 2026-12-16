      * ==================================================================
      * COPYBOOK : ADJC075Q - NORDIC1CARGO ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJC075Q.
           05  ADJC-REC-TYPE        PIC X(2).
           05  ADJC-ADJUSTER-NO           PIC X(12).
           05  ADJC-CARGO-REF             PIC X(12).
           05  ADJC-CANCELLED-FLAG        PIC X.
           05  ADJC-EFFECTIVE-DATE        PIC 9(8).
           05  ADJC-EFFECTIVE-DATE-R REDEFINES ADJC-EFFECTIVE-DATE.
               10  ADJC-YYYY  PIC 9(4).
               10  ADJC-MM    PIC 99.
               10  ADJC-DD    PIC 99.
           05  ADJC-SETTLEMENT-DATE       PIC 9(8).
           05  ADJC-SETTLEMENT-DATE-R REDEFINES ADJC-SETTLEMENT-DATE.
               10  ADJC-YYYY  PIC 9(4).
               10  ADJC-MM    PIC 99.
               10  ADJC-DD    PIC 99.
           05  ADJC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJC-PORT-OF-LOADING       PIC X(5).
           05  ADJC-EXPIRY-DATE           PIC 9(8).
           05  ADJC-EXPIRY-DATE-R REDEFINES ADJC-EXPIRY-DATE.
               10  ADJC-YYYY  PIC 9(4).
               10  ADJC-MM    PIC 99.
               10  ADJC-DD    PIC 99.
           05  ADJC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJC-CURRENCY-CODE         PIC X(3).
           05  ADJC-PERIL-CODE            PIC X(4).
           05  ADJC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJC-FILLER          PIC X(30).
