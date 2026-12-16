      * ==================================================================
      * COPYBOOK : JOUT00T2 - EMEA TRANSIT JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUT00T2.
           05  JOUT-REC-TYPE        PIC X(2).
           05  JOUT-JOURNAL-NO            PIC X(12).
           05  JOUT-TRANSIT-REF           PIC X(10).
           05  JOUT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUT-VOYAGE-REF            PIC X(16).
           05  JOUT-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUT-CREATED-TS            PIC X(26).
           05  JOUT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUT-QUANTITY              PIC S9(9) COMP.
           05  JOUT-INSURED-NAME          PIC X(60).
           05  JOUT-PRIORITY              PIC S9(9) COMP.
           05  JOUT-FILLER          PIC X(30).
