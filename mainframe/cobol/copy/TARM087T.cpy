      * ==================================================================
      * COPYBOOK : TARM087T - GULF1MARINE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARM087T.
           05  TARM-REC-TYPE        PIC X(2).
           05  TARM-TARIFF-NO             PIC X(12).
           05  TARM-MARINE-REF            PIC X(10).
           05  TARM-CARGO-CLASS           PIC X(4).
           05  TARM-QUANTITY              PIC S9(9) COMP.
           05  TARM-COUNTRY-CODE          PIC X(2).
           05  TARM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARM-SURVEYOR-REF          PIC X(12).
           05  TARM-APPROVED-FLAG         PIC X.
           05  TARM-BROKER-REF            PIC X(14).
           05  TARM-FILLER          PIC X(33).
