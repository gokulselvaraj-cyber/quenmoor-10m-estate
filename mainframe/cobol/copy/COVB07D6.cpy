      * ==================================================================
      * COPYBOOK : COVB07D6 - IBERIA1BROKER COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVB07D6.
           05  COVB-REC-TYPE        PIC X(2).
           05  COVB-COVERAGE-NO           PIC X(12).
           05  COVB-BROKER-REF            PIC X(12).
           05  COVB-CREATED-TS            PIC X(26).
           05  COVB-INSURED-NAME          PIC X(60).
           05  COVB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVB-STATUS-CODE           PIC X(3).
           05  COVB-PORT-OF-DISCHARGE     PIC X(5).
           05  COVB-CURRENCY-CODE         PIC X(3).
           05  COVB-LINE-COUNT            PIC S9(9) COMP.
           05  COVB-PRIORITY              PIC S9(9) COMP.
           05  COVB-CANCELLED-FLAG        PIC X.
           05  COVB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVB-CREATED-BY            PIC X(12).
           05  COVB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVB-FILLER          PIC X(34).
