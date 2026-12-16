      * ==================================================================
      * COPYBOOK : BINM0624 - APAC1MARINE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINM0624.
           05  BINM-REC-TYPE        PIC X(2).
           05  BINM-BINDER-NO             PIC X(12).
           05  BINM-MARINE-REF            PIC X(16).
           05  BINM-LINE-COUNT            PIC S9(9) COMP.
           05  BINM-CARGO-CLASS           PIC X(4).
           05  BINM-CANCELLED-FLAG        PIC X.
           05  BINM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINM-INSURED-NAME          PIC X(60).
           05  BINM-APPROVED-FLAG         PIC X.
           05  BINM-CURRENCY-CODE         PIC X(3).
           05  BINM-FILLER          PIC X(20).
