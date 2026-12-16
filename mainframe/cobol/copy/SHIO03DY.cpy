      * ==================================================================
      * COPYBOOK : SHIO03DY - GULF OFFSHORE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIO03DY.
           05  SHIO-REC-TYPE        PIC X(2).
           05  SHIO-SHIPMENT-NO           PIC X(12).
           05  SHIO-OFFSHORE-REF          PIC X(10).
           05  SHIO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIO-LINE-COUNT            PIC S9(9) COMP.
           05  SHIO-CREATED-TS            PIC X(26).
           05  SHIO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIO-EXPIRY-DATE           PIC 9(8).
           05  SHIO-EXPIRY-DATE-R REDEFINES SHIO-EXPIRY-DATE.
               10  SHIO-YYYY  PIC 9(4).
               10  SHIO-MM    PIC 99.
               10  SHIO-DD    PIC 99.
           05  SHIO-QUANTITY              PIC S9(9) COMP.
           05  SHIO-REMARKS               PIC X(120).
           05  SHIO-CONTACT-EMAIL         PIC X(80).
           05  SHIO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIO-BROKER-REF            PIC X(14).
           05  SHIO-FILLER          PIC X(38).
