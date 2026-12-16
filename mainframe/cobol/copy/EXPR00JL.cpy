      * ==================================================================
      * COPYBOOK : EXPR00JL - REINSURANCE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPR00JL.
           05  EXPR-REC-TYPE        PIC X(2).
           05  EXPR-EXPOSURE-NO           PIC X(12).
           05  EXPR-REINSURANCE-REF       PIC X(10).
           05  EXPR-APPROVED-FLAG         PIC X.
           05  EXPR-SETTLEMENT-DATE       PIC 9(8).
           05  EXPR-SETTLEMENT-DATE-R REDEFINES EXPR-SETTLEMENT-DATE.
               10  EXPR-YYYY  PIC 9(4).
               10  EXPR-MM    PIC 99.
               10  EXPR-DD    PIC 99.
           05  EXPR-CONTACT-EMAIL         PIC X(80).
           05  EXPR-PERIL-CODE            PIC X(4).
           05  EXPR-CANCELLED-FLAG        PIC X.
           05  EXPR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPR-CURRENCY-CODE         PIC X(3).
           05  EXPR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPR-SURVEYOR-REF          PIC X(12).
           05  EXPR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPR-FILLER          PIC X(25).
