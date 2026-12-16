      * ==================================================================
      * COPYBOOK : STAT05I9 - EMEA1TRANSIT STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAT05I9.
           05  STAT-REC-TYPE        PIC X(2).
           05  STAT-STATEMENT-NO          PIC X(12).
           05  STAT-TRANSIT-REF           PIC X(12).
           05  STAT-CANCELLED-FLAG        PIC X.
           05  STAT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  STAT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAT-PERIL-CODE            PIC X(4).
           05  STAT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAT-TREATY-REF            PIC X(12).
           05  STAT-PORT-OF-DISCHARGE     PIC X(5).
           05  STAT-FILLER          PIC X(25).
