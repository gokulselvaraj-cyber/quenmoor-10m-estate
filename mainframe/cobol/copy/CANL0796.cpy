      * ==================================================================
      * COPYBOOK : CANL0796 - IBERIA1LIABILITY CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANL0796.
           05  CANL-REC-TYPE        PIC X(2).
           05  CANL-CANCELLATION-NO       PIC X(12).
           05  CANL-LIABILITY-REF         PIC X(12).
           05  CANL-VESSEL-NAME           PIC X(40).
           05  CANL-CARGO-CLASS           PIC X(4).
           05  CANL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANL-PERIL-CODE            PIC X(4).
           05  CANL-INSURED-NAME          PIC X(60).
           05  CANL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANL-TREATY-REF            PIC X(12).
           05  CANL-QUANTITY              PIC S9(9) COMP.
           05  CANL-FILLER          PIC X(34).
