      * ==================================================================
      * COPYBOOK : AUDI01GW - APAC INLAND AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDI01GW.
           05  AUDI-REC-TYPE        PIC X(2).
           05  AUDI-AUDIT-NO              PIC X(12).
           05  AUDI-INLAND-REF            PIC X(16).
           05  AUDI-QUANTITY              PIC S9(9) COMP.
           05  AUDI-PERIL-CODE            PIC X(4).
           05  AUDI-VESSEL-NAME           PIC X(40).
           05  AUDI-COUNTRY-CODE          PIC X(2).
           05  AUDI-VOYAGE-REF            PIC X(16).
           05  AUDI-CANCELLED-FLAG        PIC X.
           05  AUDI-EFFECTIVE-DATE        PIC 9(8).
           05  AUDI-EFFECTIVE-DATE-R REDEFINES AUDI-EFFECTIVE-DATE.
               10  AUDI-YYYY  PIC 9(4).
               10  AUDI-MM    PIC 99.
               10  AUDI-DD    PIC 99.
           05  AUDI-EXPIRY-DATE           PIC 9(8).
           05  AUDI-EXPIRY-DATE-R REDEFINES AUDI-EXPIRY-DATE.
               10  AUDI-YYYY  PIC 9(4).
               10  AUDI-MM    PIC 99.
               10  AUDI-DD    PIC 99.
           05  AUDI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDI-FILLER          PIC X(24).
