      * ==================================================================
      * COPYBOOK : PORI01Q2 - AMER INLAND PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORI01Q2.
           05  PORI-REC-TYPE        PIC X(2).
           05  PORI-PORT-NO               PIC X(12).
           05  PORI-INLAND-REF            PIC X(16).
           05  PORI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORI-EFFECTIVE-DATE        PIC 9(8).
           05  PORI-EFFECTIVE-DATE-R REDEFINES PORI-EFFECTIVE-DATE.
               10  PORI-YYYY  PIC 9(4).
               10  PORI-MM    PIC 99.
               10  PORI-DD    PIC 99.
           05  PORI-LIEN-FLAG             PIC X.
           05  PORI-UPDATED-TS            PIC X(26).
           05  PORI-VOYAGE-REF            PIC X(16).
           05  PORI-PORT-OF-LOADING       PIC X(5).
           05  PORI-REMARKS               PIC X(120).
           05  PORI-INSURED-NAME          PIC X(60).
           05  PORI-COUNTRY-CODE          PIC X(2).
           05  PORI-FILLER          PIC X(18).
