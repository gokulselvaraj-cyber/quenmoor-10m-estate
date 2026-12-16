      * ==================================================================
      * COPYBOOK : BINO02L4 - NORDIC OFFSHORE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINO02L4.
           05  BINO-REC-TYPE        PIC X(2).
           05  BINO-BINDER-NO             PIC X(12).
           05  BINO-OFFSHORE-REF          PIC X(10).
           05  BINO-EXPIRY-DATE           PIC 9(8).
           05  BINO-EXPIRY-DATE-R REDEFINES BINO-EXPIRY-DATE.
               10  BINO-YYYY  PIC 9(4).
               10  BINO-MM    PIC 99.
               10  BINO-DD    PIC 99.
           05  BINO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINO-PRIORITY              PIC S9(9) COMP.
           05  BINO-STATUS-CODE           PIC X(3).
           05  BINO-CREATED-TS            PIC X(26).
           05  BINO-REMARKS               PIC X(120).
           05  BINO-PORT-OF-DISCHARGE     PIC X(5).
           05  BINO-UPDATED-TS            PIC X(26).
           05  BINO-PERIL-CODE            PIC X(4).
           05  BINO-COUNTRY-CODE          PIC X(2).
           05  BINO-FILLER          PIC X(32).
