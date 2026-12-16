      * ==================================================================
      * COPYBOOK : RATR01BG - APAC REINSURANCE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATR01BG.
           05  RATR-REC-TYPE        PIC X(2).
           05  RATR-RATE-NO               PIC X(12).
           05  RATR-REINSURANCE-REF       PIC X(12).
           05  RATR-BROKER-REF            PIC X(14).
           05  RATR-PORT-OF-LOADING       PIC X(5).
           05  RATR-LINE-COUNT            PIC S9(9) COMP.
           05  RATR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATR-APPROVED-FLAG         PIC X.
           05  RATR-VESSEL-NAME           PIC X(40).
           05  RATR-PERIL-CODE            PIC X(4).
           05  RATR-EFFECTIVE-DATE        PIC 9(8).
           05  RATR-EFFECTIVE-DATE-R REDEFINES RATR-EFFECTIVE-DATE.
               10  RATR-YYYY  PIC 9(4).
               10  RATR-MM    PIC 99.
               10  RATR-DD    PIC 99.
           05  RATR-SETTLEMENT-DATE       PIC 9(8).
           05  RATR-SETTLEMENT-DATE-R REDEFINES RATR-SETTLEMENT-DATE.
               10  RATR-YYYY  PIC 9(4).
               10  RATR-MM    PIC 99.
               10  RATR-DD    PIC 99.
           05  RATR-FILLER          PIC X(20).
