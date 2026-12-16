      * ==================================================================
      * COPYBOOK : CLAO024P - AMER OFFSHORE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAO024P.
           05  CLAO-REC-TYPE        PIC X(2).
           05  CLAO-CLAIM-NO              PIC X(12).
           05  CLAO-OFFSHORE-REF          PIC X(10).
           05  CLAO-LINE-COUNT            PIC S9(9) COMP.
           05  CLAO-INSURED-NAME          PIC X(60).
           05  CLAO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAO-CREATED-TS            PIC X(26).
           05  CLAO-TREATY-REF            PIC X(12).
           05  CLAO-CARGO-CLASS           PIC X(4).
           05  CLAO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAO-CREATED-BY            PIC X(12).
           05  CLAO-FILLER          PIC X(17).
