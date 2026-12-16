      * ==================================================================
      * COPYBOOK : COVM03PI - GULF MARINE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVM03PI.
           05  COVM-REC-TYPE        PIC X(2).
           05  COVM-COVERAGE-NO           PIC X(12).
           05  COVM-MARINE-REF            PIC X(10).
           05  COVM-SURVEYOR-REF          PIC X(12).
           05  COVM-LIEN-FLAG             PIC X.
           05  COVM-CREATED-BY            PIC X(12).
           05  COVM-CANCELLED-FLAG        PIC X.
           05  COVM-INSURED-NAME          PIC X(60).
           05  COVM-PORT-OF-DISCHARGE     PIC X(5).
           05  COVM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVM-LINE-COUNT            PIC S9(9) COMP.
           05  COVM-PRIORITY              PIC S9(9) COMP.
           05  COVM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVM-REMARKS               PIC X(120).
           05  COVM-TREATY-REF            PIC X(12).
           05  COVM-FILLER          PIC X(22).
