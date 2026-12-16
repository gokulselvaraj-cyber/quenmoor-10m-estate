      * ==================================================================
      * COPYBOOK : CESL07RV - IBERIA1LIABILITY CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESL07RV.
           05  CESL-REC-TYPE        PIC X(2).
           05  CESL-CESSION-NO            PIC X(12).
           05  CESL-LIABILITY-REF         PIC X(12).
           05  CESL-PERIL-CODE            PIC X(4).
           05  CESL-LINE-COUNT            PIC S9(9) COMP.
           05  CESL-CARGO-CLASS           PIC X(4).
           05  CESL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESL-QUANTITY              PIC S9(9) COMP.
           05  CESL-PORT-OF-DISCHARGE     PIC X(5).
           05  CESL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESL-COUNTRY-CODE          PIC X(2).
           05  CESL-FILLER          PIC X(35).
