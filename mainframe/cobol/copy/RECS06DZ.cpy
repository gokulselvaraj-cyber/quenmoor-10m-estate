      * ==================================================================
      * COPYBOOK : RECS06DZ - AMER1STORAGE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECS06DZ.
           05  RECS-REC-TYPE        PIC X(2).
           05  RECS-RECONCILIATION-NO     PIC X(12).
           05  RECS-STORAGE-REF           PIC X(16).
           05  RECS-PERIL-CODE            PIC X(4).
           05  RECS-SETTLEMENT-DATE       PIC 9(8).
           05  RECS-SETTLEMENT-DATE-R REDEFINES RECS-SETTLEMENT-DATE.
               10  RECS-YYYY  PIC 9(4).
               10  RECS-MM    PIC 99.
               10  RECS-DD    PIC 99.
           05  RECS-PORT-OF-DISCHARGE     PIC X(5).
           05  RECS-APPROVED-FLAG         PIC X.
           05  RECS-BROKER-REF            PIC X(14).
           05  RECS-QUANTITY              PIC S9(9) COMP.
           05  RECS-EFFECTIVE-DATE        PIC 9(8).
           05  RECS-EFFECTIVE-DATE-R REDEFINES RECS-EFFECTIVE-DATE.
               10  RECS-YYYY  PIC 9(4).
               10  RECS-MM    PIC 99.
               10  RECS-DD    PIC 99.
           05  RECS-FILLER          PIC X(39).
