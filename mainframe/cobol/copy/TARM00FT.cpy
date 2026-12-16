      * ==================================================================
      * COPYBOOK : TARM00FT - MARINE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARM00FT.
           05  TARM-REC-TYPE        PIC X(2).
           05  TARM-TARIFF-NO             PIC X(12).
           05  TARM-MARINE-REF            PIC X(12).
           05  TARM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARM-CREATED-BY            PIC X(12).
           05  TARM-QUANTITY              PIC S9(9) COMP.
           05  TARM-REMARKS               PIC X(120).
           05  TARM-FILLER          PIC X(33).
