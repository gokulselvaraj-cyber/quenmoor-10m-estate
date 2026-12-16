      * ==================================================================
      * COPYBOOK : CURP0043 - PROJECT CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURP0043.
           05  CURP-REC-TYPE        PIC X(2).
           05  CURP-CURRENCY-NO           PIC X(12).
           05  CURP-PROJECT-REF           PIC X(12).
           05  CURP-CARGO-CLASS           PIC X(4).
           05  CURP-PORT-OF-DISCHARGE     PIC X(5).
           05  CURP-QUANTITY              PIC S9(9) COMP.
           05  CURP-LINE-COUNT            PIC S9(9) COMP.
           05  CURP-VESSEL-NAME           PIC X(40).
           05  CURP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURP-SURVEYOR-REF          PIC X(12).
           05  CURP-SETTLEMENT-DATE       PIC 9(8).
           05  CURP-SETTLEMENT-DATE-R REDEFINES CURP-SETTLEMENT-DATE.
               10  CURP-YYYY  PIC 9(4).
               10  CURP-MM    PIC 99.
               10  CURP-DD    PIC 99.
           05  CURP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURP-REMARKS               PIC X(120).
           05  CURP-COUNTRY-CODE          PIC X(2).
           05  CURP-FILLER          PIC X(19).
