      * ==================================================================
      * COPYBOOK : QUOP05P2 - APAC1PROJECT QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOP05P2.
           05  QUOP-REC-TYPE        PIC X(2).
           05  QUOP-QUOTE-NO              PIC X(12).
           05  QUOP-PROJECT-REF           PIC X(12).
           05  QUOP-VOYAGE-REF            PIC X(16).
           05  QUOP-APPROVED-FLAG         PIC X.
           05  QUOP-SETTLEMENT-DATE       PIC 9(8).
           05  QUOP-SETTLEMENT-DATE-R REDEFINES QUOP-SETTLEMENT-DATE.
               10  QUOP-YYYY  PIC 9(4).
               10  QUOP-MM    PIC 99.
               10  QUOP-DD    PIC 99.
           05  QUOP-COUNTRY-CODE          PIC X(2).
           05  QUOP-CURRENCY-CODE         PIC X(3).
           05  QUOP-CANCELLED-FLAG        PIC X.
           05  QUOP-CARGO-CLASS           PIC X(4).
           05  QUOP-PORT-OF-LOADING       PIC X(5).
           05  QUOP-PERIL-CODE            PIC X(4).
           05  QUOP-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOP-FILLER          PIC X(30).
