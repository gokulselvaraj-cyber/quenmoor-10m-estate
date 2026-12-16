      * ==================================================================
      * COPYBOOK : COVP01MI - APAC PROJECT COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVP01MI.
           05  COVP-REC-TYPE        PIC X(2).
           05  COVP-COVERAGE-NO           PIC X(12).
           05  COVP-PROJECT-REF           PIC X(12).
           05  COVP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVP-LINE-COUNT            PIC S9(9) COMP.
           05  COVP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVP-PORT-OF-DISCHARGE     PIC X(5).
           05  COVP-CANCELLED-FLAG        PIC X.
           05  COVP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVP-PRIORITY              PIC S9(9) COMP.
           05  COVP-LIEN-FLAG             PIC X.
           05  COVP-REMARKS               PIC X(120).
           05  COVP-APPROVED-FLAG         PIC X.
           05  COVP-FILLER          PIC X(34).
