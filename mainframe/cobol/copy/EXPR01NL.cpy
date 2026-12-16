      * ==================================================================
      * COPYBOOK : EXPR01NL - APAC REINSURANCE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPR01NL.
           05  EXPR-REC-TYPE        PIC X(2).
           05  EXPR-EXPOSURE-NO           PIC X(12).
           05  EXPR-REINSURANCE-REF       PIC X(16).
           05  EXPR-CURRENCY-CODE         PIC X(3).
           05  EXPR-REMARKS               PIC X(120).
           05  EXPR-CREATED-TS            PIC X(26).
           05  EXPR-PERIL-CODE            PIC X(4).
           05  EXPR-INSURED-NAME          PIC X(60).
           05  EXPR-EXPIRY-DATE           PIC 9(8).
           05  EXPR-EXPIRY-DATE-R REDEFINES EXPR-EXPIRY-DATE.
               10  EXPR-YYYY  PIC 9(4).
               10  EXPR-MM    PIC 99.
               10  EXPR-DD    PIC 99.
           05  EXPR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPR-BROKER-REF            PIC X(14).
           05  EXPR-VOYAGE-REF            PIC X(16).
           05  EXPR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPR-FILLER          PIC X(25).
