      * ==================================================================
      * COPYBOOK : INCC06ND - AMER1CARGO INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCC06ND.
           05  INCC-REC-TYPE        PIC X(2).
           05  INCC-INCIDENT-NO           PIC X(12).
           05  INCC-CARGO-REF             PIC X(12).
           05  INCC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCC-CANCELLED-FLAG        PIC X.
           05  INCC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCC-SURVEYOR-REF          PIC X(12).
           05  INCC-FILLER          PIC X(17).
