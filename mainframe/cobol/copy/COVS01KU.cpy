      * ==================================================================
      * COPYBOOK : COVS01KU - APAC STORAGE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVS01KU.
           05  COVS-REC-TYPE        PIC X(2).
           05  COVS-COVERAGE-NO           PIC X(12).
           05  COVS-STORAGE-REF           PIC X(12).
           05  COVS-TREATY-REF            PIC X(12).
           05  COVS-LIEN-FLAG             PIC X.
           05  COVS-VESSEL-NAME           PIC X(40).
           05  COVS-CREATED-TS            PIC X(26).
           05  COVS-CREATED-BY            PIC X(12).
           05  COVS-PRIORITY              PIC S9(9) COMP.
           05  COVS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COVS-SETTLEMENT-DATE       PIC 9(8).
           05  COVS-SETTLEMENT-DATE-R REDEFINES COVS-SETTLEMENT-DATE.
               10  COVS-YYYY  PIC 9(4).
               10  COVS-MM    PIC 99.
               10  COVS-DD    PIC 99.
           05  COVS-PORT-OF-LOADING       PIC X(5).
           05  COVS-FILLER          PIC X(22).
