      * ==================================================================
      * COPYBOOK : COVH06ZU - NORDIC1HULL COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVH06ZU.
           05  COVH-REC-TYPE        PIC X(2).
           05  COVH-COVERAGE-NO           PIC X(12).
           05  COVH-HULL-REF              PIC X(16).
           05  COVH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COVH-CREATED-TS            PIC X(26).
           05  COVH-APPROVED-FLAG         PIC X.
           05  COVH-CARGO-CLASS           PIC X(4).
           05  COVH-STATUS-CODE           PIC X(3).
           05  COVH-FILLER          PIC X(34).
