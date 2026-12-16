      * ==================================================================
      * COPYBOOK : TARB07ZH - GULF1BROKER TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARB07ZH.
           05  TARB-REC-TYPE        PIC X(2).
           05  TARB-TARIFF-NO             PIC X(12).
           05  TARB-BROKER-REF            PIC X(10).
           05  TARB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARB-CREATED-BY            PIC X(12).
           05  TARB-CARGO-CLASS           PIC X(4).
           05  TARB-CANCELLED-FLAG        PIC X.
           05  TARB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARB-UPDATED-TS            PIC X(26).
           05  TARB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARB-FILLER          PIC X(21).
