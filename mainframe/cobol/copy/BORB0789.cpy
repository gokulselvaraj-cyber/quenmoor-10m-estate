      * ==================================================================
      * COPYBOOK : BORB0789 - IBERIA1BROKER BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORB0789.
           05  BORB-REC-TYPE        PIC X(2).
           05  BORB-BORDEREAU-NO          PIC X(12).
           05  BORB-BROKER-REF            PIC X(10).
           05  BORB-PORT-OF-DISCHARGE     PIC X(5).
           05  BORB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORB-PRIORITY              PIC S9(9) COMP.
           05  BORB-CANCELLED-FLAG        PIC X.
           05  BORB-CARGO-CLASS           PIC X(4).
           05  BORB-COUNTRY-CODE          PIC X(2).
           05  BORB-CURRENCY-CODE         PIC X(3).
           05  BORB-UPDATED-TS            PIC X(26).
           05  BORB-PORT-OF-LOADING       PIC X(5).
           05  BORB-REMARKS               PIC X(120).
           05  BORB-FILLER          PIC X(25).
