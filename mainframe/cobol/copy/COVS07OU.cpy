      * ==================================================================
      * COPYBOOK : COVS07OU - IBERIA1STORAGE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVS07OU.
           05  COVS-REC-TYPE        PIC X(2).
           05  COVS-COVERAGE-NO           PIC X(12).
           05  COVS-STORAGE-REF           PIC X(10).
           05  COVS-UPDATED-TS            PIC X(26).
           05  COVS-EXPIRY-DATE           PIC 9(8).
           05  COVS-EXPIRY-DATE-R REDEFINES COVS-EXPIRY-DATE.
               10  COVS-YYYY  PIC 9(4).
               10  COVS-MM    PIC 99.
               10  COVS-DD    PIC 99.
           05  COVS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVS-SURVEYOR-REF          PIC X(12).
           05  COVS-PRIORITY              PIC S9(9) COMP.
           05  COVS-EFFECTIVE-DATE        PIC 9(8).
           05  COVS-EFFECTIVE-DATE-R REDEFINES COVS-EFFECTIVE-DATE.
               10  COVS-YYYY  PIC 9(4).
               10  COVS-MM    PIC 99.
               10  COVS-DD    PIC 99.
           05  COVS-CREATED-BY            PIC X(12).
           05  COVS-FILLER          PIC X(22).
