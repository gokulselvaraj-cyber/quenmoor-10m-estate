      * ==================================================================
      * COPYBOOK : ADJC01LQ - APAC CARGO ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJC01LQ.
           05  ADJC-REC-TYPE        PIC X(2).
           05  ADJC-ADJUSTER-NO           PIC X(12).
           05  ADJC-CARGO-REF             PIC X(10).
           05  ADJC-APPROVED-FLAG         PIC X.
           05  ADJC-CREATED-TS            PIC X(26).
           05  ADJC-PERIL-CODE            PIC X(4).
           05  ADJC-PORT-OF-LOADING       PIC X(5).
           05  ADJC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJC-PRIORITY              PIC S9(9) COMP.
           05  ADJC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJC-FILLER          PIC X(30).
