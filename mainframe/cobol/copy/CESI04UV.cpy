      * ==================================================================
      * COPYBOOK : CESI04UV - LEVANT INLAND CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESI04UV.
           05  CESI-REC-TYPE        PIC X(2).
           05  CESI-CESSION-NO            PIC X(12).
           05  CESI-INLAND-REF            PIC X(16).
           05  CESI-PORT-OF-LOADING       PIC X(5).
           05  CESI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CESI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESI-REMARKS               PIC X(120).
           05  CESI-EXPIRY-DATE           PIC 9(8).
           05  CESI-EXPIRY-DATE-R REDEFINES CESI-EXPIRY-DATE.
               10  CESI-YYYY  PIC 9(4).
               10  CESI-MM    PIC 99.
               10  CESI-DD    PIC 99.
           05  CESI-INSURED-NAME          PIC X(60).
           05  CESI-PORT-OF-DISCHARGE     PIC X(5).
           05  CESI-LIEN-FLAG             PIC X.
           05  CESI-COUNTRY-CODE          PIC X(2).
           05  CESI-CREATED-TS            PIC X(26).
           05  CESI-LINE-COUNT            PIC S9(9) COMP.
           05  CESI-FILLER          PIC X(23).
