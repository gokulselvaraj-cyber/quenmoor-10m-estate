      * ==================================================================
      * COPYBOOK : RATL00O4 - EMEA LIABILITY RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATL00O4.
           05  RATL-REC-TYPE        PIC X(2).
           05  RATL-RATE-NO               PIC X(12).
           05  RATL-LIABILITY-REF         PIC X(10).
           05  RATL-CREATED-TS            PIC X(26).
           05  RATL-CANCELLED-FLAG        PIC X.
           05  RATL-CURRENCY-CODE         PIC X(3).
           05  RATL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATL-CARGO-CLASS           PIC X(4).
           05  RATL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATL-CREATED-BY            PIC X(12).
           05  RATL-LINE-COUNT            PIC S9(9) COMP.
           05  RATL-FILLER          PIC X(20).
