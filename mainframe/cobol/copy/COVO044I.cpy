      * ==================================================================
      * COPYBOOK : COVO044I - BALTIC OFFSHORE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVO044I.
           05  COVO-REC-TYPE        PIC X(2).
           05  COVO-COVERAGE-NO           PIC X(12).
           05  COVO-OFFSHORE-REF          PIC X(12).
           05  COVO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVO-VESSEL-NAME           PIC X(40).
           05  COVO-QUANTITY              PIC S9(9) COMP.
           05  COVO-SURVEYOR-REF          PIC X(12).
           05  COVO-SETTLEMENT-DATE       PIC 9(8).
           05  COVO-SETTLEMENT-DATE-R REDEFINES COVO-SETTLEMENT-DATE.
               10  COVO-YYYY  PIC 9(4).
               10  COVO-MM    PIC 99.
               10  COVO-DD    PIC 99.
           05  COVO-LINE-COUNT            PIC S9(9) COMP.
           05  COVO-APPROVED-FLAG         PIC X.
           05  COVO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COVO-CARGO-CLASS           PIC X(4).
           05  COVO-EXPIRY-DATE           PIC 9(8).
           05  COVO-EXPIRY-DATE-R REDEFINES COVO-EXPIRY-DATE.
               10  COVO-YYYY  PIC 9(4).
               10  COVO-MM    PIC 99.
               10  COVO-DD    PIC 99.
           05  COVO-FILLER          PIC X(34).
