      * ==================================================================
      * COPYBOOK : SHIP06FY - AMER1PROJECT SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIP06FY.
           05  SHIP-REC-TYPE        PIC X(2).
           05  SHIP-SHIPMENT-NO           PIC X(12).
           05  SHIP-PROJECT-REF           PIC X(16).
           05  SHIP-COUNTRY-CODE          PIC X(2).
           05  SHIP-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIP-CARGO-CLASS           PIC X(4).
           05  SHIP-STATUS-CODE           PIC X(3).
           05  SHIP-LIEN-FLAG             PIC X.
           05  SHIP-CONTACT-EMAIL         PIC X(80).
           05  SHIP-QUANTITY              PIC S9(9) COMP.
           05  SHIP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIP-APPROVED-FLAG         PIC X.
           05  SHIP-PRIORITY              PIC S9(9) COMP.
           05  SHIP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIP-FILLER          PIC X(38).
