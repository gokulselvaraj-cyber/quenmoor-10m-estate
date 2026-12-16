      * ==================================================================
      * COPYBOOK : RATH03RS - GULF HULL RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATH03RS.
           05  RATH-REC-TYPE        PIC X(2).
           05  RATH-RATE-NO               PIC X(12).
           05  RATH-HULL-REF              PIC X(16).
           05  RATH-CREATED-BY            PIC X(12).
           05  RATH-STATUS-CODE           PIC X(3).
           05  RATH-EFFECTIVE-DATE        PIC 9(8).
           05  RATH-EFFECTIVE-DATE-R REDEFINES RATH-EFFECTIVE-DATE.
               10  RATH-YYYY  PIC 9(4).
               10  RATH-MM    PIC 99.
               10  RATH-DD    PIC 99.
           05  RATH-CARGO-CLASS           PIC X(4).
           05  RATH-SETTLEMENT-DATE       PIC 9(8).
           05  RATH-SETTLEMENT-DATE-R REDEFINES RATH-SETTLEMENT-DATE.
               10  RATH-YYYY  PIC 9(4).
               10  RATH-MM    PIC 99.
               10  RATH-DD    PIC 99.
           05  RATH-CONTACT-EMAIL         PIC X(80).
           05  RATH-REMARKS               PIC X(120).
           05  RATH-PERIL-CODE            PIC X(4).
           05  RATH-CANCELLED-FLAG        PIC X.
           05  RATH-CURRENCY-CODE         PIC X(3).
           05  RATH-EXPIRY-DATE           PIC 9(8).
           05  RATH-EXPIRY-DATE-R REDEFINES RATH-EXPIRY-DATE.
               10  RATH-YYYY  PIC 9(4).
               10  RATH-MM    PIC 99.
               10  RATH-DD    PIC 99.
           05  RATH-COUNTRY-CODE          PIC X(2).
           05  RATH-FILLER          PIC X(32).
