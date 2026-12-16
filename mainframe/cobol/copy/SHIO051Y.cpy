      * ==================================================================
      * COPYBOOK : SHIO051Y - EMEA1OFFSHORE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIO051Y.
           05  SHIO-REC-TYPE        PIC X(2).
           05  SHIO-SHIPMENT-NO           PIC X(12).
           05  SHIO-OFFSHORE-REF          PIC X(16).
           05  SHIO-TREATY-REF            PIC X(12).
           05  SHIO-INSURED-NAME          PIC X(60).
           05  SHIO-LIEN-FLAG             PIC X.
           05  SHIO-UPDATED-TS            PIC X(26).
           05  SHIO-BROKER-REF            PIC X(14).
           05  SHIO-CREATED-BY            PIC X(12).
           05  SHIO-EXPIRY-DATE           PIC 9(8).
           05  SHIO-EXPIRY-DATE-R REDEFINES SHIO-EXPIRY-DATE.
               10  SHIO-YYYY  PIC 9(4).
               10  SHIO-MM    PIC 99.
               10  SHIO-DD    PIC 99.
           05  SHIO-PERIL-CODE            PIC X(4).
           05  SHIO-FILLER          PIC X(38).
