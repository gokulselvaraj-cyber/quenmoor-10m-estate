      * ==================================================================
      * COPYBOOK : COVP062I - APAC1PROJECT COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVP062I.
           05  COVP-REC-TYPE        PIC X(2).
           05  COVP-COVERAGE-NO           PIC X(12).
           05  COVP-PROJECT-REF           PIC X(12).
           05  COVP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVP-LINE-COUNT            PIC S9(9) COMP.
           05  COVP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVP-QUANTITY              PIC S9(9) COMP.
           05  COVP-CANCELLED-FLAG        PIC X.
           05  COVP-VESSEL-NAME           PIC X(40).
           05  COVP-APPROVED-FLAG         PIC X.
           05  COVP-PORT-OF-DISCHARGE     PIC X(5).
           05  COVP-CREATED-BY            PIC X(12).
           05  COVP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COVP-FILLER          PIC X(34).
