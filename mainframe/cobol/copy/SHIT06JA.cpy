      * ==================================================================
      * COPYBOOK : SHIT06JA - AMER1TRANSIT SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIT06JA.
           05  SHIT-REC-TYPE        PIC X(2).
           05  SHIT-SHIPMENT-NO           PIC X(12).
           05  SHIT-TRANSIT-REF           PIC X(12).
           05  SHIT-CURRENCY-CODE         PIC X(3).
           05  SHIT-CREATED-BY            PIC X(12).
           05  SHIT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIT-CONTACT-EMAIL         PIC X(80).
           05  SHIT-VESSEL-NAME           PIC X(40).
           05  SHIT-EXPIRY-DATE           PIC 9(8).
           05  SHIT-EXPIRY-DATE-R REDEFINES SHIT-EXPIRY-DATE.
               10  SHIT-YYYY  PIC 9(4).
               10  SHIT-MM    PIC 99.
               10  SHIT-DD    PIC 99.
           05  SHIT-LIEN-FLAG             PIC X.
           05  SHIT-CANCELLED-FLAG        PIC X.
           05  SHIT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIT-FILLER          PIC X(38).
