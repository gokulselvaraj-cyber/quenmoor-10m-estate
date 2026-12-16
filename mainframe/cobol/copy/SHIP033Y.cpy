      * ==================================================================
      * COPYBOOK : SHIP033Y - IBERIA PROJECT SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIP033Y.
           05  SHIP-REC-TYPE        PIC X(2).
           05  SHIP-SHIPMENT-NO           PIC X(12).
           05  SHIP-PROJECT-REF           PIC X(12).
           05  SHIP-UPDATED-TS            PIC X(26).
           05  SHIP-INSURED-NAME          PIC X(60).
           05  SHIP-EFFECTIVE-DATE        PIC 9(8).
           05  SHIP-EFFECTIVE-DATE-R REDEFINES SHIP-EFFECTIVE-DATE.
               10  SHIP-YYYY  PIC 9(4).
               10  SHIP-MM    PIC 99.
               10  SHIP-DD    PIC 99.
           05  SHIP-VOYAGE-REF            PIC X(16).
           05  SHIP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIP-CURRENCY-CODE         PIC X(3).
           05  SHIP-PRIORITY              PIC S9(9) COMP.
           05  SHIP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIP-FILLER          PIC X(38).
