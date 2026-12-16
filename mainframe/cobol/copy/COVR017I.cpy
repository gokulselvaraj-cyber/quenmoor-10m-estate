      * ==================================================================
      * COPYBOOK : COVR017I - APAC REINSURANCE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVR017I.
           05  COVR-REC-TYPE        PIC X(2).
           05  COVR-COVERAGE-NO           PIC X(12).
           05  COVR-REINSURANCE-REF       PIC X(16).
           05  COVR-PERIL-CODE            PIC X(4).
           05  COVR-PORT-OF-DISCHARGE     PIC X(5).
           05  COVR-COUNTRY-CODE          PIC X(2).
           05  COVR-SETTLEMENT-DATE       PIC 9(8).
           05  COVR-SETTLEMENT-DATE-R REDEFINES COVR-SETTLEMENT-DATE.
               10  COVR-YYYY  PIC 9(4).
               10  COVR-MM    PIC 99.
               10  COVR-DD    PIC 99.
           05  COVR-PORT-OF-LOADING       PIC X(5).
           05  COVR-INSURED-NAME          PIC X(60).
           05  COVR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVR-VOYAGE-REF            PIC X(16).
           05  COVR-EFFECTIVE-DATE        PIC 9(8).
           05  COVR-EFFECTIVE-DATE-R REDEFINES COVR-EFFECTIVE-DATE.
               10  COVR-YYYY  PIC 9(4).
               10  COVR-MM    PIC 99.
               10  COVR-DD    PIC 99.
           05  COVR-FILLER          PIC X(22).
