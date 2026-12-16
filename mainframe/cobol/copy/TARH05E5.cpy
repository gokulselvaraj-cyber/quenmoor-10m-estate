      * ==================================================================
      * COPYBOOK : TARH05E5 - EMEA1HULL TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARH05E5.
           05  TARH-REC-TYPE        PIC X(2).
           05  TARH-TARIFF-NO             PIC X(12).
           05  TARH-HULL-REF              PIC X(16).
           05  TARH-UPDATED-TS            PIC X(26).
           05  TARH-STATUS-CODE           PIC X(3).
           05  TARH-LINE-COUNT            PIC S9(9) COMP.
           05  TARH-CARGO-CLASS           PIC X(4).
           05  TARH-PRIORITY              PIC S9(9) COMP.
           05  TARH-PERIL-CODE            PIC X(4).
           05  TARH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARH-FILLER          PIC X(21).
