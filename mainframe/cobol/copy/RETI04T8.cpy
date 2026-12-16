      * ==================================================================
      * COPYBOOK : RETI04T8 - LEVANT INLAND RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETI04T8.
           05  RETI-REC-TYPE        PIC X(2).
           05  RETI-RETROCESSION-NO       PIC X(12).
           05  RETI-INLAND-REF            PIC X(16).
           05  RETI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETI-CARGO-CLASS           PIC X(4).
           05  RETI-EXPIRY-DATE           PIC 9(8).
           05  RETI-EXPIRY-DATE-R REDEFINES RETI-EXPIRY-DATE.
               10  RETI-YYYY  PIC 9(4).
               10  RETI-MM    PIC 99.
               10  RETI-DD    PIC 99.
           05  RETI-PRIORITY              PIC S9(9) COMP.
           05  RETI-CURRENCY-CODE         PIC X(3).
           05  RETI-EFFECTIVE-DATE        PIC 9(8).
           05  RETI-EFFECTIVE-DATE-R REDEFINES RETI-EFFECTIVE-DATE.
               10  RETI-YYYY  PIC 9(4).
               10  RETI-MM    PIC 99.
               10  RETI-DD    PIC 99.
           05  RETI-PERIL-CODE            PIC X(4).
           05  RETI-COUNTRY-CODE          PIC X(2).
           05  RETI-FILLER          PIC X(36).
