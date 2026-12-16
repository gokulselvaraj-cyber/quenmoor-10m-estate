      * ==================================================================
      * COPYBOOK : COVT04HU - LEVANT TRANSIT COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVT04HU.
           05  COVT-REC-TYPE        PIC X(2).
           05  COVT-COVERAGE-NO           PIC X(12).
           05  COVT-TRANSIT-REF           PIC X(16).
           05  COVT-PERIL-CODE            PIC X(4).
           05  COVT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVT-TREATY-REF            PIC X(12).
           05  COVT-PORT-OF-DISCHARGE     PIC X(5).
           05  COVT-CREATED-BY            PIC X(12).
           05  COVT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVT-CURRENCY-CODE         PIC X(3).
           05  COVT-CREATED-TS            PIC X(26).
           05  COVT-FILLER          PIC X(34).
