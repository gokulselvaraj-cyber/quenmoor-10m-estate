      * ==================================================================
      * COPYBOOK : COVF03IU - GULF FLEET COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVF03IU.
           05  COVF-REC-TYPE        PIC X(2).
           05  COVF-COVERAGE-NO           PIC X(12).
           05  COVF-FLEET-REF             PIC X(16).
           05  COVF-CREATED-BY            PIC X(12).
           05  COVF-BROKER-REF            PIC X(14).
           05  COVF-LIEN-FLAG             PIC X.
           05  COVF-TREATY-REF            PIC X(12).
           05  COVF-CONTACT-EMAIL         PIC X(80).
           05  COVF-VOYAGE-REF            PIC X(16).
           05  COVF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COVF-COUNTRY-CODE          PIC X(2).
           05  COVF-FILLER          PIC X(22).
