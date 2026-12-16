      * ==================================================================
      * COPYBOOK : COVS02OU - NORDIC STORAGE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVS02OU.
           05  COVS-REC-TYPE        PIC X(2).
           05  COVS-COVERAGE-NO           PIC X(12).
           05  COVS-STORAGE-REF           PIC X(12).
           05  COVS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVS-PORT-OF-DISCHARGE     PIC X(5).
           05  COVS-VOYAGE-REF            PIC X(16).
           05  COVS-CANCELLED-FLAG        PIC X.
           05  COVS-REMARKS               PIC X(120).
           05  COVS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVS-CONTACT-EMAIL         PIC X(80).
           05  COVS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVS-FILLER          PIC X(22).
