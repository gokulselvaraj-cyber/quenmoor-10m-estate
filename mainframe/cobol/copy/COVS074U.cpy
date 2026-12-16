      * ==================================================================
      * COPYBOOK : COVS074U - NORDIC1STORAGE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVS074U.
           05  COVS-REC-TYPE        PIC X(2).
           05  COVS-COVERAGE-NO           PIC X(12).
           05  COVS-STORAGE-REF           PIC X(10).
           05  COVS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVS-BROKER-REF            PIC X(14).
           05  COVS-SURVEYOR-REF          PIC X(12).
           05  COVS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVS-QUANTITY              PIC S9(9) COMP.
           05  COVS-REMARKS               PIC X(120).
           05  COVS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVS-CARGO-CLASS           PIC X(4).
           05  COVS-FILLER          PIC X(22).
