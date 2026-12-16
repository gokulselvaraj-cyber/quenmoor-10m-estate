      * ==================================================================
      * COPYBOOK : SHIO04HY - LEVANT OFFSHORE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIO04HY.
           05  SHIO-REC-TYPE        PIC X(2).
           05  SHIO-SHIPMENT-NO           PIC X(12).
           05  SHIO-OFFSHORE-REF          PIC X(12).
           05  SHIO-APPROVED-FLAG         PIC X.
           05  SHIO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIO-UPDATED-TS            PIC X(26).
           05  SHIO-EXPIRY-DATE           PIC 9(8).
           05  SHIO-EXPIRY-DATE-R REDEFINES SHIO-EXPIRY-DATE.
               10  SHIO-YYYY  PIC 9(4).
               10  SHIO-MM    PIC 99.
               10  SHIO-DD    PIC 99.
           05  SHIO-LIEN-FLAG             PIC X.
           05  SHIO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIO-INSURED-NAME          PIC X(60).
           05  SHIO-PERIL-CODE            PIC X(4).
           05  SHIO-SURVEYOR-REF          PIC X(12).
           05  SHIO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIO-CANCELLED-FLAG        PIC X.
           05  SHIO-SETTLEMENT-DATE       PIC 9(8).
           05  SHIO-SETTLEMENT-DATE-R REDEFINES SHIO-SETTLEMENT-DATE.
               10  SHIO-YYYY  PIC 9(4).
               10  SHIO-MM    PIC 99.
               10  SHIO-DD    PIC 99.
           05  SHIO-FILLER          PIC X(38).
