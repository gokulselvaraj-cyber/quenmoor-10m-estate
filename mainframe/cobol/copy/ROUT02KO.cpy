      * ==================================================================
      * COPYBOOK : ROUT02KO - NORDIC TRANSIT ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUT02KO.
           05  ROUT-REC-TYPE        PIC X(2).
           05  ROUT-ROUTE-NO              PIC X(12).
           05  ROUT-TRANSIT-REF           PIC X(12).
           05  ROUT-CANCELLED-FLAG        PIC X.
           05  ROUT-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUT-TREATY-REF            PIC X(12).
           05  ROUT-CREATED-TS            PIC X(26).
           05  ROUT-SETTLEMENT-DATE       PIC 9(8).
           05  ROUT-SETTLEMENT-DATE-R REDEFINES ROUT-SETTLEMENT-DATE.
               10  ROUT-YYYY  PIC 9(4).
               10  ROUT-MM    PIC 99.
               10  ROUT-DD    PIC 99.
           05  ROUT-PRIORITY              PIC S9(9) COMP.
           05  ROUT-BROKER-REF            PIC X(14).
           05  ROUT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUT-FILLER          PIC X(16).
