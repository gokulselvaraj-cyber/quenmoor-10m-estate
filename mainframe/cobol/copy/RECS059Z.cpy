      * ==================================================================
      * COPYBOOK : RECS059Z - EMEA1STORAGE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECS059Z.
           05  RECS-REC-TYPE        PIC X(2).
           05  RECS-RECONCILIATION-NO     PIC X(12).
           05  RECS-STORAGE-REF           PIC X(10).
           05  RECS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECS-PRIORITY              PIC S9(9) COMP.
           05  RECS-LINE-COUNT            PIC S9(9) COMP.
           05  RECS-CURRENCY-CODE         PIC X(3).
           05  RECS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECS-CONTACT-EMAIL         PIC X(80).
           05  RECS-PERIL-CODE            PIC X(4).
           05  RECS-REMARKS               PIC X(120).
           05  RECS-TREATY-REF            PIC X(12).
           05  RECS-APPROVED-FLAG         PIC X.
           05  RECS-INSURED-NAME          PIC X(60).
           05  RECS-FILLER          PIC X(39).
