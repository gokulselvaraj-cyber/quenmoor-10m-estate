      * ==================================================================
      * COPYBOOK : EXPR077L - NORDIC1REINSURANCE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPR077L.
           05  EXPR-REC-TYPE        PIC X(2).
           05  EXPR-EXPOSURE-NO           PIC X(12).
           05  EXPR-REINSURANCE-REF       PIC X(16).
           05  EXPR-EXPIRY-DATE           PIC 9(8).
           05  EXPR-EXPIRY-DATE-R REDEFINES EXPR-EXPIRY-DATE.
               10  EXPR-YYYY  PIC 9(4).
               10  EXPR-MM    PIC 99.
               10  EXPR-DD    PIC 99.
           05  EXPR-CANCELLED-FLAG        PIC X.
           05  EXPR-STATUS-CODE           PIC X(3).
           05  EXPR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPR-LINE-COUNT            PIC S9(9) COMP.
           05  EXPR-CARGO-CLASS           PIC X(4).
           05  EXPR-REMARKS               PIC X(120).
           05  EXPR-UPDATED-TS            PIC X(26).
           05  EXPR-VESSEL-NAME           PIC X(40).
           05  EXPR-FILLER          PIC X(25).
