      * ==================================================================
      * COPYBOOK : RENB07FT - IBERIA1BROKER RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENB07FT.
           05  RENB-REC-TYPE        PIC X(2).
           05  RENB-RENEWAL-NO            PIC X(12).
           05  RENB-BROKER-REF            PIC X(16).
           05  RENB-STATUS-CODE           PIC X(3).
           05  RENB-PERIL-CODE            PIC X(4).
           05  RENB-VOYAGE-REF            PIC X(16).
           05  RENB-REMARKS               PIC X(120).
           05  RENB-SURVEYOR-REF          PIC X(12).
           05  RENB-CURRENCY-CODE         PIC X(3).
           05  RENB-COUNTRY-CODE          PIC X(2).
           05  RENB-CARGO-CLASS           PIC X(4).
           05  RENB-EXPIRY-DATE           PIC 9(8).
           05  RENB-EXPIRY-DATE-R REDEFINES RENB-EXPIRY-DATE.
               10  RENB-YYYY  PIC 9(4).
               10  RENB-MM    PIC 99.
               10  RENB-DD    PIC 99.
           05  RENB-FILLER          PIC X(33).
