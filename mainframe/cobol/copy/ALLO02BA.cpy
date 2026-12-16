      * ==================================================================
      * COPYBOOK : ALLO02BA - NORDIC OFFSHORE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLO02BA.
           05  ALLO-REC-TYPE        PIC X(2).
           05  ALLO-ALLOCATION-NO         PIC X(12).
           05  ALLO-OFFSHORE-REF          PIC X(10).
           05  ALLO-REMARKS               PIC X(120).
           05  ALLO-BROKER-REF            PIC X(14).
           05  ALLO-EXPIRY-DATE           PIC 9(8).
           05  ALLO-EXPIRY-DATE-R REDEFINES ALLO-EXPIRY-DATE.
               10  ALLO-YYYY  PIC 9(4).
               10  ALLO-MM    PIC 99.
               10  ALLO-DD    PIC 99.
           05  ALLO-EFFECTIVE-DATE        PIC 9(8).
           05  ALLO-EFFECTIVE-DATE-R REDEFINES ALLO-EFFECTIVE-DATE.
               10  ALLO-YYYY  PIC 9(4).
               10  ALLO-MM    PIC 99.
               10  ALLO-DD    PIC 99.
           05  ALLO-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLO-COUNTRY-CODE          PIC X(2).
           05  ALLO-CURRENCY-CODE         PIC X(3).
           05  ALLO-CARGO-CLASS           PIC X(4).
           05  ALLO-FILLER          PIC X(38).
