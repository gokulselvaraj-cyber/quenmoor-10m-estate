      * ==================================================================
      * COPYBOOK : SHIT02NA - NORDIC TRANSIT SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIT02NA.
           05  SHIT-REC-TYPE        PIC X(2).
           05  SHIT-SHIPMENT-NO           PIC X(12).
           05  SHIT-TRANSIT-REF           PIC X(16).
           05  SHIT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIT-EFFECTIVE-DATE        PIC 9(8).
           05  SHIT-EFFECTIVE-DATE-R REDEFINES SHIT-EFFECTIVE-DATE.
               10  SHIT-YYYY  PIC 9(4).
               10  SHIT-MM    PIC 99.
               10  SHIT-DD    PIC 99.
           05  SHIT-CREATED-TS            PIC X(26).
           05  SHIT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHIT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIT-CREATED-BY            PIC X(12).
           05  SHIT-COUNTRY-CODE          PIC X(2).
           05  SHIT-STATUS-CODE           PIC X(3).
           05  SHIT-UPDATED-TS            PIC X(26).
           05  SHIT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIT-FILLER          PIC X(38).
