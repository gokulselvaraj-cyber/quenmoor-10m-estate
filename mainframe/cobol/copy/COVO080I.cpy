      * ==================================================================
      * COPYBOOK : COVO080I - GULF1OFFSHORE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVO080I.
           05  COVO-REC-TYPE        PIC X(2).
           05  COVO-COVERAGE-NO           PIC X(12).
           05  COVO-OFFSHORE-REF          PIC X(12).
           05  COVO-PORT-OF-LOADING       PIC X(5).
           05  COVO-BROKER-REF            PIC X(14).
           05  COVO-PORT-OF-DISCHARGE     PIC X(5).
           05  COVO-APPROVED-FLAG         PIC X.
           05  COVO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVO-INSURED-NAME          PIC X(60).
           05  COVO-EXPIRY-DATE           PIC 9(8).
           05  COVO-EXPIRY-DATE-R REDEFINES COVO-EXPIRY-DATE.
               10  COVO-YYYY  PIC 9(4).
               10  COVO-MM    PIC 99.
               10  COVO-DD    PIC 99.
           05  COVO-VESSEL-NAME           PIC X(40).
           05  COVO-EFFECTIVE-DATE        PIC 9(8).
           05  COVO-EFFECTIVE-DATE-R REDEFINES COVO-EFFECTIVE-DATE.
               10  COVO-YYYY  PIC 9(4).
               10  COVO-MM    PIC 99.
               10  COVO-DD    PIC 99.
           05  COVO-CARGO-CLASS           PIC X(4).
           05  COVO-FILLER          PIC X(34).
