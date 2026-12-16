      * ==================================================================
      * COPYBOOK : RATO06GG - AMER1OFFSHORE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATO06GG.
           05  RATO-REC-TYPE        PIC X(2).
           05  RATO-RATE-NO               PIC X(12).
           05  RATO-OFFSHORE-REF          PIC X(12).
           05  RATO-PRIORITY              PIC S9(9) COMP.
           05  RATO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATO-CURRENCY-CODE         PIC X(3).
           05  RATO-VOYAGE-REF            PIC X(16).
           05  RATO-EXPIRY-DATE           PIC 9(8).
           05  RATO-EXPIRY-DATE-R REDEFINES RATO-EXPIRY-DATE.
               10  RATO-YYYY  PIC 9(4).
               10  RATO-MM    PIC 99.
               10  RATO-DD    PIC 99.
           05  RATO-APPROVED-FLAG         PIC X.
           05  RATO-PORT-OF-LOADING       PIC X(5).
           05  RATO-CANCELLED-FLAG        PIC X.
           05  RATO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATO-INSURED-NAME          PIC X(60).
           05  RATO-UPDATED-TS            PIC X(26).
           05  RATO-FILLER          PIC X(32).
