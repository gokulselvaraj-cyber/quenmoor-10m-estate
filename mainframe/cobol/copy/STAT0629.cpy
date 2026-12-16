      * ==================================================================
      * COPYBOOK : STAT0629 - APAC1TRANSIT STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAT0629.
           05  STAT-REC-TYPE        PIC X(2).
           05  STAT-STATEMENT-NO          PIC X(12).
           05  STAT-TRANSIT-REF           PIC X(16).
           05  STAT-PRIORITY              PIC S9(9) COMP.
           05  STAT-SETTLEMENT-DATE       PIC 9(8).
           05  STAT-SETTLEMENT-DATE-R REDEFINES STAT-SETTLEMENT-DATE.
               10  STAT-YYYY  PIC 9(4).
               10  STAT-MM    PIC 99.
               10  STAT-DD    PIC 99.
           05  STAT-CANCELLED-FLAG        PIC X.
           05  STAT-APPROVED-FLAG         PIC X.
           05  STAT-TREATY-REF            PIC X(12).
           05  STAT-QUANTITY              PIC S9(9) COMP.
           05  STAT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  STAT-FILLER          PIC X(25).
