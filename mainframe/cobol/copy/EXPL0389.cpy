      * ==================================================================
      * COPYBOOK : EXPL0389 - IBERIA LIABILITY EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPL0389.
           05  EXPL-REC-TYPE        PIC X(2).
           05  EXPL-EXPOSURE-NO           PIC X(12).
           05  EXPL-LIABILITY-REF         PIC X(12).
           05  EXPL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPL-PORT-OF-LOADING       PIC X(5).
           05  EXPL-REMARKS               PIC X(120).
           05  EXPL-APPROVED-FLAG         PIC X.
           05  EXPL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPL-VESSEL-NAME           PIC X(40).
           05  EXPL-CREATED-BY            PIC X(12).
           05  EXPL-FILLER          PIC X(25).
