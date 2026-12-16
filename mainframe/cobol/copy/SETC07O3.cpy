      * ==================================================================
      * COPYBOOK : SETC07O3 - IBERIA1CARGO SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETC07O3.
           05  SETC-REC-TYPE        PIC X(2).
           05  SETC-SETTLEMENT-NO         PIC X(12).
           05  SETC-CARGO-REF             PIC X(16).
           05  SETC-LINE-COUNT            PIC S9(9) COMP.
           05  SETC-EXPIRY-DATE           PIC 9(8).
           05  SETC-EXPIRY-DATE-R REDEFINES SETC-EXPIRY-DATE.
               10  SETC-YYYY  PIC 9(4).
               10  SETC-MM    PIC 99.
               10  SETC-DD    PIC 99.
           05  SETC-PERIL-CODE            PIC X(4).
           05  SETC-CURRENCY-CODE         PIC X(3).
           05  SETC-PRIORITY              PIC S9(9) COMP.
           05  SETC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETC-VESSEL-NAME           PIC X(40).
           05  SETC-CONTACT-EMAIL         PIC X(80).
           05  SETC-FILLER          PIC X(19).
