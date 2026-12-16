      * ==================================================================
      * COPYBOOK : SHIP06ZY - NORDIC1PROJECT SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIP06ZY.
           05  SHIP-REC-TYPE        PIC X(2).
           05  SHIP-SHIPMENT-NO           PIC X(12).
           05  SHIP-PROJECT-REF           PIC X(16).
           05  SHIP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIP-PERIL-CODE            PIC X(4).
           05  SHIP-QUANTITY              PIC S9(9) COMP.
           05  SHIP-CONTACT-EMAIL         PIC X(80).
           05  SHIP-SETTLEMENT-DATE       PIC 9(8).
           05  SHIP-SETTLEMENT-DATE-R REDEFINES SHIP-SETTLEMENT-DATE.
               10  SHIP-YYYY  PIC 9(4).
               10  SHIP-MM    PIC 99.
               10  SHIP-DD    PIC 99.
           05  SHIP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIP-VOYAGE-REF            PIC X(16).
           05  SHIP-FILLER          PIC X(38).
