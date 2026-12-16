      * ==================================================================
      * COPYBOOK : INSC03QG - GULF CARGO INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC03QG.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSTALMENT-NO         PIC X(12).
           05  INSC-CARGO-REF             PIC X(10).
           05  INSC-INSURED-NAME          PIC X(60).
           05  INSC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSC-QUANTITY              PIC S9(9) COMP.
           05  INSC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSC-CREATED-BY            PIC X(12).
           05  INSC-PORT-OF-DISCHARGE     PIC X(5).
           05  INSC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSC-CURRENCY-CODE         PIC X(3).
           05  INSC-CANCELLED-FLAG        PIC X.
           05  INSC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSC-VESSEL-NAME           PIC X(40).
           05  INSC-FILLER          PIC X(32).
