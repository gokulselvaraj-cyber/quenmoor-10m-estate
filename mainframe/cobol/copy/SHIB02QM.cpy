      * ==================================================================
      * COPYBOOK : SHIB02QM - NORDIC BROKER SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIB02QM.
           05  SHIB-REC-TYPE        PIC X(2).
           05  SHIB-SHIPMENT-NO           PIC X(12).
           05  SHIB-BROKER-REF            PIC X(16).
           05  SHIB-CREATED-TS            PIC X(26).
           05  SHIB-EXPIRY-DATE           PIC 9(8).
           05  SHIB-EXPIRY-DATE-R REDEFINES SHIB-EXPIRY-DATE.
               10  SHIB-YYYY  PIC 9(4).
               10  SHIB-MM    PIC 99.
               10  SHIB-DD    PIC 99.
           05  SHIB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIB-QUANTITY              PIC S9(9) COMP.
           05  SHIB-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIB-CURRENCY-CODE         PIC X(3).
           05  SHIB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIB-FILLER          PIC X(38).
