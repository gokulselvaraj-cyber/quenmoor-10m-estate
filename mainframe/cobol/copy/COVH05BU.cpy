      * ==================================================================
      * COPYBOOK : COVH05BU - EMEA1HULL COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVH05BU.
           05  COVH-REC-TYPE        PIC X(2).
           05  COVH-COVERAGE-NO           PIC X(12).
           05  COVH-HULL-REF              PIC X(12).
           05  COVH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVH-TREATY-REF            PIC X(12).
           05  COVH-REMARKS               PIC X(120).
           05  COVH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVH-CREATED-TS            PIC X(26).
           05  COVH-EXPIRY-DATE           PIC 9(8).
           05  COVH-EXPIRY-DATE-R REDEFINES COVH-EXPIRY-DATE.
               10  COVH-YYYY  PIC 9(4).
               10  COVH-MM    PIC 99.
               10  COVH-DD    PIC 99.
           05  COVH-CARGO-CLASS           PIC X(4).
           05  COVH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVH-BROKER-REF            PIC X(14).
           05  COVH-FILLER          PIC X(34).
