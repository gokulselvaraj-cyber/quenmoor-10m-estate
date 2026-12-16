      * ==================================================================
      * COPYBOOK : CONC01PC - AMER CARGO CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONC01PC.
           05  CONC-REC-TYPE        PIC X(2).
           05  CONC-CONDITION-NO          PIC X(12).
           05  CONC-CARGO-REF             PIC X(10).
           05  CONC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONC-QUANTITY              PIC S9(9) COMP.
           05  CONC-CARGO-CLASS           PIC X(4).
           05  CONC-COUNTRY-CODE          PIC X(2).
           05  CONC-PERIL-CODE            PIC X(4).
           05  CONC-PORT-OF-DISCHARGE     PIC X(5).
           05  CONC-INSURED-NAME          PIC X(60).
           05  CONC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONC-SURVEYOR-REF          PIC X(12).
           05  CONC-UPDATED-TS            PIC X(26).
           05  CONC-FILLER          PIC X(16).
