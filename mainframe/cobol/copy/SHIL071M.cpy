      * ==================================================================
      * COPYBOOK : SHIL071M - NORDIC1LIABILITY SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIL071M.
           05  SHIL-REC-TYPE        PIC X(2).
           05  SHIL-SHIPMENT-NO           PIC X(12).
           05  SHIL-LIABILITY-REF         PIC X(16).
           05  SHIL-EFFECTIVE-DATE        PIC 9(8).
           05  SHIL-EFFECTIVE-DATE-R REDEFINES SHIL-EFFECTIVE-DATE.
               10  SHIL-YYYY  PIC 9(4).
               10  SHIL-MM    PIC 99.
               10  SHIL-DD    PIC 99.
           05  SHIL-CREATED-BY            PIC X(12).
           05  SHIL-SURVEYOR-REF          PIC X(12).
           05  SHIL-PERIL-CODE            PIC X(4).
           05  SHIL-BROKER-REF            PIC X(14).
           05  SHIL-CURRENCY-CODE         PIC X(3).
           05  SHIL-EXPIRY-DATE           PIC 9(8).
           05  SHIL-EXPIRY-DATE-R REDEFINES SHIL-EXPIRY-DATE.
               10  SHIL-YYYY  PIC 9(4).
               10  SHIL-MM    PIC 99.
               10  SHIL-DD    PIC 99.
           05  SHIL-TREATY-REF            PIC X(12).
           05  SHIL-FILLER          PIC X(26).
