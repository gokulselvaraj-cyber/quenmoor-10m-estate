      * ==================================================================
      * COPYBOOK : RATI01N4 - APAC INLAND RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATI01N4.
           05  RATI-REC-TYPE        PIC X(2).
           05  RATI-RATE-NO               PIC X(12).
           05  RATI-INLAND-REF            PIC X(10).
           05  RATI-EFFECTIVE-DATE        PIC 9(8).
           05  RATI-EFFECTIVE-DATE-R REDEFINES RATI-EFFECTIVE-DATE.
               10  RATI-YYYY  PIC 9(4).
               10  RATI-MM    PIC 99.
               10  RATI-DD    PIC 99.
           05  RATI-COUNTRY-CODE          PIC X(2).
           05  RATI-LIEN-FLAG             PIC X.
           05  RATI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATI-VOYAGE-REF            PIC X(16).
           05  RATI-CANCELLED-FLAG        PIC X.
           05  RATI-PORT-OF-DISCHARGE     PIC X(5).
           05  RATI-BROKER-REF            PIC X(14).
           05  RATI-FILLER          PIC X(32).
