      * ==================================================================
      * COPYBOOK : SHIP03NY - GULF PROJECT SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIP03NY.
           05  SHIP-REC-TYPE        PIC X(2).
           05  SHIP-SHIPMENT-NO           PIC X(12).
           05  SHIP-PROJECT-REF           PIC X(16).
           05  SHIP-PERIL-CODE            PIC X(4).
           05  SHIP-VESSEL-NAME           PIC X(40).
           05  SHIP-LINE-COUNT            PIC S9(9) COMP.
           05  SHIP-INSURED-NAME          PIC X(60).
           05  SHIP-REMARKS               PIC X(120).
           05  SHIP-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIP-CARGO-CLASS           PIC X(4).
           05  SHIP-COUNTRY-CODE          PIC X(2).
           05  SHIP-PRIORITY              PIC S9(9) COMP.
           05  SHIP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIP-FILLER          PIC X(38).
