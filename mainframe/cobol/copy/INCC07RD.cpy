      * ==================================================================
      * COPYBOOK : INCC07RD - IBERIA1CARGO INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCC07RD.
           05  INCC-REC-TYPE        PIC X(2).
           05  INCC-INCIDENT-NO           PIC X(12).
           05  INCC-CARGO-REF             PIC X(10).
           05  INCC-REMARKS               PIC X(120).
           05  INCC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCC-CARGO-CLASS           PIC X(4).
           05  INCC-CURRENCY-CODE         PIC X(3).
           05  INCC-TREATY-REF            PIC X(12).
           05  INCC-BROKER-REF            PIC X(14).
           05  INCC-UPDATED-TS            PIC X(26).
           05  INCC-FILLER          PIC X(17).
