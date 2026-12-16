      * ==================================================================
      * COPYBOOK : EXCR07L1 - IBERIA1REINSURANCE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCR07L1.
           05  EXCR-REC-TYPE        PIC X(2).
           05  EXCR-EXCLUSION-NO          PIC X(12).
           05  EXCR-REINSURANCE-REF       PIC X(10).
           05  EXCR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCR-CARGO-CLASS           PIC X(4).
           05  EXCR-CREATED-TS            PIC X(26).
           05  EXCR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCR-PRIORITY              PIC S9(9) COMP.
           05  EXCR-PERIL-CODE            PIC X(4).
           05  EXCR-COUNTRY-CODE          PIC X(2).
           05  EXCR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCR-QUANTITY              PIC S9(9) COMP.
           05  EXCR-FILLER          PIC X(29).
