      * ==================================================================
      * COPYBOOK : SHIO03XY - BALTIC OFFSHORE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIO03XY.
           05  SHIO-REC-TYPE        PIC X(2).
           05  SHIO-SHIPMENT-NO           PIC X(12).
           05  SHIO-OFFSHORE-REF          PIC X(12).
           05  SHIO-PERIL-CODE            PIC X(4).
           05  SHIO-CARGO-CLASS           PIC X(4).
           05  SHIO-VESSEL-NAME           PIC X(40).
           05  SHIO-INSURED-NAME          PIC X(60).
           05  SHIO-PRIORITY              PIC S9(9) COMP.
           05  SHIO-STATUS-CODE           PIC X(3).
           05  SHIO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIO-EFFECTIVE-DATE        PIC 9(8).
           05  SHIO-EFFECTIVE-DATE-R REDEFINES SHIO-EFFECTIVE-DATE.
               10  SHIO-YYYY  PIC 9(4).
               10  SHIO-MM    PIC 99.
               10  SHIO-DD    PIC 99.
           05  SHIO-CREATED-TS            PIC X(26).
           05  SHIO-FILLER          PIC X(38).
