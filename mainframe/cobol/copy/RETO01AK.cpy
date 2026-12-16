      * ==================================================================
      * COPYBOOK : RETO01AK - APAC OFFSHORE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETO01AK.
           05  RETO-REC-TYPE        PIC X(2).
           05  RETO-RETROCESSION-NO       PIC X(12).
           05  RETO-OFFSHORE-REF          PIC X(16).
           05  RETO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETO-LIEN-FLAG             PIC X.
           05  RETO-SETTLEMENT-DATE       PIC 9(8).
           05  RETO-SETTLEMENT-DATE-R REDEFINES RETO-SETTLEMENT-DATE.
               10  RETO-YYYY  PIC 9(4).
               10  RETO-MM    PIC 99.
               10  RETO-DD    PIC 99.
           05  RETO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETO-PORT-OF-LOADING       PIC X(5).
           05  RETO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETO-INSURED-NAME          PIC X(60).
           05  RETO-CURRENCY-CODE         PIC X(3).
           05  RETO-COUNTRY-CODE          PIC X(2).
           05  RETO-EXPIRY-DATE           PIC 9(8).
           05  RETO-EXPIRY-DATE-R REDEFINES RETO-EXPIRY-DATE.
               10  RETO-YYYY  PIC 9(4).
               10  RETO-MM    PIC 99.
               10  RETO-DD    PIC 99.
           05  RETO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETO-FILLER          PIC X(36).
