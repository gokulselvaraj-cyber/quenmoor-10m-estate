      * ==================================================================
      * COPYBOOK : ALLR062A - APAC1REINSURANCE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLR062A.
           05  ALLR-REC-TYPE        PIC X(2).
           05  ALLR-ALLOCATION-NO         PIC X(12).
           05  ALLR-REINSURANCE-REF       PIC X(16).
           05  ALLR-PRIORITY              PIC S9(9) COMP.
           05  ALLR-COUNTRY-CODE          PIC X(2).
           05  ALLR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLR-CARGO-CLASS           PIC X(4).
           05  ALLR-CREATED-TS            PIC X(26).
           05  ALLR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLR-CREATED-BY            PIC X(12).
           05  ALLR-FILLER          PIC X(26).
