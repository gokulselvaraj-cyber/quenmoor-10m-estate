      * ==================================================================
      * COPYBOOK : COVR00NI - EMEA REINSURANCE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVR00NI.
           05  COVR-REC-TYPE        PIC X(2).
           05  COVR-COVERAGE-NO           PIC X(12).
           05  COVR-REINSURANCE-REF       PIC X(16).
           05  COVR-REMARKS               PIC X(120).
           05  COVR-PRIORITY              PIC S9(9) COMP.
           05  COVR-SETTLEMENT-DATE       PIC 9(8).
           05  COVR-SETTLEMENT-DATE-R REDEFINES COVR-SETTLEMENT-DATE.
               10  COVR-YYYY  PIC 9(4).
               10  COVR-MM    PIC 99.
               10  COVR-DD    PIC 99.
           05  COVR-CREATED-BY            PIC X(12).
           05  COVR-BROKER-REF            PIC X(14).
           05  COVR-QUANTITY              PIC S9(9) COMP.
           05  COVR-PORT-OF-LOADING       PIC X(5).
           05  COVR-SURVEYOR-REF          PIC X(12).
           05  COVR-FILLER          PIC X(22).
