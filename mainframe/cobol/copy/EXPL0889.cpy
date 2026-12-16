      * ==================================================================
      * COPYBOOK : EXPL0889 - GULF1LIABILITY EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPL0889.
           05  EXPL-REC-TYPE        PIC X(2).
           05  EXPL-EXPOSURE-NO           PIC X(12).
           05  EXPL-LIABILITY-REF         PIC X(16).
           05  EXPL-VESSEL-NAME           PIC X(40).
           05  EXPL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPL-INSURED-NAME          PIC X(60).
           05  EXPL-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPL-APPROVED-FLAG         PIC X.
           05  EXPL-REMARKS               PIC X(120).
           05  EXPL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPL-CARGO-CLASS           PIC X(4).
           05  EXPL-LINE-COUNT            PIC S9(9) COMP.
           05  EXPL-FILLER          PIC X(25).
