      * ==================================================================
      * COPYBOOK : SALS05W9 - APAC1STORAGE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALS05W9.
           05  SALS-REC-TYPE        PIC X(2).
           05  SALS-SALVAGE-NO            PIC X(12).
           05  SALS-STORAGE-REF           PIC X(10).
           05  SALS-COUNTRY-CODE          PIC X(2).
           05  SALS-CREATED-TS            PIC X(26).
           05  SALS-EXPIRY-DATE           PIC 9(8).
           05  SALS-EXPIRY-DATE-R REDEFINES SALS-EXPIRY-DATE.
               10  SALS-YYYY  PIC 9(4).
               10  SALS-MM    PIC 99.
               10  SALS-DD    PIC 99.
           05  SALS-VESSEL-NAME           PIC X(40).
           05  SALS-BROKER-REF            PIC X(14).
           05  SALS-CARGO-CLASS           PIC X(4).
           05  SALS-CURRENCY-CODE         PIC X(3).
           05  SALS-TREATY-REF            PIC X(12).
           05  SALS-LIEN-FLAG             PIC X.
           05  SALS-FILLER          PIC X(25).
