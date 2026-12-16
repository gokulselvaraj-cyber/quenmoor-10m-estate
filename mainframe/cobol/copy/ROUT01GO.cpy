      * ==================================================================
      * COPYBOOK : ROUT01GO - APAC TRANSIT ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUT01GO.
           05  ROUT-REC-TYPE        PIC X(2).
           05  ROUT-ROUTE-NO              PIC X(12).
           05  ROUT-TRANSIT-REF           PIC X(16).
           05  ROUT-VOYAGE-REF            PIC X(16).
           05  ROUT-EXPIRY-DATE           PIC 9(8).
           05  ROUT-EXPIRY-DATE-R REDEFINES ROUT-EXPIRY-DATE.
               10  ROUT-YYYY  PIC 9(4).
               10  ROUT-MM    PIC 99.
               10  ROUT-DD    PIC 99.
           05  ROUT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ROUT-PORT-OF-LOADING       PIC X(5).
           05  ROUT-CREATED-TS            PIC X(26).
           05  ROUT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUT-SETTLEMENT-DATE       PIC 9(8).
           05  ROUT-SETTLEMENT-DATE-R REDEFINES ROUT-SETTLEMENT-DATE.
               10  ROUT-YYYY  PIC 9(4).
               10  ROUT-MM    PIC 99.
               10  ROUT-DD    PIC 99.
           05  ROUT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUT-FILLER          PIC X(16).
