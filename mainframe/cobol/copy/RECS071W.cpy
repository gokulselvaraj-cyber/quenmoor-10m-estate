      * ==================================================================
      * COPYBOOK : RECS071W - NORDIC1STORAGE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECS071W.
           05  RECS-REC-TYPE        PIC X(2).
           05  RECS-RECOVERY-NO           PIC X(12).
           05  RECS-STORAGE-REF           PIC X(16).
           05  RECS-EFFECTIVE-DATE        PIC 9(8).
           05  RECS-EFFECTIVE-DATE-R REDEFINES RECS-EFFECTIVE-DATE.
               10  RECS-YYYY  PIC 9(4).
               10  RECS-MM    PIC 99.
               10  RECS-DD    PIC 99.
           05  RECS-CREATED-TS            PIC X(26).
           05  RECS-SETTLEMENT-DATE       PIC 9(8).
           05  RECS-SETTLEMENT-DATE-R REDEFINES RECS-SETTLEMENT-DATE.
               10  RECS-YYYY  PIC 9(4).
               10  RECS-MM    PIC 99.
               10  RECS-DD    PIC 99.
           05  RECS-CANCELLED-FLAG        PIC X.
           05  RECS-CONTACT-EMAIL         PIC X(80).
           05  RECS-APPROVED-FLAG         PIC X.
           05  RECS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECS-TREATY-REF            PIC X(12).
           05  RECS-LIEN-FLAG             PIC X.
           05  RECS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECS-PRIORITY              PIC S9(9) COMP.
           05  RECS-FILLER          PIC X(36).
