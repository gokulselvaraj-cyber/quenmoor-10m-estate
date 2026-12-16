      * ==================================================================
      * COPYBOOK : DEDH02I7 - NORDIC HULL DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDH02I7.
           05  DEDH-REC-TYPE        PIC X(2).
           05  DEDH-DEDUCTIBLE-NO         PIC X(12).
           05  DEDH-HULL-REF              PIC X(12).
           05  DEDH-SETTLEMENT-DATE       PIC 9(8).
           05  DEDH-SETTLEMENT-DATE-R REDEFINES DEDH-SETTLEMENT-DATE.
               10  DEDH-YYYY  PIC 9(4).
               10  DEDH-MM    PIC 99.
               10  DEDH-DD    PIC 99.
           05  DEDH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDH-CREATED-TS            PIC X(26).
           05  DEDH-LINE-COUNT            PIC S9(9) COMP.
           05  DEDH-CURRENCY-CODE         PIC X(3).
           05  DEDH-VOYAGE-REF            PIC X(16).
           05  DEDH-QUANTITY              PIC S9(9) COMP.
           05  DEDH-FILLER          PIC X(23).
