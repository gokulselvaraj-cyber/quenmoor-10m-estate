      * ==================================================================
      * COPYBOOK : ENDO05A5 - EMEA1OFFSHORE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDO05A5.
           05  ENDO-REC-TYPE        PIC X(2).
           05  ENDO-ENDORSEMENT-NO        PIC X(12).
           05  ENDO-OFFSHORE-REF          PIC X(10).
           05  ENDO-BROKER-REF            PIC X(14).
           05  ENDO-CREATED-BY            PIC X(12).
           05  ENDO-SURVEYOR-REF          PIC X(12).
           05  ENDO-PERIL-CODE            PIC X(4).
           05  ENDO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDO-CREATED-TS            PIC X(26).
           05  ENDO-REMARKS               PIC X(120).
           05  ENDO-SETTLEMENT-DATE       PIC 9(8).
           05  ENDO-SETTLEMENT-DATE-R REDEFINES ENDO-SETTLEMENT-DATE.
               10  ENDO-YYYY  PIC 9(4).
               10  ENDO-MM    PIC 99.
               10  ENDO-DD    PIC 99.
           05  ENDO-CURRENCY-CODE         PIC X(3).
           05  ENDO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDO-COUNTRY-CODE          PIC X(2).
           05  ENDO-FILLER          PIC X(21).
