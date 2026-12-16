      * ==================================================================
      * COPYBOOK : EXCH05LD - APAC1HULL EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCH05LD.
           05  EXCH-REC-TYPE        PIC X(2).
           05  EXCH-EXCLUSION-NO          PIC X(12).
           05  EXCH-HULL-REF              PIC X(12).
           05  EXCH-APPROVED-FLAG         PIC X.
           05  EXCH-CREATED-BY            PIC X(12).
           05  EXCH-SURVEYOR-REF          PIC X(12).
           05  EXCH-CURRENCY-CODE         PIC X(3).
           05  EXCH-PERIL-CODE            PIC X(4).
           05  EXCH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCH-PORT-OF-LOADING       PIC X(5).
           05  EXCH-EFFECTIVE-DATE        PIC 9(8).
           05  EXCH-EFFECTIVE-DATE-R REDEFINES EXCH-EFFECTIVE-DATE.
               10  EXCH-YYYY  PIC 9(4).
               10  EXCH-MM    PIC 99.
               10  EXCH-DD    PIC 99.
           05  EXCH-REMARKS               PIC X(120).
           05  EXCH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCH-FILLER          PIC X(17).
