      * ==================================================================
      * COPYBOOK : SLIO083H - GULF1OFFSHORE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIO083H.
           05  SLIO-REC-TYPE        PIC X(2).
           05  SLIO-SLIP-NO               PIC X(12).
           05  SLIO-OFFSHORE-REF          PIC X(10).
           05  SLIO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIO-UPDATED-TS            PIC X(26).
           05  SLIO-CARGO-CLASS           PIC X(4).
           05  SLIO-CREATED-TS            PIC X(26).
           05  SLIO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLIO-PRIORITY              PIC S9(9) COMP.
           05  SLIO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIO-CREATED-BY            PIC X(12).
           05  SLIO-FILLER          PIC X(21).
