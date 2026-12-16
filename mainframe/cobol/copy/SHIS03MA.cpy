      * ==================================================================
      * COPYBOOK : SHIS03MA - GULF STORAGE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIS03MA.
           05  SHIS-REC-TYPE        PIC X(2).
           05  SHIS-SHIPMENT-NO           PIC X(12).
           05  SHIS-STORAGE-REF           PIC X(12).
           05  SHIS-VOYAGE-REF            PIC X(16).
           05  SHIS-PERIL-CODE            PIC X(4).
           05  SHIS-CARGO-CLASS           PIC X(4).
           05  SHIS-CREATED-BY            PIC X(12).
           05  SHIS-STATUS-CODE           PIC X(3).
           05  SHIS-TREATY-REF            PIC X(12).
           05  SHIS-UPDATED-TS            PIC X(26).
           05  SHIS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIS-INSURED-NAME          PIC X(60).
           05  SHIS-CREATED-TS            PIC X(26).
           05  SHIS-EFFECTIVE-DATE        PIC 9(8).
           05  SHIS-EFFECTIVE-DATE-R REDEFINES SHIS-EFFECTIVE-DATE.
               10  SHIS-YYYY  PIC 9(4).
               10  SHIS-MM    PIC 99.
               10  SHIS-DD    PIC 99.
           05  SHIS-FILLER          PIC X(26).
