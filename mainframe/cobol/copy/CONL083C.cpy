      * ==================================================================
      * COPYBOOK : CONL083C - GULF1LIABILITY CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONL083C.
           05  CONL-REC-TYPE        PIC X(2).
           05  CONL-CONDITION-NO          PIC X(12).
           05  CONL-LIABILITY-REF         PIC X(16).
           05  CONL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONL-CREATED-BY            PIC X(12).
           05  CONL-PORT-OF-LOADING       PIC X(5).
           05  CONL-CURRENCY-CODE         PIC X(3).
           05  CONL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONL-UPDATED-TS            PIC X(26).
           05  CONL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONL-FILLER          PIC X(16).
