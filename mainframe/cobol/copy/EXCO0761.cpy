      * ==================================================================
      * COPYBOOK : EXCO0761 - NORDIC1OFFSHORE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCO0761.
           05  EXCO-REC-TYPE        PIC X(2).
           05  EXCO-EXCLUSION-NO          PIC X(12).
           05  EXCO-OFFSHORE-REF          PIC X(16).
           05  EXCO-LINE-COUNT            PIC S9(9) COMP.
           05  EXCO-INSURED-NAME          PIC X(60).
           05  EXCO-PRIORITY              PIC S9(9) COMP.
           05  EXCO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCO-CARGO-CLASS           PIC X(4).
           05  EXCO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCO-CONTACT-EMAIL         PIC X(80).
           05  EXCO-VESSEL-NAME           PIC X(40).
           05  EXCO-TREATY-REF            PIC X(12).
           05  EXCO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCO-FILLER          PIC X(17).
