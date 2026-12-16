      * ==================================================================
      * COPYBOOK : JOUO02NQ - NORDIC OFFSHORE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUO02NQ.
           05  JOUO-REC-TYPE        PIC X(2).
           05  JOUO-JOURNAL-NO            PIC X(12).
           05  JOUO-OFFSHORE-REF          PIC X(12).
           05  JOUO-PERIL-CODE            PIC X(4).
           05  JOUO-CONTACT-EMAIL         PIC X(80).
           05  JOUO-TREATY-REF            PIC X(12).
           05  JOUO-BROKER-REF            PIC X(14).
           05  JOUO-LIEN-FLAG             PIC X.
           05  JOUO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUO-COUNTRY-CODE          PIC X(2).
           05  JOUO-STATUS-CODE           PIC X(3).
           05  JOUO-VESSEL-NAME           PIC X(40).
           05  JOUO-EFFECTIVE-DATE        PIC 9(8).
           05  JOUO-EFFECTIVE-DATE-R REDEFINES JOUO-EFFECTIVE-DATE.
               10  JOUO-YYYY  PIC 9(4).
               10  JOUO-MM    PIC 99.
               10  JOUO-DD    PIC 99.
           05  JOUO-CURRENCY-CODE         PIC X(3).
           05  JOUO-VOYAGE-REF            PIC X(16).
           05  JOUO-FILLER          PIC X(30).
