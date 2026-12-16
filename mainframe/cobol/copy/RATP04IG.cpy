      * ==================================================================
      * COPYBOOK : RATP04IG - LEVANT PROJECT RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATP04IG.
           05  RATP-REC-TYPE        PIC X(2).
           05  RATP-RATE-NO               PIC X(12).
           05  RATP-PROJECT-REF           PIC X(16).
           05  RATP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATP-CREATED-BY            PIC X(12).
           05  RATP-EXPIRY-DATE           PIC 9(8).
           05  RATP-EXPIRY-DATE-R REDEFINES RATP-EXPIRY-DATE.
               10  RATP-YYYY  PIC 9(4).
               10  RATP-MM    PIC 99.
               10  RATP-DD    PIC 99.
           05  RATP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATP-UPDATED-TS            PIC X(26).
           05  RATP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATP-INSURED-NAME          PIC X(60).
           05  RATP-COUNTRY-CODE          PIC X(2).
           05  RATP-PORT-OF-DISCHARGE     PIC X(5).
           05  RATP-FILLER          PIC X(32).
