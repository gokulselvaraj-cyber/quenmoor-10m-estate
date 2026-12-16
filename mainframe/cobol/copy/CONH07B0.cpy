      * ==================================================================
      * COPYBOOK : CONH07B0 - IBERIA1HULL CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONH07B0.
           05  CONH-REC-TYPE        PIC X(2).
           05  CONH-CONDITION-NO          PIC X(12).
           05  CONH-HULL-REF              PIC X(10).
           05  CONH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONH-PORT-OF-LOADING       PIC X(5).
           05  CONH-CANCELLED-FLAG        PIC X.
           05  CONH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONH-CARGO-CLASS           PIC X(4).
           05  CONH-CREATED-BY            PIC X(12).
           05  CONH-APPROVED-FLAG         PIC X.
           05  CONH-SETTLEMENT-DATE       PIC 9(8).
           05  CONH-SETTLEMENT-DATE-R REDEFINES CONH-SETTLEMENT-DATE.
               10  CONH-YYYY  PIC 9(4).
               10  CONH-MM    PIC 99.
               10  CONH-DD    PIC 99.
           05  CONH-LINE-COUNT            PIC S9(9) COMP.
           05  CONH-VESSEL-NAME           PIC X(40).
           05  CONH-FILLER          PIC X(28).
