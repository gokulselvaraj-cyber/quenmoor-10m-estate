      * ==================================================================
      * COPYBOOK : QUOH026E - AMER HULL QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOH026E.
           05  QUOH-REC-TYPE        PIC X(2).
           05  QUOH-QUOTE-NO              PIC X(12).
           05  QUOH-HULL-REF              PIC X(10).
           05  QUOH-PORT-OF-LOADING       PIC X(5).
           05  QUOH-REMARKS               PIC X(120).
           05  QUOH-LIEN-FLAG             PIC X.
           05  QUOH-EXPIRY-DATE           PIC 9(8).
           05  QUOH-EXPIRY-DATE-R REDEFINES QUOH-EXPIRY-DATE.
               10  QUOH-YYYY  PIC 9(4).
               10  QUOH-MM    PIC 99.
               10  QUOH-DD    PIC 99.
           05  QUOH-EFFECTIVE-DATE        PIC 9(8).
           05  QUOH-EFFECTIVE-DATE-R REDEFINES QUOH-EFFECTIVE-DATE.
               10  QUOH-YYYY  PIC 9(4).
               10  QUOH-MM    PIC 99.
               10  QUOH-DD    PIC 99.
           05  QUOH-UPDATED-TS            PIC X(26).
           05  QUOH-SURVEYOR-REF          PIC X(12).
           05  QUOH-FILLER          PIC X(30).
