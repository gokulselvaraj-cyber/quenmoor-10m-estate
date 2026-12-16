      * ==================================================================
      * COPYBOOK : SHIP083Y - GULF1PROJECT SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIP083Y.
           05  SHIP-REC-TYPE        PIC X(2).
           05  SHIP-SHIPMENT-NO           PIC X(12).
           05  SHIP-PROJECT-REF           PIC X(16).
           05  SHIP-CANCELLED-FLAG        PIC X.
           05  SHIP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIP-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIP-SURVEYOR-REF          PIC X(12).
           05  SHIP-PERIL-CODE            PIC X(4).
           05  SHIP-CARGO-CLASS           PIC X(4).
           05  SHIP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIP-REMARKS               PIC X(120).
           05  SHIP-CURRENCY-CODE         PIC X(3).
           05  SHIP-FILLER          PIC X(38).
