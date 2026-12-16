      * ==================================================================
      * COPYBOOK : EXPL0749 - NORDIC1LIABILITY EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPL0749.
           05  EXPL-REC-TYPE        PIC X(2).
           05  EXPL-EXPOSURE-NO           PIC X(12).
           05  EXPL-LIABILITY-REF         PIC X(10).
           05  EXPL-LINE-COUNT            PIC S9(9) COMP.
           05  EXPL-PRIORITY              PIC S9(9) COMP.
           05  EXPL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPL-SETTLEMENT-DATE       PIC 9(8).
           05  EXPL-SETTLEMENT-DATE-R REDEFINES EXPL-SETTLEMENT-DATE.
               10  EXPL-YYYY  PIC 9(4).
               10  EXPL-MM    PIC 99.
               10  EXPL-DD    PIC 99.
           05  EXPL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPL-VOYAGE-REF            PIC X(16).
           05  EXPL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPL-QUANTITY              PIC S9(9) COMP.
           05  EXPL-FILLER          PIC X(25).
