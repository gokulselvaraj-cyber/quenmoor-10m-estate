      * ==================================================================
      * COPYBOOK : CARI05CK - EMEA1INLAND CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARI05CK.
           05  CARI-REC-TYPE        PIC X(2).
           05  CARI-CARRIER-NO            PIC X(12).
           05  CARI-INLAND-REF            PIC X(16).
           05  CARI-EFFECTIVE-DATE        PIC 9(8).
           05  CARI-EFFECTIVE-DATE-R REDEFINES CARI-EFFECTIVE-DATE.
               10  CARI-YYYY  PIC 9(4).
               10  CARI-MM    PIC 99.
               10  CARI-DD    PIC 99.
           05  CARI-SETTLEMENT-DATE       PIC 9(8).
           05  CARI-SETTLEMENT-DATE-R REDEFINES CARI-SETTLEMENT-DATE.
               10  CARI-YYYY  PIC 9(4).
               10  CARI-MM    PIC 99.
               10  CARI-DD    PIC 99.
           05  CARI-CREATED-TS            PIC X(26).
           05  CARI-PORT-OF-DISCHARGE     PIC X(5).
           05  CARI-CARGO-CLASS           PIC X(4).
           05  CARI-REMARKS               PIC X(120).
           05  CARI-BROKER-REF            PIC X(14).
           05  CARI-CREATED-BY            PIC X(12).
           05  CARI-COUNTRY-CODE          PIC X(2).
           05  CARI-TREATY-REF            PIC X(12).
           05  CARI-UPDATED-TS            PIC X(26).
           05  CARI-FILLER          PIC X(36).
