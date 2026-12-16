      * ==================================================================
      * COPYBOOK : RENH05YH - APAC1HULL RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENH05YH.
           05  RENH-REC-TYPE        PIC X(2).
           05  RENH-RENEWAL-NO            PIC X(12).
           05  RENH-HULL-REF              PIC X(16).
           05  RENH-QUANTITY              PIC S9(9) COMP.
           05  RENH-COUNTRY-CODE          PIC X(2).
           05  RENH-EFFECTIVE-DATE        PIC 9(8).
           05  RENH-EFFECTIVE-DATE-R REDEFINES RENH-EFFECTIVE-DATE.
               10  RENH-YYYY  PIC 9(4).
               10  RENH-MM    PIC 99.
               10  RENH-DD    PIC 99.
           05  RENH-PERIL-CODE            PIC X(4).
           05  RENH-SURVEYOR-REF          PIC X(12).
           05  RENH-CREATED-BY            PIC X(12).
           05  RENH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENH-INSURED-NAME          PIC X(60).
           05  RENH-PORT-OF-DISCHARGE     PIC X(5).
           05  RENH-BROKER-REF            PIC X(14).
           05  RENH-FILLER          PIC X(33).
