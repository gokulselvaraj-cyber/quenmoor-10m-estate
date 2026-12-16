      * ==================================================================
      * COPYBOOK : SHIO02TY - IBERIA OFFSHORE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIO02TY.
           05  SHIO-REC-TYPE        PIC X(2).
           05  SHIO-SHIPMENT-NO           PIC X(12).
           05  SHIO-OFFSHORE-REF          PIC X(10).
           05  SHIO-STATUS-CODE           PIC X(3).
           05  SHIO-CARGO-CLASS           PIC X(4).
           05  SHIO-EXPIRY-DATE           PIC 9(8).
           05  SHIO-EXPIRY-DATE-R REDEFINES SHIO-EXPIRY-DATE.
               10  SHIO-YYYY  PIC 9(4).
               10  SHIO-MM    PIC 99.
               10  SHIO-DD    PIC 99.
           05  SHIO-SURVEYOR-REF          PIC X(12).
           05  SHIO-CREATED-TS            PIC X(26).
           05  SHIO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIO-PRIORITY              PIC S9(9) COMP.
           05  SHIO-CANCELLED-FLAG        PIC X.
           05  SHIO-SETTLEMENT-DATE       PIC 9(8).
           05  SHIO-SETTLEMENT-DATE-R REDEFINES SHIO-SETTLEMENT-DATE.
               10  SHIO-YYYY  PIC 9(4).
               10  SHIO-MM    PIC 99.
               10  SHIO-DD    PIC 99.
           05  SHIO-TREATY-REF            PIC X(12).
           05  SHIO-LIEN-FLAG             PIC X.
           05  SHIO-BROKER-REF            PIC X(14).
           05  SHIO-FILLER          PIC X(38).
