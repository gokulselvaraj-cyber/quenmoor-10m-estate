      * ==================================================================
      * COPYBOOK : RATH073S - NORDIC1HULL RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATH073S.
           05  RATH-REC-TYPE        PIC X(2).
           05  RATH-RATE-NO               PIC X(12).
           05  RATH-HULL-REF              PIC X(10).
           05  RATH-BROKER-REF            PIC X(14).
           05  RATH-SETTLEMENT-DATE       PIC 9(8).
           05  RATH-SETTLEMENT-DATE-R REDEFINES RATH-SETTLEMENT-DATE.
               10  RATH-YYYY  PIC 9(4).
               10  RATH-MM    PIC 99.
               10  RATH-DD    PIC 99.
           05  RATH-CREATED-BY            PIC X(12).
           05  RATH-COUNTRY-CODE          PIC X(2).
           05  RATH-CANCELLED-FLAG        PIC X.
           05  RATH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATH-PORT-OF-DISCHARGE     PIC X(5).
           05  RATH-FILLER          PIC X(32).
