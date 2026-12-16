      * ==================================================================
      * COPYBOOK : COVS00GU - STORAGE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVS00GU.
           05  COVS-REC-TYPE        PIC X(2).
           05  COVS-COVERAGE-NO           PIC X(12).
           05  COVS-STORAGE-REF           PIC X(10).
           05  COVS-TREATY-REF            PIC X(12).
           05  COVS-VOYAGE-REF            PIC X(16).
           05  COVS-PERIL-CODE            PIC X(4).
           05  COVS-QUANTITY              PIC S9(9) COMP.
           05  COVS-LIEN-FLAG             PIC X.
           05  COVS-CONTACT-EMAIL         PIC X(80).
           05  COVS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVS-FILLER          PIC X(22).
