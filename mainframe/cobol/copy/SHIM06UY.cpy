      * ==================================================================
      * COPYBOOK : SHIM06UY - NORDIC1MARINE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIM06UY.
           05  SHIM-REC-TYPE        PIC X(2).
           05  SHIM-SHIPMENT-NO           PIC X(12).
           05  SHIM-MARINE-REF            PIC X(12).
           05  SHIM-EXPIRY-DATE           PIC 9(8).
           05  SHIM-EXPIRY-DATE-R REDEFINES SHIM-EXPIRY-DATE.
               10  SHIM-YYYY  PIC 9(4).
               10  SHIM-MM    PIC 99.
               10  SHIM-DD    PIC 99.
           05  SHIM-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIM-CREATED-BY            PIC X(12).
           05  SHIM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIM-VESSEL-NAME           PIC X(40).
           05  SHIM-PERIL-CODE            PIC X(4).
           05  SHIM-QUANTITY              PIC S9(9) COMP.
           05  SHIM-EFFECTIVE-DATE        PIC 9(8).
           05  SHIM-EFFECTIVE-DATE-R REDEFINES SHIM-EFFECTIVE-DATE.
               10  SHIM-YYYY  PIC 9(4).
               10  SHIM-MM    PIC 99.
               10  SHIM-DD    PIC 99.
           05  SHIM-FILLER          PIC X(26).
