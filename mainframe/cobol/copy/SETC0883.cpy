      * ==================================================================
      * COPYBOOK : SETC0883 - GULF1CARGO SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETC0883.
           05  SETC-REC-TYPE        PIC X(2).
           05  SETC-SETTLEMENT-NO         PIC X(12).
           05  SETC-CARGO-REF             PIC X(10).
           05  SETC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETC-INSURED-NAME          PIC X(60).
           05  SETC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETC-LIEN-FLAG             PIC X.
           05  SETC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETC-COUNTRY-CODE          PIC X(2).
           05  SETC-FILLER          PIC X(19).
