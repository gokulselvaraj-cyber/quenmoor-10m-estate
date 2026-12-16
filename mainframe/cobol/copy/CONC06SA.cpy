      * ==================================================================
      * COPYBOOK : CONC06SA - NORDIC1CARGO CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONC06SA.
           05  CONC-REC-TYPE        PIC X(2).
           05  CONC-CONTAINER-NO          PIC X(12).
           05  CONC-CARGO-REF             PIC X(10).
           05  CONC-TREATY-REF            PIC X(12).
           05  CONC-UPDATED-TS            PIC X(26).
           05  CONC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONC-SURVEYOR-REF          PIC X(12).
           05  CONC-INSURED-NAME          PIC X(60).
           05  CONC-CURRENCY-CODE         PIC X(3).
           05  CONC-FILLER          PIC X(26).
