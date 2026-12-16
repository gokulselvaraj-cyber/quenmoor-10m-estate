      * ==================================================================
      * COPYBOOK : SHIT073A - NORDIC1TRANSIT SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIT073A.
           05  SHIT-REC-TYPE        PIC X(2).
           05  SHIT-SHIPMENT-NO           PIC X(12).
           05  SHIT-TRANSIT-REF           PIC X(10).
           05  SHIT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIT-STATUS-CODE           PIC X(3).
           05  SHIT-COUNTRY-CODE          PIC X(2).
           05  SHIT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIT-CARGO-CLASS           PIC X(4).
           05  SHIT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIT-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIT-FILLER          PIC X(38).
