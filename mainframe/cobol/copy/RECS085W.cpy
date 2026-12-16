      * ==================================================================
      * COPYBOOK : RECS085W - GULF1STORAGE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECS085W.
           05  RECS-REC-TYPE        PIC X(2).
           05  RECS-RECOVERY-NO           PIC X(12).
           05  RECS-STORAGE-REF           PIC X(16).
           05  RECS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECS-APPROVED-FLAG         PIC X.
           05  RECS-UPDATED-TS            PIC X(26).
           05  RECS-TREATY-REF            PIC X(12).
           05  RECS-EXPIRY-DATE           PIC 9(8).
           05  RECS-EXPIRY-DATE-R REDEFINES RECS-EXPIRY-DATE.
               10  RECS-YYYY  PIC 9(4).
               10  RECS-MM    PIC 99.
               10  RECS-DD    PIC 99.
           05  RECS-PORT-OF-DISCHARGE     PIC X(5).
           05  RECS-EFFECTIVE-DATE        PIC 9(8).
           05  RECS-EFFECTIVE-DATE-R REDEFINES RECS-EFFECTIVE-DATE.
               10  RECS-YYYY  PIC 9(4).
               10  RECS-MM    PIC 99.
               10  RECS-DD    PIC 99.
           05  RECS-CURRENCY-CODE         PIC X(3).
           05  RECS-CREATED-TS            PIC X(26).
           05  RECS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECS-SURVEYOR-REF          PIC X(12).
           05  RECS-FILLER          PIC X(36).
