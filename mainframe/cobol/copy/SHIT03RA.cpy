      * ==================================================================
      * COPYBOOK : SHIT03RA - GULF TRANSIT SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIT03RA.
           05  SHIT-REC-TYPE        PIC X(2).
           05  SHIT-SHIPMENT-NO           PIC X(12).
           05  SHIT-TRANSIT-REF           PIC X(10).
           05  SHIT-LIEN-FLAG             PIC X.
           05  SHIT-CREATED-BY            PIC X(12).
           05  SHIT-PRIORITY              PIC S9(9) COMP.
           05  SHIT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIT-UPDATED-TS            PIC X(26).
           05  SHIT-CANCELLED-FLAG        PIC X.
           05  SHIT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIT-COUNTRY-CODE          PIC X(2).
           05  SHIT-APPROVED-FLAG         PIC X.
           05  SHIT-FILLER          PIC X(38).
