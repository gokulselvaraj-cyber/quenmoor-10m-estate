      * ==================================================================
      * COPYBOOK : SHIS05UA - APAC1STORAGE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIS05UA.
           05  SHIS-REC-TYPE        PIC X(2).
           05  SHIS-SHIPMENT-NO           PIC X(12).
           05  SHIS-STORAGE-REF           PIC X(10).
           05  SHIS-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIS-CREATED-TS            PIC X(26).
           05  SHIS-CONTACT-EMAIL         PIC X(80).
           05  SHIS-EXPIRY-DATE           PIC 9(8).
           05  SHIS-EXPIRY-DATE-R REDEFINES SHIS-EXPIRY-DATE.
               10  SHIS-YYYY  PIC 9(4).
               10  SHIS-MM    PIC 99.
               10  SHIS-DD    PIC 99.
           05  SHIS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIS-UPDATED-TS            PIC X(26).
           05  SHIS-COUNTRY-CODE          PIC X(2).
           05  SHIS-FILLER          PIC X(26).
