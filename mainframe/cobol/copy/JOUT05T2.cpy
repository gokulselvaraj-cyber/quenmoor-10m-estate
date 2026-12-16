      * ==================================================================
      * COPYBOOK : JOUT05T2 - APAC1TRANSIT JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUT05T2.
           05  JOUT-REC-TYPE        PIC X(2).
           05  JOUT-JOURNAL-NO            PIC X(12).
           05  JOUT-TRANSIT-REF           PIC X(10).
           05  JOUT-TREATY-REF            PIC X(12).
           05  JOUT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUT-CREATED-TS            PIC X(26).
           05  JOUT-QUANTITY              PIC S9(9) COMP.
           05  JOUT-INSURED-NAME          PIC X(60).
           05  JOUT-APPROVED-FLAG         PIC X.
           05  JOUT-PERIL-CODE            PIC X(4).
           05  JOUT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUT-PORT-OF-LOADING       PIC X(5).
           05  JOUT-FILLER          PIC X(30).
