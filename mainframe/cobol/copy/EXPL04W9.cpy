      * ==================================================================
      * COPYBOOK : EXPL04W9 - LEVANT LIABILITY EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPL04W9.
           05  EXPL-REC-TYPE        PIC X(2).
           05  EXPL-EXPOSURE-NO           PIC X(12).
           05  EXPL-LIABILITY-REF         PIC X(10).
           05  EXPL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPL-EXPIRY-DATE           PIC 9(8).
           05  EXPL-EXPIRY-DATE-R REDEFINES EXPL-EXPIRY-DATE.
               10  EXPL-YYYY  PIC 9(4).
               10  EXPL-MM    PIC 99.
               10  EXPL-DD    PIC 99.
           05  EXPL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPL-TREATY-REF            PIC X(12).
           05  EXPL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPL-SETTLEMENT-DATE       PIC 9(8).
           05  EXPL-SETTLEMENT-DATE-R REDEFINES EXPL-SETTLEMENT-DATE.
               10  EXPL-YYYY  PIC 9(4).
               10  EXPL-MM    PIC 99.
               10  EXPL-DD    PIC 99.
           05  EXPL-EFFECTIVE-DATE        PIC 9(8).
           05  EXPL-EFFECTIVE-DATE-R REDEFINES EXPL-EFFECTIVE-DATE.
               10  EXPL-YYYY  PIC 9(4).
               10  EXPL-MM    PIC 99.
               10  EXPL-DD    PIC 99.
           05  EXPL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPL-CREATED-BY            PIC X(12).
           05  EXPL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPL-FILLER          PIC X(25).
