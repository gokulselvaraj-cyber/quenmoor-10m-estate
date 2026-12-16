      * ==================================================================
      * COPYBOOK : SHII008M - INLAND SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHII008M.
           05  SHII-REC-TYPE        PIC X(2).
           05  SHII-SHIPMENT-NO           PIC X(12).
           05  SHII-INLAND-REF            PIC X(10).
           05  SHII-LIEN-FLAG             PIC X.
           05  SHII-PRIORITY              PIC S9(9) COMP.
           05  SHII-BROKER-REF            PIC X(14).
           05  SHII-CARGO-CLASS           PIC X(4).
           05  SHII-PORT-OF-DISCHARGE     PIC X(5).
           05  SHII-CREATED-TS            PIC X(26).
           05  SHII-QUANTITY              PIC S9(9) COMP.
           05  SHII-CANCELLED-FLAG        PIC X.
           05  SHII-COUNTRY-CODE          PIC X(2).
           05  SHII-FILLER          PIC X(38).
