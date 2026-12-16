      * ==================================================================
      * COPYBOOK : COVO01WI - AMER OFFSHORE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVO01WI.
           05  COVO-REC-TYPE        PIC X(2).
           05  COVO-COVERAGE-NO           PIC X(12).
           05  COVO-OFFSHORE-REF          PIC X(12).
           05  COVO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVO-REMARKS               PIC X(120).
           05  COVO-PERIL-CODE            PIC X(4).
           05  COVO-CARGO-CLASS           PIC X(4).
           05  COVO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVO-VESSEL-NAME           PIC X(40).
           05  COVO-SURVEYOR-REF          PIC X(12).
           05  COVO-QUANTITY              PIC S9(9) COMP.
           05  COVO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVO-FILLER          PIC X(34).
