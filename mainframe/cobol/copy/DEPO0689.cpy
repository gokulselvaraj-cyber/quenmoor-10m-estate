      * ==================================================================
      * COPYBOOK : DEPO0689 - AMER1OFFSHORE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPO0689.
           05  DEPO-REC-TYPE        PIC X(2).
           05  DEPO-DEPOT-NO              PIC X(12).
           05  DEPO-OFFSHORE-REF          PIC X(16).
           05  DEPO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPO-QUANTITY              PIC S9(9) COMP.
           05  DEPO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPO-PRIORITY              PIC S9(9) COMP.
           05  DEPO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPO-UPDATED-TS            PIC X(26).
           05  DEPO-FILLER          PIC X(25).
