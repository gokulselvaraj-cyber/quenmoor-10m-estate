      * ==================================================================
      * COPYBOOK : SHIL049M - BALTIC LIABILITY SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIL049M.
           05  SHIL-REC-TYPE        PIC X(2).
           05  SHIL-SHIPMENT-NO           PIC X(12).
           05  SHIL-LIABILITY-REF         PIC X(16).
           05  SHIL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIL-CURRENCY-CODE         PIC X(3).
           05  SHIL-CREATED-TS            PIC X(26).
           05  SHIL-PERIL-CODE            PIC X(4).
           05  SHIL-COUNTRY-CODE          PIC X(2).
           05  SHIL-APPROVED-FLAG         PIC X.
           05  SHIL-QUANTITY              PIC S9(9) COMP.
           05  SHIL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIL-EFFECTIVE-DATE        PIC 9(8).
           05  SHIL-EFFECTIVE-DATE-R REDEFINES SHIL-EFFECTIVE-DATE.
               10  SHIL-YYYY  PIC 9(4).
               10  SHIL-MM    PIC 99.
               10  SHIL-DD    PIC 99.
           05  SHIL-FILLER          PIC X(26).
