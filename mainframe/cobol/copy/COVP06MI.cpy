      * ==================================================================
      * COPYBOOK : COVP06MI - AMER1PROJECT COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVP06MI.
           05  COVP-REC-TYPE        PIC X(2).
           05  COVP-COVERAGE-NO           PIC X(12).
           05  COVP-PROJECT-REF           PIC X(16).
           05  COVP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COVP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVP-INSURED-NAME          PIC X(60).
           05  COVP-PERIL-CODE            PIC X(4).
           05  COVP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVP-LIEN-FLAG             PIC X.
           05  COVP-FILLER          PIC X(34).
