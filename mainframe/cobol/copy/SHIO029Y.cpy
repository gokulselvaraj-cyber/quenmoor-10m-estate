      * ==================================================================
      * COPYBOOK : SHIO029Y - NORDIC OFFSHORE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIO029Y.
           05  SHIO-REC-TYPE        PIC X(2).
           05  SHIO-SHIPMENT-NO           PIC X(12).
           05  SHIO-OFFSHORE-REF          PIC X(16).
           05  SHIO-SURVEYOR-REF          PIC X(12).
           05  SHIO-VESSEL-NAME           PIC X(40).
           05  SHIO-INSURED-NAME          PIC X(60).
           05  SHIO-QUANTITY              PIC S9(9) COMP.
           05  SHIO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHIO-PERIL-CODE            PIC X(4).
           05  SHIO-FILLER          PIC X(38).
