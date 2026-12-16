      * ==================================================================
      * COPYBOOK : EXPR04FL - BALTIC REINSURANCE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPR04FL.
           05  EXPR-REC-TYPE        PIC X(2).
           05  EXPR-EXPOSURE-NO           PIC X(12).
           05  EXPR-REINSURANCE-REF       PIC X(16).
           05  EXPR-CARGO-CLASS           PIC X(4).
           05  EXPR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPR-CANCELLED-FLAG        PIC X.
           05  EXPR-QUANTITY              PIC S9(9) COMP.
           05  EXPR-APPROVED-FLAG         PIC X.
           05  EXPR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPR-FILLER          PIC X(25).
