      * ==================================================================
      * COPYBOOK : HOLT06IB - AMER1TRANSIT HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLT06IB.
           05  HOLT-REC-TYPE        PIC X(2).
           05  HOLT-HOLD-NO               PIC X(12).
           05  HOLT-TRANSIT-REF           PIC X(10).
           05  HOLT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLT-PORT-OF-LOADING       PIC X(5).
           05  HOLT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLT-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLT-CARGO-CLASS           PIC X(4).
           05  HOLT-PERIL-CODE            PIC X(4).
           05  HOLT-PRIORITY              PIC S9(9) COMP.
           05  HOLT-COUNTRY-CODE          PIC X(2).
           05  HOLT-CREATED-BY            PIC X(12).
           05  HOLT-CREATED-TS            PIC X(26).
           05  HOLT-FILLER          PIC X(27).
