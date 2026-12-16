      * ==================================================================
      * COPYBOOK : RATH05ZS - APAC1HULL RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATH05ZS.
           05  RATH-REC-TYPE        PIC X(2).
           05  RATH-RATE-NO               PIC X(12).
           05  RATH-HULL-REF              PIC X(12).
           05  RATH-SURVEYOR-REF          PIC X(12).
           05  RATH-INSURED-NAME          PIC X(60).
           05  RATH-COUNTRY-CODE          PIC X(2).
           05  RATH-APPROVED-FLAG         PIC X.
           05  RATH-UPDATED-TS            PIC X(26).
           05  RATH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATH-BROKER-REF            PIC X(14).
           05  RATH-REMARKS               PIC X(120).
           05  RATH-QUANTITY              PIC S9(9) COMP.
           05  RATH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATH-PERIL-CODE            PIC X(4).
           05  RATH-EFFECTIVE-DATE        PIC 9(8).
           05  RATH-EFFECTIVE-DATE-R REDEFINES RATH-EFFECTIVE-DATE.
               10  RATH-YYYY  PIC 9(4).
               10  RATH-MM    PIC 99.
               10  RATH-DD    PIC 99.
           05  RATH-FILLER          PIC X(32).
