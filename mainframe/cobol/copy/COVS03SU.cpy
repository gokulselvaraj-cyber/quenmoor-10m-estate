      * ==================================================================
      * COPYBOOK : COVS03SU - GULF STORAGE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVS03SU.
           05  COVS-REC-TYPE        PIC X(2).
           05  COVS-COVERAGE-NO           PIC X(12).
           05  COVS-STORAGE-REF           PIC X(10).
           05  COVS-SURVEYOR-REF          PIC X(12).
           05  COVS-EFFECTIVE-DATE        PIC 9(8).
           05  COVS-EFFECTIVE-DATE-R REDEFINES COVS-EFFECTIVE-DATE.
               10  COVS-YYYY  PIC 9(4).
               10  COVS-MM    PIC 99.
               10  COVS-DD    PIC 99.
           05  COVS-CANCELLED-FLAG        PIC X.
           05  COVS-REMARKS               PIC X(120).
           05  COVS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVS-CREATED-BY            PIC X(12).
           05  COVS-LIEN-FLAG             PIC X.
           05  COVS-QUANTITY              PIC S9(9) COMP.
           05  COVS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVS-FILLER          PIC X(22).
