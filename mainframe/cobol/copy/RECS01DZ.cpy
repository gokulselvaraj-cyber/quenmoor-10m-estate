      * ==================================================================
      * COPYBOOK : RECS01DZ - APAC STORAGE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECS01DZ.
           05  RECS-REC-TYPE        PIC X(2).
           05  RECS-RECONCILIATION-NO     PIC X(12).
           05  RECS-STORAGE-REF           PIC X(12).
           05  RECS-CANCELLED-FLAG        PIC X.
           05  RECS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECS-CARGO-CLASS           PIC X(4).
           05  RECS-CREATED-BY            PIC X(12).
           05  RECS-APPROVED-FLAG         PIC X.
           05  RECS-TREATY-REF            PIC X(12).
           05  RECS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECS-CREATED-TS            PIC X(26).
           05  RECS-FILLER          PIC X(39).
