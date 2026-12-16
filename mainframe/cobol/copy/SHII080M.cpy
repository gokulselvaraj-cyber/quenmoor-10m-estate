      * ==================================================================
      * COPYBOOK : SHII080M - GULF1INLAND SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHII080M.
           05  SHII-REC-TYPE        PIC X(2).
           05  SHII-SHIPMENT-NO           PIC X(12).
           05  SHII-INLAND-REF            PIC X(16).
           05  SHII-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHII-LIEN-FLAG             PIC X.
           05  SHII-CURRENCY-CODE         PIC X(3).
           05  SHII-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHII-PERIL-CODE            PIC X(4).
           05  SHII-EXPIRY-DATE           PIC 9(8).
           05  SHII-EXPIRY-DATE-R REDEFINES SHII-EXPIRY-DATE.
               10  SHII-YYYY  PIC 9(4).
               10  SHII-MM    PIC 99.
               10  SHII-DD    PIC 99.
           05  SHII-VESSEL-NAME           PIC X(40).
           05  SHII-CREATED-TS            PIC X(26).
           05  SHII-REMARKS               PIC X(120).
           05  SHII-COUNTRY-CODE          PIC X(2).
           05  SHII-CREATED-BY            PIC X(12).
           05  SHII-PORT-OF-LOADING       PIC X(5).
           05  SHII-FILLER          PIC X(38).
