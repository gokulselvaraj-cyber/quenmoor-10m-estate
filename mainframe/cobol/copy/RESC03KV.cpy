      * ==================================================================
      * COPYBOOK : RESC03KV - GULF CARGO RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESC03KV.
           05  RESC-REC-TYPE        PIC X(2).
           05  RESC-RESERVE-NO            PIC X(12).
           05  RESC-CARGO-REF             PIC X(16).
           05  RESC-INSURED-NAME          PIC X(60).
           05  RESC-REMARKS               PIC X(120).
           05  RESC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESC-SURVEYOR-REF          PIC X(12).
           05  RESC-CURRENCY-CODE         PIC X(3).
           05  RESC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESC-PRIORITY              PIC S9(9) COMP.
           05  RESC-APPROVED-FLAG         PIC X.
           05  RESC-FILLER          PIC X(23).
