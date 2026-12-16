      * ==================================================================
      * COPYBOOK : CESO04O7 - LEVANT OFFSHORE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESO04O7.
           05  CESO-REC-TYPE        PIC X(2).
           05  CESO-CESSION-NO            PIC X(12).
           05  CESO-OFFSHORE-REF          PIC X(12).
           05  CESO-EFFECTIVE-DATE        PIC 9(8).
           05  CESO-EFFECTIVE-DATE-R REDEFINES CESO-EFFECTIVE-DATE.
               10  CESO-YYYY  PIC 9(4).
               10  CESO-MM    PIC 99.
               10  CESO-DD    PIC 99.
           05  CESO-UPDATED-TS            PIC X(26).
           05  CESO-CURRENCY-CODE         PIC X(3).
           05  CESO-LIEN-FLAG             PIC X.
           05  CESO-VOYAGE-REF            PIC X(16).
           05  CESO-BROKER-REF            PIC X(14).
           05  CESO-COUNTRY-CODE          PIC X(2).
           05  CESO-VESSEL-NAME           PIC X(40).
           05  CESO-SURVEYOR-REF          PIC X(12).
           05  CESO-QUANTITY              PIC S9(9) COMP.
           05  CESO-FILLER          PIC X(23).
