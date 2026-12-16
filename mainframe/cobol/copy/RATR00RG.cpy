      * ==================================================================
      * COPYBOOK : RATR00RG - EMEA REINSURANCE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATR00RG.
           05  RATR-REC-TYPE        PIC X(2).
           05  RATR-RATE-NO               PIC X(12).
           05  RATR-REINSURANCE-REF       PIC X(12).
           05  RATR-COUNTRY-CODE          PIC X(2).
           05  RATR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATR-CARGO-CLASS           PIC X(4).
           05  RATR-PERIL-CODE            PIC X(4).
           05  RATR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATR-CREATED-TS            PIC X(26).
           05  RATR-REMARKS               PIC X(120).
           05  RATR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATR-PORT-OF-DISCHARGE     PIC X(5).
           05  RATR-TREATY-REF            PIC X(12).
           05  RATR-SETTLEMENT-DATE       PIC 9(8).
           05  RATR-SETTLEMENT-DATE-R REDEFINES RATR-SETTLEMENT-DATE.
               10  RATR-YYYY  PIC 9(4).
               10  RATR-MM    PIC 99.
               10  RATR-DD    PIC 99.
           05  RATR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATR-FILLER          PIC X(20).
