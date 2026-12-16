      * ==================================================================
      * COPYBOOK : CURH089F - GULF1HULL CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURH089F.
           05  CURH-REC-TYPE        PIC X(2).
           05  CURH-CURRENCY-NO           PIC X(12).
           05  CURH-HULL-REF              PIC X(10).
           05  CURH-CANCELLED-FLAG        PIC X.
           05  CURH-TREATY-REF            PIC X(12).
           05  CURH-REMARKS               PIC X(120).
           05  CURH-COUNTRY-CODE          PIC X(2).
           05  CURH-SETTLEMENT-DATE       PIC 9(8).
           05  CURH-SETTLEMENT-DATE-R REDEFINES CURH-SETTLEMENT-DATE.
               10  CURH-YYYY  PIC 9(4).
               10  CURH-MM    PIC 99.
               10  CURH-DD    PIC 99.
           05  CURH-PORT-OF-DISCHARGE     PIC X(5).
           05  CURH-INSURED-NAME          PIC X(60).
           05  CURH-FILLER          PIC X(19).
