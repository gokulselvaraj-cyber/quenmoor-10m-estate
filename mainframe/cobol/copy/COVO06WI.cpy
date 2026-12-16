      * ==================================================================
      * COPYBOOK : COVO06WI - NORDIC1OFFSHORE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVO06WI.
           05  COVO-REC-TYPE        PIC X(2).
           05  COVO-COVERAGE-NO           PIC X(12).
           05  COVO-OFFSHORE-REF          PIC X(12).
           05  COVO-QUANTITY              PIC S9(9) COMP.
           05  COVO-CARGO-CLASS           PIC X(4).
           05  COVO-APPROVED-FLAG         PIC X.
           05  COVO-UPDATED-TS            PIC X(26).
           05  COVO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVO-PERIL-CODE            PIC X(4).
           05  COVO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COVO-SETTLEMENT-DATE       PIC 9(8).
           05  COVO-SETTLEMENT-DATE-R REDEFINES COVO-SETTLEMENT-DATE.
               10  COVO-YYYY  PIC 9(4).
               10  COVO-MM    PIC 99.
               10  COVO-DD    PIC 99.
           05  COVO-TREATY-REF            PIC X(12).
           05  COVO-CURRENCY-CODE         PIC X(3).
           05  COVO-CREATED-BY            PIC X(12).
           05  COVO-LINE-COUNT            PIC S9(9) COMP.
           05  COVO-FILLER          PIC X(34).
