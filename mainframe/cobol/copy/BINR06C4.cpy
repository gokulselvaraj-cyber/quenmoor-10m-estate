      * ==================================================================
      * COPYBOOK : BINR06C4 - AMER1REINSURANCE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINR06C4.
           05  BINR-REC-TYPE        PIC X(2).
           05  BINR-BINDER-NO             PIC X(12).
           05  BINR-REINSURANCE-REF       PIC X(10).
           05  BINR-CURRENCY-CODE         PIC X(3).
           05  BINR-PORT-OF-DISCHARGE     PIC X(5).
           05  BINR-EFFECTIVE-DATE        PIC 9(8).
           05  BINR-EFFECTIVE-DATE-R REDEFINES BINR-EFFECTIVE-DATE.
               10  BINR-YYYY  PIC 9(4).
               10  BINR-MM    PIC 99.
               10  BINR-DD    PIC 99.
           05  BINR-COUNTRY-CODE          PIC X(2).
           05  BINR-CANCELLED-FLAG        PIC X.
           05  BINR-REMARKS               PIC X(120).
           05  BINR-CREATED-BY            PIC X(12).
           05  BINR-LIEN-FLAG             PIC X.
           05  BINR-FILLER          PIC X(20).
