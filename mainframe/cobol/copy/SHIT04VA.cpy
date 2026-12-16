      * ==================================================================
      * COPYBOOK : SHIT04VA - LEVANT TRANSIT SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIT04VA.
           05  SHIT-REC-TYPE        PIC X(2).
           05  SHIT-SHIPMENT-NO           PIC X(12).
           05  SHIT-TRANSIT-REF           PIC X(16).
           05  SHIT-VESSEL-NAME           PIC X(40).
           05  SHIT-UPDATED-TS            PIC X(26).
           05  SHIT-LIEN-FLAG             PIC X.
           05  SHIT-PORT-OF-LOADING       PIC X(5).
           05  SHIT-VOYAGE-REF            PIC X(16).
           05  SHIT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIT-QUANTITY              PIC S9(9) COMP.
           05  SHIT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIT-FILLER          PIC X(38).
