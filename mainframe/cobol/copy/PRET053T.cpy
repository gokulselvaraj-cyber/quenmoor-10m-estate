      * ==================================================================
      * COPYBOOK : PRET053T - EMEA1TRANSIT PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRET053T.
           05  PRET-REC-TYPE        PIC X(2).
           05  PRET-PREMIUM-NO            PIC X(12).
           05  PRET-TRANSIT-REF           PIC X(12).
           05  PRET-PORT-OF-LOADING       PIC X(5).
           05  PRET-STATUS-CODE           PIC X(3).
           05  PRET-EFFECTIVE-DATE        PIC 9(8).
           05  PRET-EFFECTIVE-DATE-R REDEFINES PRET-EFFECTIVE-DATE.
               10  PRET-YYYY  PIC 9(4).
               10  PRET-MM    PIC 99.
               10  PRET-DD    PIC 99.
           05  PRET-LIEN-FLAG             PIC X.
           05  PRET-COUNTRY-CODE          PIC X(2).
           05  PRET-REMARKS               PIC X(120).
           05  PRET-CANCELLED-FLAG        PIC X.
           05  PRET-FILLER          PIC X(33).
