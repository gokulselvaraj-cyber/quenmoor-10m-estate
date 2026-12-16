      * ==================================================================
      * COPYBOOK : SALF03E9 - GULF FLEET SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALF03E9.
           05  SALF-REC-TYPE        PIC X(2).
           05  SALF-SALVAGE-NO            PIC X(12).
           05  SALF-FLEET-REF             PIC X(12).
           05  SALF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALF-CREATED-BY            PIC X(12).
           05  SALF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALF-SETTLEMENT-DATE       PIC 9(8).
           05  SALF-SETTLEMENT-DATE-R REDEFINES SALF-SETTLEMENT-DATE.
               10  SALF-YYYY  PIC 9(4).
               10  SALF-MM    PIC 99.
               10  SALF-DD    PIC 99.
           05  SALF-EFFECTIVE-DATE        PIC 9(8).
           05  SALF-EFFECTIVE-DATE-R REDEFINES SALF-EFFECTIVE-DATE.
               10  SALF-YYYY  PIC 9(4).
               10  SALF-MM    PIC 99.
               10  SALF-DD    PIC 99.
           05  SALF-CURRENCY-CODE         PIC X(3).
           05  SALF-UPDATED-TS            PIC X(26).
           05  SALF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALF-TREATY-REF            PIC X(12).
           05  SALF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALF-FILLER          PIC X(25).
