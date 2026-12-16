      * ==================================================================
      * COPYBOOK : CARH06D8 - AMER1HULL CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARH06D8.
           05  CARH-REC-TYPE        PIC X(2).
           05  CARH-CARRIER-NO            PIC X(12).
           05  CARH-HULL-REF              PIC X(10).
           05  CARH-INSURED-NAME          PIC X(60).
           05  CARH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARH-UPDATED-TS            PIC X(26).
           05  CARH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARH-CREATED-BY            PIC X(12).
           05  CARH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARH-QUANTITY              PIC S9(9) COMP.
           05  CARH-REMARKS               PIC X(120).
           05  CARH-FILLER          PIC X(36).
