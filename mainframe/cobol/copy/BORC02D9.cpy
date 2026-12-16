      * ==================================================================
      * COPYBOOK : BORC02D9 - NORDIC CARGO BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORC02D9.
           05  BORC-REC-TYPE        PIC X(2).
           05  BORC-BORDEREAU-NO          PIC X(12).
           05  BORC-CARGO-REF             PIC X(12).
           05  BORC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORC-PORT-OF-LOADING       PIC X(5).
           05  BORC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORC-EXPIRY-DATE           PIC 9(8).
           05  BORC-EXPIRY-DATE-R REDEFINES BORC-EXPIRY-DATE.
               10  BORC-YYYY  PIC 9(4).
               10  BORC-MM    PIC 99.
               10  BORC-DD    PIC 99.
           05  BORC-SETTLEMENT-DATE       PIC 9(8).
           05  BORC-SETTLEMENT-DATE-R REDEFINES BORC-SETTLEMENT-DATE.
               10  BORC-YYYY  PIC 9(4).
               10  BORC-MM    PIC 99.
               10  BORC-DD    PIC 99.
           05  BORC-BROKER-REF            PIC X(14).
           05  BORC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORC-FILLER          PIC X(37).
