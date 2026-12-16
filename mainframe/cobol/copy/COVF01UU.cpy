      * ==================================================================
      * COPYBOOK : COVF01UU - AMER FLEET COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVF01UU.
           05  COVF-REC-TYPE        PIC X(2).
           05  COVF-COVERAGE-NO           PIC X(12).
           05  COVF-FLEET-REF             PIC X(12).
           05  COVF-LINE-COUNT            PIC S9(9) COMP.
           05  COVF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVF-VESSEL-NAME           PIC X(40).
           05  COVF-INSURED-NAME          PIC X(60).
           05  COVF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVF-REMARKS               PIC X(120).
           05  COVF-PRIORITY              PIC S9(9) COMP.
           05  COVF-CARGO-CLASS           PIC X(4).
           05  COVF-QUANTITY              PIC S9(9) COMP.
           05  COVF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVF-FILLER          PIC X(22).
