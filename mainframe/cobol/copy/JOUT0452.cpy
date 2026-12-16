      * ==================================================================
      * COPYBOOK : JOUT0452 - BALTIC TRANSIT JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUT0452.
           05  JOUT-REC-TYPE        PIC X(2).
           05  JOUT-JOURNAL-NO            PIC X(12).
           05  JOUT-TRANSIT-REF           PIC X(12).
           05  JOUT-COUNTRY-CODE          PIC X(2).
           05  JOUT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUT-VOYAGE-REF            PIC X(16).
           05  JOUT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUT-APPROVED-FLAG         PIC X.
           05  JOUT-CURRENCY-CODE         PIC X(3).
           05  JOUT-UPDATED-TS            PIC X(26).
           05  JOUT-FILLER          PIC X(30).
