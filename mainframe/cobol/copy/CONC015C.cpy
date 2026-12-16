      * ==================================================================
      * COPYBOOK : CONC015C - APAC CARGO CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONC015C.
           05  CONC-REC-TYPE        PIC X(2).
           05  CONC-CONDITION-NO          PIC X(12).
           05  CONC-CARGO-REF             PIC X(10).
           05  CONC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONC-LINE-COUNT            PIC S9(9) COMP.
           05  CONC-REMARKS               PIC X(120).
           05  CONC-CANCELLED-FLAG        PIC X.
           05  CONC-UPDATED-TS            PIC X(26).
           05  CONC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONC-PORT-OF-LOADING       PIC X(5).
           05  CONC-FILLER          PIC X(16).
