      * ==================================================================
      * COPYBOOK : COVR07BI - IBERIA1REINSURANCE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVR07BI.
           05  COVR-REC-TYPE        PIC X(2).
           05  COVR-COVERAGE-NO           PIC X(12).
           05  COVR-REINSURANCE-REF       PIC X(12).
           05  COVR-PERIL-CODE            PIC X(4).
           05  COVR-PRIORITY              PIC S9(9) COMP.
           05  COVR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVR-CREATED-TS            PIC X(26).
           05  COVR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVR-LIEN-FLAG             PIC X.
           05  COVR-SURVEYOR-REF          PIC X(12).
           05  COVR-EXPIRY-DATE           PIC 9(8).
           05  COVR-EXPIRY-DATE-R REDEFINES COVR-EXPIRY-DATE.
               10  COVR-YYYY  PIC 9(4).
               10  COVR-MM    PIC 99.
               10  COVR-DD    PIC 99.
           05  COVR-FILLER          PIC X(22).
