      * ==================================================================
      * COPYBOOK : RATS064S - AMER1STORAGE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATS064S.
           05  RATS-REC-TYPE        PIC X(2).
           05  RATS-RATE-NO               PIC X(12).
           05  RATS-STORAGE-REF           PIC X(10).
           05  RATS-SETTLEMENT-DATE       PIC 9(8).
           05  RATS-SETTLEMENT-DATE-R REDEFINES RATS-SETTLEMENT-DATE.
               10  RATS-YYYY  PIC 9(4).
               10  RATS-MM    PIC 99.
               10  RATS-DD    PIC 99.
           05  RATS-PORT-OF-DISCHARGE     PIC X(5).
           05  RATS-LIEN-FLAG             PIC X.
           05  RATS-PERIL-CODE            PIC X(4).
           05  RATS-SURVEYOR-REF          PIC X(12).
           05  RATS-REMARKS               PIC X(120).
           05  RATS-INSURED-NAME          PIC X(60).
           05  RATS-FILLER          PIC X(20).
