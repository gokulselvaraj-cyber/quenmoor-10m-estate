      * ==================================================================
      * COPYBOOK : STAT03U9 - GULF TRANSIT STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAT03U9.
           05  STAT-REC-TYPE        PIC X(2).
           05  STAT-STATEMENT-NO          PIC X(12).
           05  STAT-TRANSIT-REF           PIC X(16).
           05  STAT-APPROVED-FLAG         PIC X.
           05  STAT-CANCELLED-FLAG        PIC X.
           05  STAT-INSURED-NAME          PIC X(60).
           05  STAT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAT-TREATY-REF            PIC X(12).
           05  STAT-UPDATED-TS            PIC X(26).
           05  STAT-LINE-COUNT            PIC S9(9) COMP.
           05  STAT-FILLER          PIC X(25).
