      * ==================================================================
      * COPYBOOK : EXPR03VL - GULF REINSURANCE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPR03VL.
           05  EXPR-REC-TYPE        PIC X(2).
           05  EXPR-EXPOSURE-NO           PIC X(12).
           05  EXPR-REINSURANCE-REF       PIC X(16).
           05  EXPR-CONTACT-EMAIL         PIC X(80).
           05  EXPR-LIEN-FLAG             PIC X.
           05  EXPR-VOYAGE-REF            PIC X(16).
           05  EXPR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPR-VESSEL-NAME           PIC X(40).
           05  EXPR-LINE-COUNT            PIC S9(9) COMP.
           05  EXPR-APPROVED-FLAG         PIC X.
           05  EXPR-SETTLEMENT-DATE       PIC 9(8).
           05  EXPR-SETTLEMENT-DATE-R REDEFINES EXPR-SETTLEMENT-DATE.
               10  EXPR-YYYY  PIC 9(4).
               10  EXPR-MM    PIC 99.
               10  EXPR-DD    PIC 99.
           05  EXPR-EFFECTIVE-DATE        PIC 9(8).
           05  EXPR-EFFECTIVE-DATE-R REDEFINES EXPR-EFFECTIVE-DATE.
               10  EXPR-YYYY  PIC 9(4).
               10  EXPR-MM    PIC 99.
               10  EXPR-DD    PIC 99.
           05  EXPR-FILLER          PIC X(25).
