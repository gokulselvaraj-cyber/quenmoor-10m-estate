      * ==================================================================
      * COPYBOOK : BINB07HS - IBERIA1BROKER BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINB07HS.
           05  BINB-REC-TYPE        PIC X(2).
           05  BINB-BINDER-NO             PIC X(12).
           05  BINB-BROKER-REF            PIC X(12).
           05  BINB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINB-INSURED-NAME          PIC X(60).
           05  BINB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINB-COUNTRY-CODE          PIC X(2).
           05  BINB-VESSEL-NAME           PIC X(40).
           05  BINB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINB-FILLER          PIC X(32).
