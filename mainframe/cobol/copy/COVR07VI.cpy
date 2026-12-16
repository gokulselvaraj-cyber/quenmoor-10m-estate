      * ==================================================================
      * COPYBOOK : COVR07VI - GULF1REINSURANCE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVR07VI.
           05  COVR-REC-TYPE        PIC X(2).
           05  COVR-COVERAGE-NO           PIC X(12).
           05  COVR-REINSURANCE-REF       PIC X(10).
           05  COVR-TREATY-REF            PIC X(12).
           05  COVR-VOYAGE-REF            PIC X(16).
           05  COVR-BROKER-REF            PIC X(14).
           05  COVR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVR-REMARKS               PIC X(120).
           05  COVR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVR-CARGO-CLASS           PIC X(4).
           05  COVR-EFFECTIVE-DATE        PIC 9(8).
           05  COVR-EFFECTIVE-DATE-R REDEFINES COVR-EFFECTIVE-DATE.
               10  COVR-YYYY  PIC 9(4).
               10  COVR-MM    PIC 99.
               10  COVR-DD    PIC 99.
           05  COVR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COVR-PORT-OF-DISCHARGE     PIC X(5).
           05  COVR-COUNTRY-CODE          PIC X(2).
           05  COVR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVR-FILLER          PIC X(22).
