      * ==================================================================
      * COPYBOOK : DEPR04Z9 - LEVANT REINSURANCE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPR04Z9.
           05  DEPR-REC-TYPE        PIC X(2).
           05  DEPR-DEPOT-NO              PIC X(12).
           05  DEPR-REINSURANCE-REF       PIC X(10).
           05  DEPR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPR-CARGO-CLASS           PIC X(4).
           05  DEPR-LINE-COUNT            PIC S9(9) COMP.
           05  DEPR-REMARKS               PIC X(120).
           05  DEPR-CREATED-TS            PIC X(26).
           05  DEPR-INSURED-NAME          PIC X(60).
           05  DEPR-CREATED-BY            PIC X(12).
           05  DEPR-FILLER          PIC X(37).
