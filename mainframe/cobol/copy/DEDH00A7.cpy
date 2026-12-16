      * ==================================================================
      * COPYBOOK : DEDH00A7 - HULL DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDH00A7.
           05  DEDH-REC-TYPE        PIC X(2).
           05  DEDH-DEDUCTIBLE-NO         PIC X(12).
           05  DEDH-HULL-REF              PIC X(10).
           05  DEDH-PERIL-CODE            PIC X(4).
           05  DEDH-INSURED-NAME          PIC X(60).
           05  DEDH-EXPIRY-DATE           PIC 9(8).
           05  DEDH-EXPIRY-DATE-R REDEFINES DEDH-EXPIRY-DATE.
               10  DEDH-YYYY  PIC 9(4).
               10  DEDH-MM    PIC 99.
               10  DEDH-DD    PIC 99.
           05  DEDH-LINE-COUNT            PIC S9(9) COMP.
           05  DEDH-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDH-VESSEL-NAME           PIC X(40).
           05  DEDH-CREATED-TS            PIC X(26).
           05  DEDH-REMARKS               PIC X(120).
           05  DEDH-PRIORITY              PIC S9(9) COMP.
           05  DEDH-QUANTITY              PIC S9(9) COMP.
           05  DEDH-FILLER          PIC X(23).
