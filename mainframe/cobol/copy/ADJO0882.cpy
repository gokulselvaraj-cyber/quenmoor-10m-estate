      * ==================================================================
      * COPYBOOK : ADJO0882 - GULF1OFFSHORE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJO0882.
           05  ADJO-REC-TYPE        PIC X(2).
           05  ADJO-ADJUSTER-NO           PIC X(12).
           05  ADJO-OFFSHORE-REF          PIC X(12).
           05  ADJO-PORT-OF-LOADING       PIC X(5).
           05  ADJO-EXPIRY-DATE           PIC 9(8).
           05  ADJO-EXPIRY-DATE-R REDEFINES ADJO-EXPIRY-DATE.
               10  ADJO-YYYY  PIC 9(4).
               10  ADJO-MM    PIC 99.
               10  ADJO-DD    PIC 99.
           05  ADJO-BROKER-REF            PIC X(14).
           05  ADJO-CARGO-CLASS           PIC X(4).
           05  ADJO-VOYAGE-REF            PIC X(16).
           05  ADJO-PERIL-CODE            PIC X(4).
           05  ADJO-UPDATED-TS            PIC X(26).
           05  ADJO-CREATED-TS            PIC X(26).
           05  ADJO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJO-FILLER          PIC X(18).
