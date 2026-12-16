      * ==================================================================
      * COPYBOOK : COVS04CU - BALTIC STORAGE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVS04CU.
           05  COVS-REC-TYPE        PIC X(2).
           05  COVS-COVERAGE-NO           PIC X(12).
           05  COVS-STORAGE-REF           PIC X(10).
           05  COVS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVS-CANCELLED-FLAG        PIC X.
           05  COVS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COVS-EFFECTIVE-DATE        PIC 9(8).
           05  COVS-EFFECTIVE-DATE-R REDEFINES COVS-EFFECTIVE-DATE.
               10  COVS-YYYY  PIC 9(4).
               10  COVS-MM    PIC 99.
               10  COVS-DD    PIC 99.
           05  COVS-CARGO-CLASS           PIC X(4).
           05  COVS-CURRENCY-CODE         PIC X(3).
           05  COVS-VOYAGE-REF            PIC X(16).
           05  COVS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVS-COUNTRY-CODE          PIC X(2).
           05  COVS-FILLER          PIC X(22).
