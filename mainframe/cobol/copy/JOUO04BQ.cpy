      * ==================================================================
      * COPYBOOK : JOUO04BQ - BALTIC OFFSHORE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUO04BQ.
           05  JOUO-REC-TYPE        PIC X(2).
           05  JOUO-JOURNAL-NO            PIC X(12).
           05  JOUO-OFFSHORE-REF          PIC X(12).
           05  JOUO-EFFECTIVE-DATE        PIC 9(8).
           05  JOUO-EFFECTIVE-DATE-R REDEFINES JOUO-EFFECTIVE-DATE.
               10  JOUO-YYYY  PIC 9(4).
               10  JOUO-MM    PIC 99.
               10  JOUO-DD    PIC 99.
           05  JOUO-REMARKS               PIC X(120).
           05  JOUO-UPDATED-TS            PIC X(26).
           05  JOUO-TREATY-REF            PIC X(12).
           05  JOUO-CURRENCY-CODE         PIC X(3).
           05  JOUO-CONTACT-EMAIL         PIC X(80).
           05  JOUO-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUO-FILLER          PIC X(30).
