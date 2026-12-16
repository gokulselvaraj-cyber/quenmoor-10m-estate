      * ==================================================================
      * COPYBOOK : COVS06KU - AMER1STORAGE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVS06KU.
           05  COVS-REC-TYPE        PIC X(2).
           05  COVS-COVERAGE-NO           PIC X(12).
           05  COVS-STORAGE-REF           PIC X(16).
           05  COVS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVS-CURRENCY-CODE         PIC X(3).
           05  COVS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVS-CREATED-TS            PIC X(26).
           05  COVS-PERIL-CODE            PIC X(4).
           05  COVS-TREATY-REF            PIC X(12).
           05  COVS-CONTACT-EMAIL         PIC X(80).
           05  COVS-BROKER-REF            PIC X(14).
           05  COVS-REMARKS               PIC X(120).
           05  COVS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVS-FILLER          PIC X(22).
