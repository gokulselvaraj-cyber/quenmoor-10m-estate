      * ==================================================================
      * COPYBOOK : CONO08BO - GULF1OFFSHORE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONO08BO.
           05  CONO-REC-TYPE        PIC X(2).
           05  CONO-CONDITION-NO          PIC X(12).
           05  CONO-OFFSHORE-REF          PIC X(10).
           05  CONO-LINE-COUNT            PIC S9(9) COMP.
           05  CONO-INSURED-NAME          PIC X(60).
           05  CONO-EXPIRY-DATE           PIC 9(8).
           05  CONO-EXPIRY-DATE-R REDEFINES CONO-EXPIRY-DATE.
               10  CONO-YYYY  PIC 9(4).
               10  CONO-MM    PIC 99.
               10  CONO-DD    PIC 99.
           05  CONO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONO-VESSEL-NAME           PIC X(40).
           05  CONO-REMARKS               PIC X(120).
           05  CONO-FILLER          PIC X(28).
