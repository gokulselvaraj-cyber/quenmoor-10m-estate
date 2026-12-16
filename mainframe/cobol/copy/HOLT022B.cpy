      * ==================================================================
      * COPYBOOK : HOLT022B - AMER TRANSIT HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLT022B.
           05  HOLT-REC-TYPE        PIC X(2).
           05  HOLT-HOLD-NO               PIC X(12).
           05  HOLT-TRANSIT-REF           PIC X(10).
           05  HOLT-CANCELLED-FLAG        PIC X.
           05  HOLT-CONTACT-EMAIL         PIC X(80).
           05  HOLT-LINE-COUNT            PIC S9(9) COMP.
           05  HOLT-REMARKS               PIC X(120).
           05  HOLT-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLT-APPROVED-FLAG         PIC X.
           05  HOLT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLT-FILLER          PIC X(27).
