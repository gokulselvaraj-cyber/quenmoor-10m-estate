      * ==================================================================
      * COPYBOOK : SHIP05BY - EMEA1PROJECT SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIP05BY.
           05  SHIP-REC-TYPE        PIC X(2).
           05  SHIP-SHIPMENT-NO           PIC X(12).
           05  SHIP-PROJECT-REF           PIC X(12).
           05  SHIP-UPDATED-TS            PIC X(26).
           05  SHIP-STATUS-CODE           PIC X(3).
           05  SHIP-SETTLEMENT-DATE       PIC 9(8).
           05  SHIP-SETTLEMENT-DATE-R REDEFINES SHIP-SETTLEMENT-DATE.
               10  SHIP-YYYY  PIC 9(4).
               10  SHIP-MM    PIC 99.
               10  SHIP-DD    PIC 99.
           05  SHIP-CONTACT-EMAIL         PIC X(80).
           05  SHIP-CURRENCY-CODE         PIC X(3).
           05  SHIP-LINE-COUNT            PIC S9(9) COMP.
           05  SHIP-INSURED-NAME          PIC X(60).
           05  SHIP-CANCELLED-FLAG        PIC X.
           05  SHIP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIP-CREATED-BY            PIC X(12).
           05  SHIP-FILLER          PIC X(38).
