      * ==================================================================
      * COPYBOOK : ENDR07X5 - GULF1REINSURANCE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDR07X5.
           05  ENDR-REC-TYPE        PIC X(2).
           05  ENDR-ENDORSEMENT-NO        PIC X(12).
           05  ENDR-REINSURANCE-REF       PIC X(16).
           05  ENDR-INSURED-NAME          PIC X(60).
           05  ENDR-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDR-PERIL-CODE            PIC X(4).
           05  ENDR-APPROVED-FLAG         PIC X.
           05  ENDR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDR-CONTACT-EMAIL         PIC X(80).
           05  ENDR-PRIORITY              PIC S9(9) COMP.
           05  ENDR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDR-FILLER          PIC X(33).
