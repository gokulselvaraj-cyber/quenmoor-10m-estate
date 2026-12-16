      * ==================================================================
      * COPYBOOK : CESH06ZJ - NORDIC1HULL CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESH06ZJ.
           05  CESH-REC-TYPE        PIC X(2).
           05  CESH-CESSION-NO            PIC X(12).
           05  CESH-HULL-REF              PIC X(10).
           05  CESH-PORT-OF-LOADING       PIC X(5).
           05  CESH-EXPIRY-DATE           PIC 9(8).
           05  CESH-EXPIRY-DATE-R REDEFINES CESH-EXPIRY-DATE.
               10  CESH-YYYY  PIC 9(4).
               10  CESH-MM    PIC 99.
               10  CESH-DD    PIC 99.
           05  CESH-CURRENCY-CODE         PIC X(3).
           05  CESH-UPDATED-TS            PIC X(26).
           05  CESH-CONTACT-EMAIL         PIC X(80).
           05  CESH-COUNTRY-CODE          PIC X(2).
           05  CESH-LIEN-FLAG             PIC X.
           05  CESH-APPROVED-FLAG         PIC X.
           05  CESH-FILLER          PIC X(23).
