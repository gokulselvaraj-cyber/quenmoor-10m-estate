      * ==================================================================
      * COPYBOOK : SHIP047Y - BALTIC PROJECT SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIP047Y.
           05  SHIP-REC-TYPE        PIC X(2).
           05  SHIP-SHIPMENT-NO           PIC X(12).
           05  SHIP-PROJECT-REF           PIC X(12).
           05  SHIP-LINE-COUNT            PIC S9(9) COMP.
           05  SHIP-CARGO-CLASS           PIC X(4).
           05  SHIP-QUANTITY              PIC S9(9) COMP.
           05  SHIP-INSURED-NAME          PIC X(60).
           05  SHIP-BROKER-REF            PIC X(14).
           05  SHIP-TREATY-REF            PIC X(12).
           05  SHIP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIP-CREATED-TS            PIC X(26).
           05  SHIP-EFFECTIVE-DATE        PIC 9(8).
           05  SHIP-EFFECTIVE-DATE-R REDEFINES SHIP-EFFECTIVE-DATE.
               10  SHIP-YYYY  PIC 9(4).
               10  SHIP-MM    PIC 99.
               10  SHIP-DD    PIC 99.
           05  SHIP-FILLER          PIC X(38).
