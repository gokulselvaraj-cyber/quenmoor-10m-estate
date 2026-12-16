      * ==================================================================
      * COPYBOOK : COVF042U - BALTIC FLEET COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVF042U.
           05  COVF-REC-TYPE        PIC X(2).
           05  COVF-COVERAGE-NO           PIC X(12).
           05  COVF-FLEET-REF             PIC X(16).
           05  COVF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVF-SURVEYOR-REF          PIC X(12).
           05  COVF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVF-PERIL-CODE            PIC X(4).
           05  COVF-PRIORITY              PIC S9(9) COMP.
           05  COVF-TREATY-REF            PIC X(12).
           05  COVF-LIEN-FLAG             PIC X.
           05  COVF-CANCELLED-FLAG        PIC X.
           05  COVF-FILLER          PIC X(22).
