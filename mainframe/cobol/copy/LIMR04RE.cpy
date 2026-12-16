      * ==================================================================
      * COPYBOOK : LIMR04RE - LEVANT REINSURANCE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMR04RE.
           05  LIMR-REC-TYPE        PIC X(2).
           05  LIMR-LIMIT-NO              PIC X(12).
           05  LIMR-REINSURANCE-REF       PIC X(10).
           05  LIMR-LINE-COUNT            PIC S9(9) COMP.
           05  LIMR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMR-CARGO-CLASS           PIC X(4).
           05  LIMR-CREATED-TS            PIC X(26).
           05  LIMR-INSURED-NAME          PIC X(60).
           05  LIMR-QUANTITY              PIC S9(9) COMP.
           05  LIMR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMR-UPDATED-TS            PIC X(26).
           05  LIMR-FILLER          PIC X(18).
