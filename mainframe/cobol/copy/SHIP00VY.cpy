      * ==================================================================
      * COPYBOOK : SHIP00VY - EMEA PROJECT SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIP00VY.
           05  SHIP-REC-TYPE        PIC X(2).
           05  SHIP-SHIPMENT-NO           PIC X(12).
           05  SHIP-PROJECT-REF           PIC X(10).
           05  SHIP-LINE-COUNT            PIC S9(9) COMP.
           05  SHIP-APPROVED-FLAG         PIC X.
           05  SHIP-QUANTITY              PIC S9(9) COMP.
           05  SHIP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIP-UPDATED-TS            PIC X(26).
           05  SHIP-CREATED-BY            PIC X(12).
           05  SHIP-EFFECTIVE-DATE        PIC 9(8).
           05  SHIP-EFFECTIVE-DATE-R REDEFINES SHIP-EFFECTIVE-DATE.
               10  SHIP-YYYY  PIC 9(4).
               10  SHIP-MM    PIC 99.
               10  SHIP-DD    PIC 99.
           05  SHIP-FILLER          PIC X(38).
