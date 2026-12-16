      * ==================================================================
      * COPYBOOK : HOLI04NN - LEVANT INLAND HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLI04NN.
           05  HOLI-REC-TYPE        PIC X(2).
           05  HOLI-HOLD-NO               PIC X(12).
           05  HOLI-INLAND-REF            PIC X(16).
           05  HOLI-REMARKS               PIC X(120).
           05  HOLI-STATUS-CODE           PIC X(3).
           05  HOLI-PORT-OF-LOADING       PIC X(5).
           05  HOLI-INSURED-NAME          PIC X(60).
           05  HOLI-EFFECTIVE-DATE        PIC 9(8).
           05  HOLI-EFFECTIVE-DATE-R REDEFINES HOLI-EFFECTIVE-DATE.
               10  HOLI-YYYY  PIC 9(4).
               10  HOLI-MM    PIC 99.
               10  HOLI-DD    PIC 99.
           05  HOLI-EXPIRY-DATE           PIC 9(8).
           05  HOLI-EXPIRY-DATE-R REDEFINES HOLI-EXPIRY-DATE.
               10  HOLI-YYYY  PIC 9(4).
               10  HOLI-MM    PIC 99.
               10  HOLI-DD    PIC 99.
           05  HOLI-UPDATED-TS            PIC X(26).
           05  HOLI-CREATED-BY            PIC X(12).
           05  HOLI-COUNTRY-CODE          PIC X(2).
           05  HOLI-FILLER          PIC X(27).
