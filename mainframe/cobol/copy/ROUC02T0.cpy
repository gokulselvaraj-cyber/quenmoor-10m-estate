      * ==================================================================
      * COPYBOOK : ROUC02T0 - IBERIA CARGO ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUC02T0.
           05  ROUC-REC-TYPE        PIC X(2).
           05  ROUC-ROUTE-NO              PIC X(12).
           05  ROUC-CARGO-REF             PIC X(16).
           05  ROUC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUC-QUANTITY              PIC S9(9) COMP.
           05  ROUC-PRIORITY              PIC S9(9) COMP.
           05  ROUC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUC-CARGO-CLASS           PIC X(4).
           05  ROUC-SURVEYOR-REF          PIC X(12).
           05  ROUC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ROUC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUC-FILLER          PIC X(28).
