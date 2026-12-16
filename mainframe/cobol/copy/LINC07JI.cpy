      * ==================================================================
      * COPYBOOK : LINC07JI - IBERIA1CARGO LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINC07JI.
           05  LINC-REC-TYPE        PIC X(2).
           05  LINC-LINESLIP-NO           PIC X(12).
           05  LINC-CARGO-REF             PIC X(12).
           05  LINC-CREATED-BY            PIC X(12).
           05  LINC-CANCELLED-FLAG        PIC X.
           05  LINC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINC-APPROVED-FLAG         PIC X.
           05  LINC-PORT-OF-DISCHARGE     PIC X(5).
           05  LINC-LINE-COUNT            PIC S9(9) COMP.
           05  LINC-CURRENCY-CODE         PIC X(3).
           05  LINC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINC-CONTACT-EMAIL         PIC X(80).
           05  LINC-FILLER          PIC X(22).
