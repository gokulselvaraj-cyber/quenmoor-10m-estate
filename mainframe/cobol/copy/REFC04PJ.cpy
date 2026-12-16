      * ==================================================================
      * COPYBOOK : REFC04PJ - LEVANT CARGO REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFC04PJ.
           05  REFC-REC-TYPE        PIC X(2).
           05  REFC-REFERRAL-NO           PIC X(12).
           05  REFC-CARGO-REF             PIC X(10).
           05  REFC-INSURED-NAME          PIC X(60).
           05  REFC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFC-PORT-OF-LOADING       PIC X(5).
           05  REFC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFC-SETTLEMENT-DATE       PIC 9(8).
           05  REFC-SETTLEMENT-DATE-R REDEFINES REFC-SETTLEMENT-DATE.
               10  REFC-YYYY  PIC 9(4).
               10  REFC-MM    PIC 99.
               10  REFC-DD    PIC 99.
           05  REFC-CURRENCY-CODE         PIC X(3).
           05  REFC-LINE-COUNT            PIC S9(9) COMP.
           05  REFC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFC-FILLER          PIC X(23).
