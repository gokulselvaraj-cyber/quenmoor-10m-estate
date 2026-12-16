      * ==================================================================
      * COPYBOOK : TARM00ZT - EMEA MARINE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARM00ZT.
           05  TARM-REC-TYPE        PIC X(2).
           05  TARM-TARIFF-NO             PIC X(12).
           05  TARM-MARINE-REF            PIC X(12).
           05  TARM-TREATY-REF            PIC X(12).
           05  TARM-CREATED-BY            PIC X(12).
           05  TARM-CANCELLED-FLAG        PIC X.
           05  TARM-INSURED-NAME          PIC X(60).
           05  TARM-QUANTITY              PIC S9(9) COMP.
           05  TARM-CURRENCY-CODE         PIC X(3).
           05  TARM-CARGO-CLASS           PIC X(4).
           05  TARM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARM-FILLER          PIC X(33).
