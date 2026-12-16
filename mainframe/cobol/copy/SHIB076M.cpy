      * ==================================================================
      * COPYBOOK : SHIB076M - NORDIC1BROKER SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIB076M.
           05  SHIB-REC-TYPE        PIC X(2).
           05  SHIB-SHIPMENT-NO           PIC X(12).
           05  SHIB-BROKER-REF            PIC X(10).
           05  SHIB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIB-PRIORITY              PIC S9(9) COMP.
           05  SHIB-CREATED-BY            PIC X(12).
           05  SHIB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIB-CURRENCY-CODE         PIC X(3).
           05  SHIB-CREATED-TS            PIC X(26).
           05  SHIB-VOYAGE-REF            PIC X(16).
           05  SHIB-CANCELLED-FLAG        PIC X.
           05  SHIB-APPROVED-FLAG         PIC X.
           05  SHIB-PORT-OF-LOADING       PIC X(5).
           05  SHIB-FILLER          PIC X(38).
