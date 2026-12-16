      * ==================================================================
      * COPYBOOK : EXPR06NL - AMER1REINSURANCE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPR06NL.
           05  EXPR-REC-TYPE        PIC X(2).
           05  EXPR-EXPOSURE-NO           PIC X(12).
           05  EXPR-REINSURANCE-REF       PIC X(16).
           05  EXPR-BROKER-REF            PIC X(14).
           05  EXPR-VOYAGE-REF            PIC X(16).
           05  EXPR-PERIL-CODE            PIC X(4).
           05  EXPR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPR-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPR-LINE-COUNT            PIC S9(9) COMP.
           05  EXPR-FILLER          PIC X(25).
