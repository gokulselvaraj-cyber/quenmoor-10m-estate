      * ==================================================================
      * COPYBOOK : INSR05RS - APAC1REINSURANCE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSR05RS.
           05  INSR-REC-TYPE        PIC X(2).
           05  INSR-INSTALMENT-NO         PIC X(12).
           05  INSR-REINSURANCE-REF       PIC X(10).
           05  INSR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSR-PERIL-CODE            PIC X(4).
           05  INSR-UPDATED-TS            PIC X(26).
           05  INSR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSR-CARGO-CLASS           PIC X(4).
           05  INSR-QUANTITY              PIC S9(9) COMP.
           05  INSR-CREATED-BY            PIC X(12).
           05  INSR-FILLER          PIC X(32).
