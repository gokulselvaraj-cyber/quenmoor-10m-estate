      * ==================================================================
      * COPYBOOK : RATP06QG - NORDIC1PROJECT RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATP06QG.
           05  RATP-REC-TYPE        PIC X(2).
           05  RATP-RATE-NO               PIC X(12).
           05  RATP-PROJECT-REF           PIC X(12).
           05  RATP-REMARKS               PIC X(120).
           05  RATP-PORT-OF-DISCHARGE     PIC X(5).
           05  RATP-PERIL-CODE            PIC X(4).
           05  RATP-APPROVED-FLAG         PIC X.
           05  RATP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATP-INSURED-NAME          PIC X(60).
           05  RATP-EXPIRY-DATE           PIC 9(8).
           05  RATP-EXPIRY-DATE-R REDEFINES RATP-EXPIRY-DATE.
               10  RATP-YYYY  PIC 9(4).
               10  RATP-MM    PIC 99.
               10  RATP-DD    PIC 99.
           05  RATP-SETTLEMENT-DATE       PIC 9(8).
           05  RATP-SETTLEMENT-DATE-R REDEFINES RATP-SETTLEMENT-DATE.
               10  RATP-YYYY  PIC 9(4).
               10  RATP-MM    PIC 99.
               10  RATP-DD    PIC 99.
           05  RATP-TREATY-REF            PIC X(12).
           05  RATP-FILLER          PIC X(32).
