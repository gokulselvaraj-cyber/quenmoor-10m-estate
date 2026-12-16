      * ==================================================================
      * COPYBOOK : CLAT07AI - IBERIA1TRANSIT CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAT07AI.
           05  CLAT-REC-TYPE        PIC X(2).
           05  CLAT-CLAUSE-NO             PIC X(12).
           05  CLAT-TRANSIT-REF           PIC X(10).
           05  CLAT-UPDATED-TS            PIC X(26).
           05  CLAT-SETTLEMENT-DATE       PIC 9(8).
           05  CLAT-SETTLEMENT-DATE-R REDEFINES CLAT-SETTLEMENT-DATE.
               10  CLAT-YYYY  PIC 9(4).
               10  CLAT-MM    PIC 99.
               10  CLAT-DD    PIC 99.
           05  CLAT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAT-APPROVED-FLAG         PIC X.
           05  CLAT-INSURED-NAME          PIC X(60).
           05  CLAT-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAT-BROKER-REF            PIC X(14).
           05  CLAT-PRIORITY              PIC S9(9) COMP.
           05  CLAT-TREATY-REF            PIC X(12).
           05  CLAT-FILLER          PIC X(34).
