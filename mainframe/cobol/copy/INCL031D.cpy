      * ==================================================================
      * COPYBOOK : INCL031D - IBERIA LIABILITY INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCL031D.
           05  INCL-REC-TYPE        PIC X(2).
           05  INCL-INCIDENT-NO           PIC X(12).
           05  INCL-LIABILITY-REF         PIC X(10).
           05  INCL-CARGO-CLASS           PIC X(4).
           05  INCL-CURRENCY-CODE         PIC X(3).
           05  INCL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCL-SURVEYOR-REF          PIC X(12).
           05  INCL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCL-UPDATED-TS            PIC X(26).
           05  INCL-CREATED-TS            PIC X(26).
           05  INCL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCL-FILLER          PIC X(17).
