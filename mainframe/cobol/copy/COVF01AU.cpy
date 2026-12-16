      * ==================================================================
      * COPYBOOK : COVF01AU - APAC FLEET COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVF01AU.
           05  COVF-REC-TYPE        PIC X(2).
           05  COVF-COVERAGE-NO           PIC X(12).
           05  COVF-FLEET-REF             PIC X(12).
           05  COVF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVF-CONTACT-EMAIL         PIC X(80).
           05  COVF-STATUS-CODE           PIC X(3).
           05  COVF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVF-BROKER-REF            PIC X(14).
           05  COVF-QUANTITY              PIC S9(9) COMP.
           05  COVF-PORT-OF-LOADING       PIC X(5).
           05  COVF-FILLER          PIC X(22).
