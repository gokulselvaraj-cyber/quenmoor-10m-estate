      * ==================================================================
      * COPYBOOK : CONO01NO - APAC OFFSHORE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONO01NO.
           05  CONO-REC-TYPE        PIC X(2).
           05  CONO-CONDITION-NO          PIC X(12).
           05  CONO-OFFSHORE-REF          PIC X(12).
           05  CONO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONO-LINE-COUNT            PIC S9(9) COMP.
           05  CONO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONO-PORT-OF-DISCHARGE     PIC X(5).
           05  CONO-CANCELLED-FLAG        PIC X.
           05  CONO-TREATY-REF            PIC X(12).
           05  CONO-APPROVED-FLAG         PIC X.
           05  CONO-FILLER          PIC X(28).
