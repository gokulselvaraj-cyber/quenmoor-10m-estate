      * ==================================================================
      * COPYBOOK : RETO056K - EMEA1OFFSHORE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETO056K.
           05  RETO-REC-TYPE        PIC X(2).
           05  RETO-RETROCESSION-NO       PIC X(12).
           05  RETO-OFFSHORE-REF          PIC X(12).
           05  RETO-PERIL-CODE            PIC X(4).
           05  RETO-UPDATED-TS            PIC X(26).
           05  RETO-CREATED-TS            PIC X(26).
           05  RETO-VOYAGE-REF            PIC X(16).
           05  RETO-VESSEL-NAME           PIC X(40).
           05  RETO-COUNTRY-CODE          PIC X(2).
           05  RETO-LIEN-FLAG             PIC X.
           05  RETO-EFFECTIVE-DATE        PIC 9(8).
           05  RETO-EFFECTIVE-DATE-R REDEFINES RETO-EFFECTIVE-DATE.
               10  RETO-YYYY  PIC 9(4).
               10  RETO-MM    PIC 99.
               10  RETO-DD    PIC 99.
           05  RETO-CARGO-CLASS           PIC X(4).
           05  RETO-REMARKS               PIC X(120).
           05  RETO-CREATED-BY            PIC X(12).
           05  RETO-FILLER          PIC X(36).
