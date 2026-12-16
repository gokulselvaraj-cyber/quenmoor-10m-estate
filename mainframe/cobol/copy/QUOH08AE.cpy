      * ==================================================================
      * COPYBOOK : QUOH08AE - GULF1HULL QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOH08AE.
           05  QUOH-REC-TYPE        PIC X(2).
           05  QUOH-QUOTE-NO              PIC X(12).
           05  QUOH-HULL-REF              PIC X(16).
           05  QUOH-EXPIRY-DATE           PIC 9(8).
           05  QUOH-EXPIRY-DATE-R REDEFINES QUOH-EXPIRY-DATE.
               10  QUOH-YYYY  PIC 9(4).
               10  QUOH-MM    PIC 99.
               10  QUOH-DD    PIC 99.
           05  QUOH-COUNTRY-CODE          PIC X(2).
           05  QUOH-CURRENCY-CODE         PIC X(3).
           05  QUOH-CARGO-CLASS           PIC X(4).
           05  QUOH-VESSEL-NAME           PIC X(40).
           05  QUOH-CREATED-BY            PIC X(12).
           05  QUOH-SURVEYOR-REF          PIC X(12).
           05  QUOH-REMARKS               PIC X(120).
           05  QUOH-STATUS-CODE           PIC X(3).
           05  QUOH-FILLER          PIC X(30).
