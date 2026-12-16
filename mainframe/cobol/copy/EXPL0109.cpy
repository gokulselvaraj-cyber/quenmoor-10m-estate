      * ==================================================================
      * COPYBOOK : EXPL0109 - EMEA LIABILITY EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPL0109.
           05  EXPL-REC-TYPE        PIC X(2).
           05  EXPL-EXPOSURE-NO           PIC X(12).
           05  EXPL-LIABILITY-REF         PIC X(16).
           05  EXPL-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPL-QUANTITY              PIC S9(9) COMP.
           05  EXPL-TREATY-REF            PIC X(12).
           05  EXPL-FILLER          PIC X(25).
