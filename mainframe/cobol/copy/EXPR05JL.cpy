      * ==================================================================
      * COPYBOOK : EXPR05JL - EMEA1REINSURANCE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPR05JL.
           05  EXPR-REC-TYPE        PIC X(2).
           05  EXPR-EXPOSURE-NO           PIC X(12).
           05  EXPR-REINSURANCE-REF       PIC X(10).
           05  EXPR-REMARKS               PIC X(120).
           05  EXPR-CURRENCY-CODE         PIC X(3).
           05  EXPR-TREATY-REF            PIC X(12).
           05  EXPR-CARGO-CLASS           PIC X(4).
           05  EXPR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPR-CANCELLED-FLAG        PIC X.
           05  EXPR-LIEN-FLAG             PIC X.
           05  EXPR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPR-PORT-OF-LOADING       PIC X(5).
           05  EXPR-UPDATED-TS            PIC X(26).
           05  EXPR-FILLER          PIC X(25).
