      * ==================================================================
      * COPYBOOK : BINB009S - BROKER BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINB009S.
           05  BINB-REC-TYPE        PIC X(2).
           05  BINB-BINDER-NO             PIC X(12).
           05  BINB-BROKER-REF            PIC X(12).
           05  BINB-CURRENCY-CODE         PIC X(3).
           05  BINB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINB-LINE-COUNT            PIC S9(9) COMP.
           05  BINB-VESSEL-NAME           PIC X(40).
           05  BINB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINB-UPDATED-TS            PIC X(26).
           05  BINB-PRIORITY              PIC S9(9) COMP.
           05  BINB-FILLER          PIC X(32).
