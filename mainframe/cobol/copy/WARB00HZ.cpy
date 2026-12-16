      * ==================================================================
      * COPYBOOK : WARB00HZ - BROKER WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARB00HZ.
           05  WARB-REC-TYPE        PIC X(2).
           05  WARB-WARRANTY-NO           PIC X(12).
           05  WARB-BROKER-REF            PIC X(10).
           05  WARB-INSURED-NAME          PIC X(60).
           05  WARB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARB-VESSEL-NAME           PIC X(40).
           05  WARB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARB-PORT-OF-DISCHARGE     PIC X(5).
           05  WARB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARB-CANCELLED-FLAG        PIC X.
           05  WARB-CONTACT-EMAIL         PIC X(80).
           05  WARB-APPROVED-FLAG         PIC X.
           05  WARB-VOYAGE-REF            PIC X(16).
           05  WARB-FILLER          PIC X(39).
