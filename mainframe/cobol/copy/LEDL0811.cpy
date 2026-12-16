      * ==================================================================
      * COPYBOOK : LEDL0811 - GULF1LIABILITY LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDL0811.
           05  LEDL-REC-TYPE        PIC X(2).
           05  LEDL-LEDGER-NO             PIC X(12).
           05  LEDL-LIABILITY-REF         PIC X(10).
           05  LEDL-CARGO-CLASS           PIC X(4).
           05  LEDL-APPROVED-FLAG         PIC X.
           05  LEDL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDL-PERIL-CODE            PIC X(4).
           05  LEDL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDL-FILLER          PIC X(29).
