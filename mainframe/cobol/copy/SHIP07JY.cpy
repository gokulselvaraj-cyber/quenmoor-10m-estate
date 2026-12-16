      * ==================================================================
      * COPYBOOK : SHIP07JY - IBERIA1PROJECT SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIP07JY.
           05  SHIP-REC-TYPE        PIC X(2).
           05  SHIP-SHIPMENT-NO           PIC X(12).
           05  SHIP-PROJECT-REF           PIC X(16).
           05  SHIP-CANCELLED-FLAG        PIC X.
           05  SHIP-REMARKS               PIC X(120).
           05  SHIP-QUANTITY              PIC S9(9) COMP.
           05  SHIP-CURRENCY-CODE         PIC X(3).
           05  SHIP-CARGO-CLASS           PIC X(4).
           05  SHIP-PERIL-CODE            PIC X(4).
           05  SHIP-BROKER-REF            PIC X(14).
           05  SHIP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIP-FILLER          PIC X(38).
