      * ==================================================================
      * COPYBOOK : CONR025M - AMER REINSURANCE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONR025M.
           05  CONR-REC-TYPE        PIC X(2).
           05  CONR-CONTAINER-NO          PIC X(12).
           05  CONR-REINSURANCE-REF       PIC X(16).
           05  CONR-PORT-OF-LOADING       PIC X(5).
           05  CONR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONR-CURRENCY-CODE         PIC X(3).
           05  CONR-PERIL-CODE            PIC X(4).
           05  CONR-COUNTRY-CODE          PIC X(2).
           05  CONR-EFFECTIVE-DATE        PIC 9(8).
           05  CONR-EFFECTIVE-DATE-R REDEFINES CONR-EFFECTIVE-DATE.
               10  CONR-YYYY  PIC 9(4).
               10  CONR-MM    PIC 99.
               10  CONR-DD    PIC 99.
           05  CONR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONR-APPROVED-FLAG         PIC X.
           05  CONR-FILLER          PIC X(26).
