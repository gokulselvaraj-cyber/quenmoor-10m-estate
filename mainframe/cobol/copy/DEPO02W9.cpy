      * ==================================================================
      * COPYBOOK : DEPO02W9 - IBERIA OFFSHORE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPO02W9.
           05  DEPO-REC-TYPE        PIC X(2).
           05  DEPO-DEPOT-NO              PIC X(12).
           05  DEPO-OFFSHORE-REF          PIC X(16).
           05  DEPO-QUANTITY              PIC S9(9) COMP.
           05  DEPO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPO-COUNTRY-CODE          PIC X(2).
           05  DEPO-CARGO-CLASS           PIC X(4).
           05  DEPO-PRIORITY              PIC S9(9) COMP.
           05  DEPO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPO-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPO-CANCELLED-FLAG        PIC X.
           05  DEPO-CREATED-TS            PIC X(26).
           05  DEPO-FILLER          PIC X(25).
