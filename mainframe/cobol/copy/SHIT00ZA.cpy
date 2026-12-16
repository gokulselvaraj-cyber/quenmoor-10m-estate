      * ==================================================================
      * COPYBOOK : SHIT00ZA - EMEA TRANSIT SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIT00ZA.
           05  SHIT-REC-TYPE        PIC X(2).
           05  SHIT-SHIPMENT-NO           PIC X(12).
           05  SHIT-TRANSIT-REF           PIC X(10).
           05  SHIT-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIT-QUANTITY              PIC S9(9) COMP.
           05  SHIT-CANCELLED-FLAG        PIC X.
           05  SHIT-APPROVED-FLAG         PIC X.
           05  SHIT-CONTACT-EMAIL         PIC X(80).
           05  SHIT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHIT-VOYAGE-REF            PIC X(16).
           05  SHIT-PRIORITY              PIC S9(9) COMP.
           05  SHIT-COUNTRY-CODE          PIC X(2).
           05  SHIT-FILLER          PIC X(38).
