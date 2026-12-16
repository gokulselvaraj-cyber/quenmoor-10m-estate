      * ==================================================================
      * COPYBOOK : COVF05QU - APAC1FLEET COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVF05QU.
           05  COVF-REC-TYPE        PIC X(2).
           05  COVF-COVERAGE-NO           PIC X(12).
           05  COVF-FLEET-REF             PIC X(12).
           05  COVF-VOYAGE-REF            PIC X(16).
           05  COVF-PORT-OF-DISCHARGE     PIC X(5).
           05  COVF-QUANTITY              PIC S9(9) COMP.
           05  COVF-PORT-OF-LOADING       PIC X(5).
           05  COVF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVF-CANCELLED-FLAG        PIC X.
           05  COVF-CREATED-TS            PIC X(26).
           05  COVF-CREATED-BY            PIC X(12).
           05  COVF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVF-REMARKS               PIC X(120).
           05  COVF-LIEN-FLAG             PIC X.
           05  COVF-APPROVED-FLAG         PIC X.
           05  COVF-FILLER          PIC X(22).
