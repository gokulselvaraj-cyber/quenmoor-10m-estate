      * ==================================================================
      * COPYBOOK : DEDC044J - BALTIC CARGO DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDC044J.
           05  DEDC-REC-TYPE        PIC X(2).
           05  DEDC-DEDUCTIBLE-NO         PIC X(12).
           05  DEDC-CARGO-REF             PIC X(16).
           05  DEDC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEDC-COUNTRY-CODE          PIC X(2).
           05  DEDC-CREATED-BY            PIC X(12).
           05  DEDC-CURRENCY-CODE         PIC X(3).
           05  DEDC-VESSEL-NAME           PIC X(40).
           05  DEDC-QUANTITY              PIC S9(9) COMP.
           05  DEDC-CREATED-TS            PIC X(26).
           05  DEDC-PRIORITY              PIC S9(9) COMP.
           05  DEDC-FILLER          PIC X(35).
