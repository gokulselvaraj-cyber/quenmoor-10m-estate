      * ==================================================================
      * COPYBOOK : RETO07YK - GULF1OFFSHORE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETO07YK.
           05  RETO-REC-TYPE        PIC X(2).
           05  RETO-RETROCESSION-NO       PIC X(12).
           05  RETO-OFFSHORE-REF          PIC X(12).
           05  RETO-CANCELLED-FLAG        PIC X.
           05  RETO-LINE-COUNT            PIC S9(9) COMP.
           05  RETO-SURVEYOR-REF          PIC X(12).
           05  RETO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETO-CARGO-CLASS           PIC X(4).
           05  RETO-APPROVED-FLAG         PIC X.
           05  RETO-UPDATED-TS            PIC X(26).
           05  RETO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETO-FILLER          PIC X(36).
