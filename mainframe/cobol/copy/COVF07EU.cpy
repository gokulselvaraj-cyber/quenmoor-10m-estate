      * ==================================================================
      * COPYBOOK : COVF07EU - IBERIA1FLEET COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVF07EU.
           05  COVF-REC-TYPE        PIC X(2).
           05  COVF-COVERAGE-NO           PIC X(12).
           05  COVF-FLEET-REF             PIC X(16).
           05  COVF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVF-PRIORITY              PIC S9(9) COMP.
           05  COVF-CONTACT-EMAIL         PIC X(80).
           05  COVF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVF-CURRENCY-CODE         PIC X(3).
           05  COVF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVF-BROKER-REF            PIC X(14).
           05  COVF-APPROVED-FLAG         PIC X.
           05  COVF-CANCELLED-FLAG        PIC X.
           05  COVF-UPDATED-TS            PIC X(26).
           05  COVF-FILLER          PIC X(22).
