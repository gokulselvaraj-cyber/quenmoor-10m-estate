      * ==================================================================
      * COPYBOOK : COVM07LI - IBERIA1MARINE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVM07LI.
           05  COVM-REC-TYPE        PIC X(2).
           05  COVM-COVERAGE-NO           PIC X(12).
           05  COVM-MARINE-REF            PIC X(16).
           05  COVM-PORT-OF-LOADING       PIC X(5).
           05  COVM-INSURED-NAME          PIC X(60).
           05  COVM-STATUS-CODE           PIC X(3).
           05  COVM-VOYAGE-REF            PIC X(16).
           05  COVM-CANCELLED-FLAG        PIC X.
           05  COVM-PORT-OF-DISCHARGE     PIC X(5).
           05  COVM-CREATED-BY            PIC X(12).
           05  COVM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVM-FILLER          PIC X(22).
