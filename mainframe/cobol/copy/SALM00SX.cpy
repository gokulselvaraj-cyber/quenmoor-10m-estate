      * ==================================================================
      * COPYBOOK : SALM00SX - EMEA MARINE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALM00SX.
           05  SALM-REC-TYPE        PIC X(2).
           05  SALM-SALVAGE-NO            PIC X(12).
           05  SALM-MARINE-REF            PIC X(10).
           05  SALM-PORT-OF-DISCHARGE     PIC X(5).
           05  SALM-PRIORITY              PIC S9(9) COMP.
           05  SALM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALM-SETTLEMENT-DATE       PIC 9(8).
           05  SALM-SETTLEMENT-DATE-R REDEFINES SALM-SETTLEMENT-DATE.
               10  SALM-YYYY  PIC 9(4).
               10  SALM-MM    PIC 99.
               10  SALM-DD    PIC 99.
           05  SALM-QUANTITY              PIC S9(9) COMP.
           05  SALM-CREATED-TS            PIC X(26).
           05  SALM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALM-CARGO-CLASS           PIC X(4).
           05  SALM-INSURED-NAME          PIC X(60).
           05  SALM-COUNTRY-CODE          PIC X(2).
           05  SALM-FILLER          PIC X(25).
