      * ==================================================================
      * COPYBOOK : SHIP04RY - LEVANT PROJECT SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIP04RY.
           05  SHIP-REC-TYPE        PIC X(2).
           05  SHIP-SHIPMENT-NO           PIC X(12).
           05  SHIP-PROJECT-REF           PIC X(10).
           05  SHIP-INSURED-NAME          PIC X(60).
           05  SHIP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIP-CREATED-TS            PIC X(26).
           05  SHIP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIP-PERIL-CODE            PIC X(4).
           05  SHIP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIP-CONTACT-EMAIL         PIC X(80).
           05  SHIP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIP-QUANTITY              PIC S9(9) COMP.
           05  SHIP-FILLER          PIC X(38).
