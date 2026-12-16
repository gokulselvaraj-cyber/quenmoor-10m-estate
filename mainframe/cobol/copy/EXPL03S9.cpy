      * ==================================================================
      * COPYBOOK : EXPL03S9 - GULF LIABILITY EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPL03S9.
           05  EXPL-REC-TYPE        PIC X(2).
           05  EXPL-EXPOSURE-NO           PIC X(12).
           05  EXPL-LIABILITY-REF         PIC X(12).
           05  EXPL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPL-EXPIRY-DATE           PIC 9(8).
           05  EXPL-EXPIRY-DATE-R REDEFINES EXPL-EXPIRY-DATE.
               10  EXPL-YYYY  PIC 9(4).
               10  EXPL-MM    PIC 99.
               10  EXPL-DD    PIC 99.
           05  EXPL-INSURED-NAME          PIC X(60).
           05  EXPL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPL-CREATED-BY            PIC X(12).
           05  EXPL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPL-TREATY-REF            PIC X(12).
           05  EXPL-LINE-COUNT            PIC S9(9) COMP.
           05  EXPL-FILLER          PIC X(25).
