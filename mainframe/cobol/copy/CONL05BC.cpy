      * ==================================================================
      * COPYBOOK : CONL05BC - EMEA1LIABILITY CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONL05BC.
           05  CONL-REC-TYPE        PIC X(2).
           05  CONL-CONDITION-NO          PIC X(12).
           05  CONL-LIABILITY-REF         PIC X(10).
           05  CONL-QUANTITY              PIC S9(9) COMP.
           05  CONL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONL-CREATED-BY            PIC X(12).
           05  CONL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONL-REMARKS               PIC X(120).
           05  CONL-PORT-OF-DISCHARGE     PIC X(5).
           05  CONL-CURRENCY-CODE         PIC X(3).
           05  CONL-FILLER          PIC X(16).
