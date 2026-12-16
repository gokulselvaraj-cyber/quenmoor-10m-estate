      * ==================================================================
      * COPYBOOK : PORP00PE - EMEA PROJECT PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORP00PE.
           05  PORP-REC-TYPE        PIC X(2).
           05  PORP-PORT-NO               PIC X(12).
           05  PORP-PROJECT-REF           PIC X(10).
           05  PORP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORP-CARGO-CLASS           PIC X(4).
           05  PORP-REMARKS               PIC X(120).
           05  PORP-UPDATED-TS            PIC X(26).
           05  PORP-COUNTRY-CODE          PIC X(2).
           05  PORP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORP-CREATED-BY            PIC X(12).
           05  PORP-PORT-OF-DISCHARGE     PIC X(5).
           05  PORP-CREATED-TS            PIC X(26).
           05  PORP-FILLER          PIC X(18).
