      * ==================================================================
      * COPYBOOK : EXCF0353 - IBERIA FLEET EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCF0353.
           05  EXCF-REC-TYPE        PIC X(2).
           05  EXCF-EXCESS-NO             PIC X(12).
           05  EXCF-FLEET-REF             PIC X(16).
           05  EXCF-CARGO-CLASS           PIC X(4).
           05  EXCF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCF-APPROVED-FLAG         PIC X.
           05  EXCF-CURRENCY-CODE         PIC X(3).
           05  EXCF-INSURED-NAME          PIC X(60).
           05  EXCF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCF-CREATED-TS            PIC X(26).
           05  EXCF-UPDATED-TS            PIC X(26).
           05  EXCF-FILLER          PIC X(31).
