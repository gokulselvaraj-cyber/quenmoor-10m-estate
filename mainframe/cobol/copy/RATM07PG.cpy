      * ==================================================================
      * COPYBOOK : RATM07PG - IBERIA1MARINE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATM07PG.
           05  RATM-REC-TYPE        PIC X(2).
           05  RATM-RATE-NO               PIC X(12).
           05  RATM-MARINE-REF            PIC X(10).
           05  RATM-CARGO-CLASS           PIC X(4).
           05  RATM-COUNTRY-CODE          PIC X(2).
           05  RATM-REMARKS               PIC X(120).
           05  RATM-INSURED-NAME          PIC X(60).
           05  RATM-PERIL-CODE            PIC X(4).
           05  RATM-SETTLEMENT-DATE       PIC 9(8).
           05  RATM-SETTLEMENT-DATE-R REDEFINES RATM-SETTLEMENT-DATE.
               10  RATM-YYYY  PIC 9(4).
               10  RATM-MM    PIC 99.
               10  RATM-DD    PIC 99.
           05  RATM-CURRENCY-CODE         PIC X(3).
           05  RATM-PORT-OF-DISCHARGE     PIC X(5).
           05  RATM-FILLER          PIC X(20).
