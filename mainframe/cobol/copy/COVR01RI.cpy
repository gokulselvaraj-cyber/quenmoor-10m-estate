      * ==================================================================
      * COPYBOOK : COVR01RI - AMER REINSURANCE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVR01RI.
           05  COVR-REC-TYPE        PIC X(2).
           05  COVR-COVERAGE-NO           PIC X(12).
           05  COVR-REINSURANCE-REF       PIC X(10).
           05  COVR-REMARKS               PIC X(120).
           05  COVR-QUANTITY              PIC S9(9) COMP.
           05  COVR-TREATY-REF            PIC X(12).
           05  COVR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVR-PERIL-CODE            PIC X(4).
           05  COVR-BROKER-REF            PIC X(14).
           05  COVR-VESSEL-NAME           PIC X(40).
           05  COVR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVR-PORT-OF-LOADING       PIC X(5).
           05  COVR-FILLER          PIC X(22).
