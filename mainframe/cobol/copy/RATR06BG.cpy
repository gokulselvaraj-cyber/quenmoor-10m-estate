      * ==================================================================
      * COPYBOOK : RATR06BG - AMER1REINSURANCE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATR06BG.
           05  RATR-REC-TYPE        PIC X(2).
           05  RATR-RATE-NO               PIC X(12).
           05  RATR-REINSURANCE-REF       PIC X(16).
           05  RATR-PERIL-CODE            PIC X(4).
           05  RATR-CREATED-TS            PIC X(26).
           05  RATR-EXPIRY-DATE           PIC 9(8).
           05  RATR-EXPIRY-DATE-R REDEFINES RATR-EXPIRY-DATE.
               10  RATR-YYYY  PIC 9(4).
               10  RATR-MM    PIC 99.
               10  RATR-DD    PIC 99.
           05  RATR-CREATED-BY            PIC X(12).
           05  RATR-CANCELLED-FLAG        PIC X.
           05  RATR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATR-FILLER          PIC X(20).
