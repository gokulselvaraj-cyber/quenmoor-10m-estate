      * ==================================================================
      * COPYBOOK : EXPL06K9 - AMER1LIABILITY EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPL06K9.
           05  EXPL-REC-TYPE        PIC X(2).
           05  EXPL-EXPOSURE-NO           PIC X(12).
           05  EXPL-LIABILITY-REF         PIC X(16).
           05  EXPL-CARGO-CLASS           PIC X(4).
           05  EXPL-UPDATED-TS            PIC X(26).
           05  EXPL-SETTLEMENT-DATE       PIC 9(8).
           05  EXPL-SETTLEMENT-DATE-R REDEFINES EXPL-SETTLEMENT-DATE.
               10  EXPL-YYYY  PIC 9(4).
               10  EXPL-MM    PIC 99.
               10  EXPL-DD    PIC 99.
           05  EXPL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPL-CREATED-BY            PIC X(12).
           05  EXPL-CURRENCY-CODE         PIC X(3).
           05  EXPL-CREATED-TS            PIC X(26).
           05  EXPL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPL-STATUS-CODE           PIC X(3).
           05  EXPL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPL-TREATY-REF            PIC X(12).
           05  EXPL-FILLER          PIC X(25).
