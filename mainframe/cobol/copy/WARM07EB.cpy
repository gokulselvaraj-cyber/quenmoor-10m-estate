      * ==================================================================
      * COPYBOOK : WARM07EB - IBERIA1MARINE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARM07EB.
           05  WARM-REC-TYPE        PIC X(2).
           05  WARM-WARRANTY-NO           PIC X(12).
           05  WARM-MARINE-REF            PIC X(16).
           05  WARM-CARGO-CLASS           PIC X(4).
           05  WARM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARM-PORT-OF-LOADING       PIC X(5).
           05  WARM-SETTLEMENT-DATE       PIC 9(8).
           05  WARM-SETTLEMENT-DATE-R REDEFINES WARM-SETTLEMENT-DATE.
               10  WARM-YYYY  PIC 9(4).
               10  WARM-MM    PIC 99.
               10  WARM-DD    PIC 99.
           05  WARM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARM-CANCELLED-FLAG        PIC X.
           05  WARM-LINE-COUNT            PIC S9(9) COMP.
           05  WARM-SURVEYOR-REF          PIC X(12).
           05  WARM-PRIORITY              PIC S9(9) COMP.
           05  WARM-FILLER          PIC X(27).
