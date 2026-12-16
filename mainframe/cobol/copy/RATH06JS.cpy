      * ==================================================================
      * COPYBOOK : RATH06JS - AMER1HULL RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATH06JS.
           05  RATH-REC-TYPE        PIC X(2).
           05  RATH-RATE-NO               PIC X(12).
           05  RATH-HULL-REF              PIC X(16).
           05  RATH-PORT-OF-DISCHARGE     PIC X(5).
           05  RATH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATH-COUNTRY-CODE          PIC X(2).
           05  RATH-STATUS-CODE           PIC X(3).
           05  RATH-INSURED-NAME          PIC X(60).
           05  RATH-CREATED-TS            PIC X(26).
           05  RATH-EXPIRY-DATE           PIC 9(8).
           05  RATH-EXPIRY-DATE-R REDEFINES RATH-EXPIRY-DATE.
               10  RATH-YYYY  PIC 9(4).
               10  RATH-MM    PIC 99.
               10  RATH-DD    PIC 99.
           05  RATH-CANCELLED-FLAG        PIC X.
           05  RATH-UPDATED-TS            PIC X(26).
           05  RATH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATH-FILLER          PIC X(32).
