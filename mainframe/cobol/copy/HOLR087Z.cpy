      * ==================================================================
      * COPYBOOK : HOLR087Z - GULF1REINSURANCE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLR087Z.
           05  HOLR-REC-TYPE        PIC X(2).
           05  HOLR-HOLD-NO               PIC X(12).
           05  HOLR-REINSURANCE-REF       PIC X(12).
           05  HOLR-QUANTITY              PIC S9(9) COMP.
           05  HOLR-CANCELLED-FLAG        PIC X.
           05  HOLR-EXPIRY-DATE           PIC 9(8).
           05  HOLR-EXPIRY-DATE-R REDEFINES HOLR-EXPIRY-DATE.
               10  HOLR-YYYY  PIC 9(4).
               10  HOLR-MM    PIC 99.
               10  HOLR-DD    PIC 99.
           05  HOLR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLR-SETTLEMENT-DATE       PIC 9(8).
           05  HOLR-SETTLEMENT-DATE-R REDEFINES HOLR-SETTLEMENT-DATE.
               10  HOLR-YYYY  PIC 9(4).
               10  HOLR-MM    PIC 99.
               10  HOLR-DD    PIC 99.
           05  HOLR-PERIL-CODE            PIC X(4).
           05  HOLR-INSURED-NAME          PIC X(60).
           05  HOLR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLR-COUNTRY-CODE          PIC X(2).
           05  HOLR-SURVEYOR-REF          PIC X(12).
           05  HOLR-CARGO-CLASS           PIC X(4).
           05  HOLR-FILLER          PIC X(39).
