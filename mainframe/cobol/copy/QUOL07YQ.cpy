      * ==================================================================
      * COPYBOOK : QUOL07YQ - GULF1LIABILITY QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOL07YQ.
           05  QUOL-REC-TYPE        PIC X(2).
           05  QUOL-QUOTE-NO              PIC X(12).
           05  QUOL-LIABILITY-REF         PIC X(12).
           05  QUOL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOL-COUNTRY-CODE          PIC X(2).
           05  QUOL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOL-CANCELLED-FLAG        PIC X.
           05  QUOL-CARGO-CLASS           PIC X(4).
           05  QUOL-SURVEYOR-REF          PIC X(12).
           05  QUOL-CREATED-BY            PIC X(12).
           05  QUOL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOL-FILLER          PIC X(18).
