      * ==================================================================
      * COPYBOOK : TARM023T - AMER MARINE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARM023T.
           05  TARM-REC-TYPE        PIC X(2).
           05  TARM-TARIFF-NO             PIC X(12).
           05  TARM-MARINE-REF            PIC X(16).
           05  TARM-REMARKS               PIC X(120).
           05  TARM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARM-UPDATED-TS            PIC X(26).
           05  TARM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARM-PRIORITY              PIC S9(9) COMP.
           05  TARM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARM-CARGO-CLASS           PIC X(4).
           05  TARM-FILLER          PIC X(33).
