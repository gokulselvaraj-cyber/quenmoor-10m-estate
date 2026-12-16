      * ==================================================================
      * COPYBOOK : CURP00O3 - EMEA PROJECT CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURP00O3.
           05  CURP-REC-TYPE        PIC X(2).
           05  CURP-CURRENCY-NO           PIC X(12).
           05  CURP-PROJECT-REF           PIC X(16).
           05  CURP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURP-CREATED-BY            PIC X(12).
           05  CURP-APPROVED-FLAG         PIC X.
           05  CURP-LINE-COUNT            PIC S9(9) COMP.
           05  CURP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURP-QUANTITY              PIC S9(9) COMP.
           05  CURP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURP-FILLER          PIC X(19).
