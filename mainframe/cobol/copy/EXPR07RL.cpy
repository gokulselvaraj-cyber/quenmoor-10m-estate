      * ==================================================================
      * COPYBOOK : EXPR07RL - IBERIA1REINSURANCE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPR07RL.
           05  EXPR-REC-TYPE        PIC X(2).
           05  EXPR-EXPOSURE-NO           PIC X(12).
           05  EXPR-REINSURANCE-REF       PIC X(12).
           05  EXPR-LIEN-FLAG             PIC X.
           05  EXPR-VOYAGE-REF            PIC X(16).
           05  EXPR-CURRENCY-CODE         PIC X(3).
           05  EXPR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPR-PERIL-CODE            PIC X(4).
           05  EXPR-SURVEYOR-REF          PIC X(12).
           05  EXPR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPR-INSURED-NAME          PIC X(60).
           05  EXPR-APPROVED-FLAG         PIC X.
           05  EXPR-CREATED-TS            PIC X(26).
           05  EXPR-REMARKS               PIC X(120).
           05  EXPR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPR-FILLER          PIC X(25).
