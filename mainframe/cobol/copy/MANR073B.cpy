      * ==================================================================
      * COPYBOOK : MANR073B - NORDIC1REINSURANCE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANR073B.
           05  MANR-REC-TYPE        PIC X(2).
           05  MANR-MANIFEST-NO           PIC X(12).
           05  MANR-REINSURANCE-REF       PIC X(10).
           05  MANR-INSURED-NAME          PIC X(60).
           05  MANR-CREATED-TS            PIC X(26).
           05  MANR-COUNTRY-CODE          PIC X(2).
           05  MANR-PORT-OF-DISCHARGE     PIC X(5).
           05  MANR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANR-QUANTITY              PIC S9(9) COMP.
           05  MANR-EFFECTIVE-DATE        PIC 9(8).
           05  MANR-EFFECTIVE-DATE-R REDEFINES MANR-EFFECTIVE-DATE.
               10  MANR-YYYY  PIC 9(4).
               10  MANR-MM    PIC 99.
               10  MANR-DD    PIC 99.
           05  MANR-TREATY-REF            PIC X(12).
           05  MANR-EXPIRY-DATE           PIC 9(8).
           05  MANR-EXPIRY-DATE-R REDEFINES MANR-EXPIRY-DATE.
               10  MANR-YYYY  PIC 9(4).
               10  MANR-MM    PIC 99.
               10  MANR-DD    PIC 99.
           05  MANR-VESSEL-NAME           PIC X(40).
           05  MANR-FILLER          PIC X(39).
