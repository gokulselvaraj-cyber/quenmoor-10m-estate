      * ==================================================================
      * COPYBOOK : CURP05O3 - APAC1PROJECT CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURP05O3.
           05  CURP-REC-TYPE        PIC X(2).
           05  CURP-CURRENCY-NO           PIC X(12).
           05  CURP-PROJECT-REF           PIC X(10).
           05  CURP-CREATED-BY            PIC X(12).
           05  CURP-CARGO-CLASS           PIC X(4).
           05  CURP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURP-VESSEL-NAME           PIC X(40).
           05  CURP-QUANTITY              PIC S9(9) COMP.
           05  CURP-LINE-COUNT            PIC S9(9) COMP.
           05  CURP-COUNTRY-CODE          PIC X(2).
           05  CURP-TREATY-REF            PIC X(12).
           05  CURP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURP-FILLER          PIC X(19).
