      * ==================================================================
      * COPYBOOK : COVF06AU - AMER1FLEET COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVF06AU.
           05  COVF-REC-TYPE        PIC X(2).
           05  COVF-COVERAGE-NO           PIC X(12).
           05  COVF-FLEET-REF             PIC X(12).
           05  COVF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVF-TREATY-REF            PIC X(12).
           05  COVF-CONTACT-EMAIL         PIC X(80).
           05  COVF-CANCELLED-FLAG        PIC X.
           05  COVF-PORT-OF-LOADING       PIC X(5).
           05  COVF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVF-CREATED-TS            PIC X(26).
           05  COVF-FILLER          PIC X(22).
