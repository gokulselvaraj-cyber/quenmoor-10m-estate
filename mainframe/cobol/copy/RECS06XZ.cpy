      * ==================================================================
      * COPYBOOK : RECS06XZ - NORDIC1STORAGE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECS06XZ.
           05  RECS-REC-TYPE        PIC X(2).
           05  RECS-RECONCILIATION-NO     PIC X(12).
           05  RECS-STORAGE-REF           PIC X(10).
           05  RECS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECS-VOYAGE-REF            PIC X(16).
           05  RECS-CANCELLED-FLAG        PIC X.
           05  RECS-EXPIRY-DATE           PIC 9(8).
           05  RECS-EXPIRY-DATE-R REDEFINES RECS-EXPIRY-DATE.
               10  RECS-YYYY  PIC 9(4).
               10  RECS-MM    PIC 99.
               10  RECS-DD    PIC 99.
           05  RECS-CREATED-TS            PIC X(26).
           05  RECS-PERIL-CODE            PIC X(4).
           05  RECS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECS-FILLER          PIC X(39).
