      * ==================================================================
      * COPYBOOK : LINC02JI - NORDIC CARGO LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINC02JI.
           05  LINC-REC-TYPE        PIC X(2).
           05  LINC-LINESLIP-NO           PIC X(12).
           05  LINC-CARGO-REF             PIC X(16).
           05  LINC-VESSEL-NAME           PIC X(40).
           05  LINC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINC-SETTLEMENT-DATE       PIC 9(8).
           05  LINC-SETTLEMENT-DATE-R REDEFINES LINC-SETTLEMENT-DATE.
               10  LINC-YYYY  PIC 9(4).
               10  LINC-MM    PIC 99.
               10  LINC-DD    PIC 99.
           05  LINC-CARGO-CLASS           PIC X(4).
           05  LINC-PRIORITY              PIC S9(9) COMP.
           05  LINC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINC-FILLER          PIC X(22).
