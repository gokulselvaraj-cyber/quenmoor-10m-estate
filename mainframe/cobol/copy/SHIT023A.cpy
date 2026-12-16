      * ==================================================================
      * COPYBOOK : SHIT023A - AMER TRANSIT SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIT023A.
           05  SHIT-REC-TYPE        PIC X(2).
           05  SHIT-SHIPMENT-NO           PIC X(12).
           05  SHIT-TRANSIT-REF           PIC X(16).
           05  SHIT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIT-CONTACT-EMAIL         PIC X(80).
           05  SHIT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIT-EFFECTIVE-DATE        PIC 9(8).
           05  SHIT-EFFECTIVE-DATE-R REDEFINES SHIT-EFFECTIVE-DATE.
               10  SHIT-YYYY  PIC 9(4).
               10  SHIT-MM    PIC 99.
               10  SHIT-DD    PIC 99.
           05  SHIT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIT-UPDATED-TS            PIC X(26).
           05  SHIT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIT-FILLER          PIC X(38).
