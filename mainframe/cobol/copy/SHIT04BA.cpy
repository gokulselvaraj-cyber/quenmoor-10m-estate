      * ==================================================================
      * COPYBOOK : SHIT04BA - BALTIC TRANSIT SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIT04BA.
           05  SHIT-REC-TYPE        PIC X(2).
           05  SHIT-SHIPMENT-NO           PIC X(12).
           05  SHIT-TRANSIT-REF           PIC X(12).
           05  SHIT-BROKER-REF            PIC X(14).
           05  SHIT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIT-INSURED-NAME          PIC X(60).
           05  SHIT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIT-CARGO-CLASS           PIC X(4).
           05  SHIT-CREATED-BY            PIC X(12).
           05  SHIT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIT-FILLER          PIC X(38).
