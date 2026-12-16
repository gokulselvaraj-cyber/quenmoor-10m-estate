      * ==================================================================
      * COPYBOOK : SHIO001Y - OFFSHORE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIO001Y.
           05  SHIO-REC-TYPE        PIC X(2).
           05  SHIO-SHIPMENT-NO           PIC X(12).
           05  SHIO-OFFSHORE-REF          PIC X(12).
           05  SHIO-UPDATED-TS            PIC X(26).
           05  SHIO-REMARKS               PIC X(120).
           05  SHIO-CURRENCY-CODE         PIC X(3).
           05  SHIO-LINE-COUNT            PIC S9(9) COMP.
           05  SHIO-CONTACT-EMAIL         PIC X(80).
           05  SHIO-PORT-OF-LOADING       PIC X(5).
           05  SHIO-BROKER-REF            PIC X(14).
           05  SHIO-SETTLEMENT-DATE       PIC 9(8).
           05  SHIO-SETTLEMENT-DATE-R REDEFINES SHIO-SETTLEMENT-DATE.
               10  SHIO-YYYY  PIC 9(4).
               10  SHIO-MM    PIC 99.
               10  SHIO-DD    PIC 99.
           05  SHIO-CARGO-CLASS           PIC X(4).
           05  SHIO-FILLER          PIC X(38).
