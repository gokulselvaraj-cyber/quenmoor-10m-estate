      * ==================================================================
      * COPYBOOK : JOUT01X2 - AMER TRANSIT JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUT01X2.
           05  JOUT-REC-TYPE        PIC X(2).
           05  JOUT-JOURNAL-NO            PIC X(12).
           05  JOUT-TRANSIT-REF           PIC X(10).
           05  JOUT-VESSEL-NAME           PIC X(40).
           05  JOUT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUT-CANCELLED-FLAG        PIC X.
           05  JOUT-PORT-OF-LOADING       PIC X(5).
           05  JOUT-UPDATED-TS            PIC X(26).
           05  JOUT-APPROVED-FLAG         PIC X.
           05  JOUT-LIEN-FLAG             PIC X.
           05  JOUT-PERIL-CODE            PIC X(4).
           05  JOUT-FILLER          PIC X(30).
