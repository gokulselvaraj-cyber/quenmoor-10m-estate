      * ==================================================================
      * COPYBOOK : SETL01U3 - AMER LIABILITY SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETL01U3.
           05  SETL-REC-TYPE        PIC X(2).
           05  SETL-SETTLEMENT-NO         PIC X(12).
           05  SETL-LIABILITY-REF         PIC X(12).
           05  SETL-CURRENCY-CODE         PIC X(3).
           05  SETL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETL-QUANTITY              PIC S9(9) COMP.
           05  SETL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETL-CREATED-BY            PIC X(12).
           05  SETL-SETTLEMENT-DATE       PIC 9(8).
           05  SETL-SETTLEMENT-DATE-R REDEFINES SETL-SETTLEMENT-DATE.
               10  SETL-YYYY  PIC 9(4).
               10  SETL-MM    PIC 99.
               10  SETL-DD    PIC 99.
           05  SETL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETL-INSURED-NAME          PIC X(60).
           05  SETL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETL-PORT-OF-DISCHARGE     PIC X(5).
           05  SETL-FILLER          PIC X(19).
