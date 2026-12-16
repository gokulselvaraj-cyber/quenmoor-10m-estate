      * ==================================================================
      * COPYBOOK : COVF02YU - IBERIA FLEET COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVF02YU.
           05  COVF-REC-TYPE        PIC X(2).
           05  COVF-COVERAGE-NO           PIC X(12).
           05  COVF-FLEET-REF             PIC X(10).
           05  COVF-VOYAGE-REF            PIC X(16).
           05  COVF-CONTACT-EMAIL         PIC X(80).
           05  COVF-PORT-OF-LOADING       PIC X(5).
           05  COVF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVF-INSURED-NAME          PIC X(60).
           05  COVF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COVF-TREATY-REF            PIC X(12).
           05  COVF-SETTLEMENT-DATE       PIC 9(8).
           05  COVF-SETTLEMENT-DATE-R REDEFINES COVF-SETTLEMENT-DATE.
               10  COVF-YYYY  PIC 9(4).
               10  COVF-MM    PIC 99.
               10  COVF-DD    PIC 99.
           05  COVF-PRIORITY              PIC S9(9) COMP.
           05  COVF-LIEN-FLAG             PIC X.
           05  COVF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVF-FILLER          PIC X(22).
