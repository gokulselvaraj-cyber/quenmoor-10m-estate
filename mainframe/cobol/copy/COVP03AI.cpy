      * ==================================================================
      * COPYBOOK : COVP03AI - IBERIA PROJECT COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVP03AI.
           05  COVP-REC-TYPE        PIC X(2).
           05  COVP-COVERAGE-NO           PIC X(12).
           05  COVP-PROJECT-REF           PIC X(16).
           05  COVP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVP-CREATED-TS            PIC X(26).
           05  COVP-UPDATED-TS            PIC X(26).
           05  COVP-SURVEYOR-REF          PIC X(12).
           05  COVP-STATUS-CODE           PIC X(3).
           05  COVP-PORT-OF-DISCHARGE     PIC X(5).
           05  COVP-APPROVED-FLAG         PIC X.
           05  COVP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVP-PORT-OF-LOADING       PIC X(5).
           05  COVP-CREATED-BY            PIC X(12).
           05  COVP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVP-FILLER          PIC X(34).
