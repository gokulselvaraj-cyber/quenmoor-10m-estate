      * ==================================================================
      * COPYBOOK : AUDO01U8 - AMER OFFSHORE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDO01U8.
           05  AUDO-REC-TYPE        PIC X(2).
           05  AUDO-AUDIT-NO              PIC X(12).
           05  AUDO-OFFSHORE-REF          PIC X(16).
           05  AUDO-EXPIRY-DATE           PIC 9(8).
           05  AUDO-EXPIRY-DATE-R REDEFINES AUDO-EXPIRY-DATE.
               10  AUDO-YYYY  PIC 9(4).
               10  AUDO-MM    PIC 99.
               10  AUDO-DD    PIC 99.
           05  AUDO-PORT-OF-LOADING       PIC X(5).
           05  AUDO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDO-VOYAGE-REF            PIC X(16).
           05  AUDO-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDO-COUNTRY-CODE          PIC X(2).
           05  AUDO-CREATED-BY            PIC X(12).
           05  AUDO-UPDATED-TS            PIC X(26).
           05  AUDO-REMARKS               PIC X(120).
           05  AUDO-FILLER          PIC X(24).
