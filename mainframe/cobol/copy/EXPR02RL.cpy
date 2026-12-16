      * ==================================================================
      * COPYBOOK : EXPR02RL - NORDIC REINSURANCE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPR02RL.
           05  EXPR-REC-TYPE        PIC X(2).
           05  EXPR-EXPOSURE-NO           PIC X(12).
           05  EXPR-REINSURANCE-REF       PIC X(16).
           05  EXPR-PRIORITY              PIC S9(9) COMP.
           05  EXPR-CARGO-CLASS           PIC X(4).
           05  EXPR-CREATED-BY            PIC X(12).
           05  EXPR-EXPIRY-DATE           PIC 9(8).
           05  EXPR-EXPIRY-DATE-R REDEFINES EXPR-EXPIRY-DATE.
               10  EXPR-YYYY  PIC 9(4).
               10  EXPR-MM    PIC 99.
               10  EXPR-DD    PIC 99.
           05  EXPR-LINE-COUNT            PIC S9(9) COMP.
           05  EXPR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPR-COUNTRY-CODE          PIC X(2).
           05  EXPR-FILLER          PIC X(25).
