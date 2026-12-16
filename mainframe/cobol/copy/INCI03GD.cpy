      * ==================================================================
      * COPYBOOK : INCI03GD - GULF INLAND INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCI03GD.
           05  INCI-REC-TYPE        PIC X(2).
           05  INCI-INCIDENT-NO           PIC X(12).
           05  INCI-INLAND-REF            PIC X(12).
           05  INCI-CANCELLED-FLAG        PIC X.
           05  INCI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCI-EFFECTIVE-DATE        PIC 9(8).
           05  INCI-EFFECTIVE-DATE-R REDEFINES INCI-EFFECTIVE-DATE.
               10  INCI-YYYY  PIC 9(4).
               10  INCI-MM    PIC 99.
               10  INCI-DD    PIC 99.
           05  INCI-CONTACT-EMAIL         PIC X(80).
           05  INCI-PERIL-CODE            PIC X(4).
           05  INCI-CREATED-TS            PIC X(26).
           05  INCI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCI-COUNTRY-CODE          PIC X(2).
           05  INCI-EXPIRY-DATE           PIC 9(8).
           05  INCI-EXPIRY-DATE-R REDEFINES INCI-EXPIRY-DATE.
               10  INCI-YYYY  PIC 9(4).
               10  INCI-MM    PIC 99.
               10  INCI-DD    PIC 99.
           05  INCI-FILLER          PIC X(29).
