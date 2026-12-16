      * ==================================================================
      * COPYBOOK : LIMM065E - AMER1MARINE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMM065E.
           05  LIMM-REC-TYPE        PIC X(2).
           05  LIMM-LIMIT-NO              PIC X(12).
           05  LIMM-MARINE-REF            PIC X(10).
           05  LIMM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMM-INSURED-NAME          PIC X(60).
           05  LIMM-LIEN-FLAG             PIC X.
           05  LIMM-CARGO-CLASS           PIC X(4).
           05  LIMM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIMM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMM-UPDATED-TS            PIC X(26).
           05  LIMM-PERIL-CODE            PIC X(4).
           05  LIMM-FILLER          PIC X(18).
