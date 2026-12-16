      * ==================================================================
      * COPYBOOK : TREO0198 - APAC OFFSHORE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREO0198.
           05  TREO-REC-TYPE        PIC X(2).
           05  TREO-TREATY-NO             PIC X(12).
           05  TREO-OFFSHORE-REF          PIC X(10).
           05  TREO-UPDATED-TS            PIC X(26).
           05  TREO-APPROVED-FLAG         PIC X.
           05  TREO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREO-PRIORITY              PIC S9(9) COMP.
           05  TREO-EFFECTIVE-DATE        PIC 9(8).
           05  TREO-EFFECTIVE-DATE-R REDEFINES TREO-EFFECTIVE-DATE.
               10  TREO-YYYY  PIC 9(4).
               10  TREO-MM    PIC 99.
               10  TREO-DD    PIC 99.
           05  TREO-COUNTRY-CODE          PIC X(2).
           05  TREO-EXPIRY-DATE           PIC 9(8).
           05  TREO-EXPIRY-DATE-R REDEFINES TREO-EXPIRY-DATE.
               10  TREO-YYYY  PIC 9(4).
               10  TREO-MM    PIC 99.
               10  TREO-DD    PIC 99.
           05  TREO-PERIL-CODE            PIC X(4).
           05  TREO-FILLER          PIC X(36).
