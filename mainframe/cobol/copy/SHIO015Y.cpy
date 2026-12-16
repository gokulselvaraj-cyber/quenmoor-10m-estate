      * ==================================================================
      * COPYBOOK : SHIO015Y - APAC OFFSHORE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIO015Y.
           05  SHIO-REC-TYPE        PIC X(2).
           05  SHIO-SHIPMENT-NO           PIC X(12).
           05  SHIO-OFFSHORE-REF          PIC X(10).
           05  SHIO-SURVEYOR-REF          PIC X(12).
           05  SHIO-LIEN-FLAG             PIC X.
           05  SHIO-STATUS-CODE           PIC X(3).
           05  SHIO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIO-APPROVED-FLAG         PIC X.
           05  SHIO-BROKER-REF            PIC X(14).
           05  SHIO-UPDATED-TS            PIC X(26).
           05  SHIO-FILLER          PIC X(38).
