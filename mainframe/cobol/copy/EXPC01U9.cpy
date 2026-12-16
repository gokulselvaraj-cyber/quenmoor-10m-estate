      * ==================================================================
      * COPYBOOK : EXPC01U9 - AMER CARGO EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPC01U9.
           05  EXPC-REC-TYPE        PIC X(2).
           05  EXPC-EXPOSURE-NO           PIC X(12).
           05  EXPC-CARGO-REF             PIC X(16).
           05  EXPC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPC-CREATED-BY            PIC X(12).
           05  EXPC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPC-CURRENCY-CODE         PIC X(3).
           05  EXPC-APPROVED-FLAG         PIC X.
           05  EXPC-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPC-FILLER          PIC X(25).
