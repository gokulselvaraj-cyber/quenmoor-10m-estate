      * ==================================================================
      * COPYBOOK : DOCM01S0 - AMER MARINE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCM01S0.
           05  DOCM-REC-TYPE        PIC X(2).
           05  DOCM-DOCUMENT-NO           PIC X(12).
           05  DOCM-MARINE-REF            PIC X(10).
           05  DOCM-SETTLEMENT-DATE       PIC 9(8).
           05  DOCM-SETTLEMENT-DATE-R REDEFINES DOCM-SETTLEMENT-DATE.
               10  DOCM-YYYY  PIC 9(4).
               10  DOCM-MM    PIC 99.
               10  DOCM-DD    PIC 99.
           05  DOCM-CURRENCY-CODE         PIC X(3).
           05  DOCM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCM-VOYAGE-REF            PIC X(16).
           05  DOCM-CARGO-CLASS           PIC X(4).
           05  DOCM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCM-CREATED-BY            PIC X(12).
           05  DOCM-CREATED-TS            PIC X(26).
           05  DOCM-FILLER          PIC X(16).
