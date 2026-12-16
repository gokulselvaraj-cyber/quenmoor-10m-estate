      * ==================================================================
      * COPYBOOK : BINO06H4 - AMER1OFFSHORE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINO06H4.
           05  BINO-REC-TYPE        PIC X(2).
           05  BINO-BINDER-NO             PIC X(12).
           05  BINO-OFFSHORE-REF          PIC X(10).
           05  BINO-SURVEYOR-REF          PIC X(12).
           05  BINO-INSURED-NAME          PIC X(60).
           05  BINO-PERIL-CODE            PIC X(4).
           05  BINO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINO-CARGO-CLASS           PIC X(4).
           05  BINO-VESSEL-NAME           PIC X(40).
           05  BINO-LINE-COUNT            PIC S9(9) COMP.
           05  BINO-FILLER          PIC X(32).
