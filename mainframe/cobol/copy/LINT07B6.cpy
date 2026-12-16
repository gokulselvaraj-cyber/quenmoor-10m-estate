      * ==================================================================
      * COPYBOOK : LINT07B6 - IBERIA1TRANSIT LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINT07B6.
           05  LINT-REC-TYPE        PIC X(2).
           05  LINT-LINESLIP-NO           PIC X(12).
           05  LINT-TRANSIT-REF           PIC X(12).
           05  LINT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINT-PORT-OF-LOADING       PIC X(5).
           05  LINT-CREATED-TS            PIC X(26).
           05  LINT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINT-VOYAGE-REF            PIC X(16).
           05  LINT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINT-CURRENCY-CODE         PIC X(3).
           05  LINT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINT-UPDATED-TS            PIC X(26).
           05  LINT-APPROVED-FLAG         PIC X.
           05  LINT-FILLER          PIC X(34).
