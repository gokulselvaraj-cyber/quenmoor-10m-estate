      * ==================================================================
      * COPYBOOK : SHIO00LY - EMEA OFFSHORE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIO00LY.
           05  SHIO-REC-TYPE        PIC X(2).
           05  SHIO-SHIPMENT-NO           PIC X(12).
           05  SHIO-OFFSHORE-REF          PIC X(16).
           05  SHIO-CURRENCY-CODE         PIC X(3).
           05  SHIO-STATUS-CODE           PIC X(3).
           05  SHIO-CARGO-CLASS           PIC X(4).
           05  SHIO-SETTLEMENT-DATE       PIC 9(8).
           05  SHIO-SETTLEMENT-DATE-R REDEFINES SHIO-SETTLEMENT-DATE.
               10  SHIO-YYYY  PIC 9(4).
               10  SHIO-MM    PIC 99.
               10  SHIO-DD    PIC 99.
           05  SHIO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIO-CREATED-BY            PIC X(12).
           05  SHIO-PORT-OF-LOADING       PIC X(5).
           05  SHIO-FILLER          PIC X(38).
