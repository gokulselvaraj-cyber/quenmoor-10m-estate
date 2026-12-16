      * ==================================================================
      * COPYBOOK : SALL05ZL - APAC1LIABILITY SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALL05ZL.
           05  SALL-REC-TYPE        PIC X(2).
           05  SALL-SALVAGE-NO            PIC X(12).
           05  SALL-LIABILITY-REF         PIC X(16).
           05  SALL-SURVEYOR-REF          PIC X(12).
           05  SALL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALL-COUNTRY-CODE          PIC X(2).
           05  SALL-EXPIRY-DATE           PIC 9(8).
           05  SALL-EXPIRY-DATE-R REDEFINES SALL-EXPIRY-DATE.
               10  SALL-YYYY  PIC 9(4).
               10  SALL-MM    PIC 99.
               10  SALL-DD    PIC 99.
           05  SALL-REMARKS               PIC X(120).
           05  SALL-PORT-OF-DISCHARGE     PIC X(5).
           05  SALL-CANCELLED-FLAG        PIC X.
           05  SALL-CARGO-CLASS           PIC X(4).
           05  SALL-CURRENCY-CODE         PIC X(3).
           05  SALL-FILLER          PIC X(25).
