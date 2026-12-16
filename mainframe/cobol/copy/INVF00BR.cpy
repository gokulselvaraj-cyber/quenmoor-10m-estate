      * ==================================================================
      * COPYBOOK : INVF00BR - FLEET INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVF00BR.
           05  INVF-REC-TYPE        PIC X(2).
           05  INVF-INVOICE-NO            PIC X(12).
           05  INVF-FLEET-REF             PIC X(10).
           05  INVF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVF-APPROVED-FLAG         PIC X.
           05  INVF-COUNTRY-CODE          PIC X(2).
           05  INVF-CARGO-CLASS           PIC X(4).
           05  INVF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVF-PERIL-CODE            PIC X(4).
           05  INVF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVF-FILLER          PIC X(31).
