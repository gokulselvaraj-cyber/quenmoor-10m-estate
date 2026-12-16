      * ==================================================================
      * COPYBOOK : STAT03A9 - IBERIA TRANSIT STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAT03A9.
           05  STAT-REC-TYPE        PIC X(2).
           05  STAT-STATEMENT-NO          PIC X(12).
           05  STAT-TRANSIT-REF           PIC X(10).
           05  STAT-PORT-OF-DISCHARGE     PIC X(5).
           05  STAT-SURVEYOR-REF          PIC X(12).
           05  STAT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  STAT-VOYAGE-REF            PIC X(16).
           05  STAT-LINE-COUNT            PIC S9(9) COMP.
           05  STAT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  STAT-CREATED-TS            PIC X(26).
           05  STAT-FILLER          PIC X(25).
