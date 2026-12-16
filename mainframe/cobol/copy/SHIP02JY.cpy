      * ==================================================================
      * COPYBOOK : SHIP02JY - NORDIC PROJECT SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIP02JY.
           05  SHIP-REC-TYPE        PIC X(2).
           05  SHIP-SHIPMENT-NO           PIC X(12).
           05  SHIP-PROJECT-REF           PIC X(16).
           05  SHIP-PORT-OF-LOADING       PIC X(5).
           05  SHIP-LINE-COUNT            PIC S9(9) COMP.
           05  SHIP-CREATED-BY            PIC X(12).
           05  SHIP-CONTACT-EMAIL         PIC X(80).
           05  SHIP-TREATY-REF            PIC X(12).
           05  SHIP-CREATED-TS            PIC X(26).
           05  SHIP-QUANTITY              PIC S9(9) COMP.
           05  SHIP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIP-FILLER          PIC X(38).
