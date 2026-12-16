      * ==================================================================
      * COPYBOOK : PRET06RT - NORDIC1TRANSIT PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRET06RT.
           05  PRET-REC-TYPE        PIC X(2).
           05  PRET-PREMIUM-NO            PIC X(12).
           05  PRET-TRANSIT-REF           PIC X(10).
           05  PRET-PORT-OF-DISCHARGE     PIC X(5).
           05  PRET-COUNTRY-CODE          PIC X(2).
           05  PRET-PERIL-CODE            PIC X(4).
           05  PRET-CURRENCY-CODE         PIC X(3).
           05  PRET-INSURED-NAME          PIC X(60).
           05  PRET-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PRET-APPROVED-FLAG         PIC X.
           05  PRET-FILLER          PIC X(33).
