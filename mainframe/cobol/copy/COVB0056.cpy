      * ==================================================================
      * COPYBOOK : COVB0056 - BROKER COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVB0056.
           05  COVB-REC-TYPE        PIC X(2).
           05  COVB-COVERAGE-NO           PIC X(12).
           05  COVB-BROKER-REF            PIC X(16).
           05  COVB-CREATED-BY            PIC X(12).
           05  COVB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVB-EXPIRY-DATE           PIC 9(8).
           05  COVB-EXPIRY-DATE-R REDEFINES COVB-EXPIRY-DATE.
               10  COVB-YYYY  PIC 9(4).
               10  COVB-MM    PIC 99.
               10  COVB-DD    PIC 99.
           05  COVB-CARGO-CLASS           PIC X(4).
           05  COVB-CANCELLED-FLAG        PIC X.
           05  COVB-PORT-OF-DISCHARGE     PIC X(5).
           05  COVB-EFFECTIVE-DATE        PIC 9(8).
           05  COVB-EFFECTIVE-DATE-R REDEFINES COVB-EFFECTIVE-DATE.
               10  COVB-YYYY  PIC 9(4).
               10  COVB-MM    PIC 99.
               10  COVB-DD    PIC 99.
           05  COVB-REMARKS               PIC X(120).
           05  COVB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVB-TREATY-REF            PIC X(12).
           05  COVB-QUANTITY              PIC S9(9) COMP.
           05  COVB-APPROVED-FLAG         PIC X.
           05  COVB-FILLER          PIC X(34).
