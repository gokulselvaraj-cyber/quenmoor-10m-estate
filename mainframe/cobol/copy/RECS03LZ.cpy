      * ==================================================================
      * COPYBOOK : RECS03LZ - GULF STORAGE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECS03LZ.
           05  RECS-REC-TYPE        PIC X(2).
           05  RECS-RECONCILIATION-NO     PIC X(12).
           05  RECS-STORAGE-REF           PIC X(16).
           05  RECS-PORT-OF-LOADING       PIC X(5).
           05  RECS-INSURED-NAME          PIC X(60).
           05  RECS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECS-EFFECTIVE-DATE        PIC 9(8).
           05  RECS-EFFECTIVE-DATE-R REDEFINES RECS-EFFECTIVE-DATE.
               10  RECS-YYYY  PIC 9(4).
               10  RECS-MM    PIC 99.
               10  RECS-DD    PIC 99.
           05  RECS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECS-CANCELLED-FLAG        PIC X.
           05  RECS-BROKER-REF            PIC X(14).
           05  RECS-CONTACT-EMAIL         PIC X(80).
           05  RECS-TREATY-REF            PIC X(12).
           05  RECS-FILLER          PIC X(39).
