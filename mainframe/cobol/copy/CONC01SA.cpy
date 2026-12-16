      * ==================================================================
      * COPYBOOK : CONC01SA - AMER CARGO CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONC01SA.
           05  CONC-REC-TYPE        PIC X(2).
           05  CONC-CONTAINER-NO          PIC X(12).
           05  CONC-CARGO-REF             PIC X(10).
           05  CONC-CURRENCY-CODE         PIC X(3).
           05  CONC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONC-REMARKS               PIC X(120).
           05  CONC-INSURED-NAME          PIC X(60).
           05  CONC-COUNTRY-CODE          PIC X(2).
           05  CONC-CREATED-TS            PIC X(26).
           05  CONC-BROKER-REF            PIC X(14).
           05  CONC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONC-UPDATED-TS            PIC X(26).
           05  CONC-CREATED-BY            PIC X(12).
           05  CONC-FILLER          PIC X(26).
