      * ==================================================================
      * COPYBOOK : ROUT04SO - LEVANT TRANSIT ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUT04SO.
           05  ROUT-REC-TYPE        PIC X(2).
           05  ROUT-ROUTE-NO              PIC X(12).
           05  ROUT-TRANSIT-REF           PIC X(12).
           05  ROUT-EXPIRY-DATE           PIC 9(8).
           05  ROUT-EXPIRY-DATE-R REDEFINES ROUT-EXPIRY-DATE.
               10  ROUT-YYYY  PIC 9(4).
               10  ROUT-MM    PIC 99.
               10  ROUT-DD    PIC 99.
           05  ROUT-SETTLEMENT-DATE       PIC 9(8).
           05  ROUT-SETTLEMENT-DATE-R REDEFINES ROUT-SETTLEMENT-DATE.
               10  ROUT-YYYY  PIC 9(4).
               10  ROUT-MM    PIC 99.
               10  ROUT-DD    PIC 99.
           05  ROUT-CREATED-BY            PIC X(12).
           05  ROUT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ROUT-PERIL-CODE            PIC X(4).
           05  ROUT-INSURED-NAME          PIC X(60).
           05  ROUT-UPDATED-TS            PIC X(26).
           05  ROUT-BROKER-REF            PIC X(14).
           05  ROUT-CURRENCY-CODE         PIC X(3).
           05  ROUT-VOYAGE-REF            PIC X(16).
           05  ROUT-PORT-OF-LOADING       PIC X(5).
           05  ROUT-FILLER          PIC X(16).
