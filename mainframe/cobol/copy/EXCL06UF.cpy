      * ==================================================================
      * COPYBOOK : EXCL06UF - NORDIC1LIABILITY EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCL06UF.
           05  EXCL-REC-TYPE        PIC X(2).
           05  EXCL-EXCESS-NO             PIC X(12).
           05  EXCL-LIABILITY-REF         PIC X(16).
           05  EXCL-EXPIRY-DATE           PIC 9(8).
           05  EXCL-EXPIRY-DATE-R REDEFINES EXCL-EXPIRY-DATE.
               10  EXCL-YYYY  PIC 9(4).
               10  EXCL-MM    PIC 99.
               10  EXCL-DD    PIC 99.
           05  EXCL-PERIL-CODE            PIC X(4).
           05  EXCL-SURVEYOR-REF          PIC X(12).
           05  EXCL-CANCELLED-FLAG        PIC X.
           05  EXCL-UPDATED-TS            PIC X(26).
           05  EXCL-EFFECTIVE-DATE        PIC 9(8).
           05  EXCL-EFFECTIVE-DATE-R REDEFINES EXCL-EFFECTIVE-DATE.
               10  EXCL-YYYY  PIC 9(4).
               10  EXCL-MM    PIC 99.
               10  EXCL-DD    PIC 99.
           05  EXCL-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCL-CONTACT-EMAIL         PIC X(80).
           05  EXCL-COUNTRY-CODE          PIC X(2).
           05  EXCL-FILLER          PIC X(31).
