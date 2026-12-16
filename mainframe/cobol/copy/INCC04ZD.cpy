      * ==================================================================
      * COPYBOOK : INCC04ZD - LEVANT CARGO INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCC04ZD.
           05  INCC-REC-TYPE        PIC X(2).
           05  INCC-INCIDENT-NO           PIC X(12).
           05  INCC-CARGO-REF             PIC X(10).
           05  INCC-LINE-COUNT            PIC S9(9) COMP.
           05  INCC-UPDATED-TS            PIC X(26).
           05  INCC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCC-CREATED-BY            PIC X(12).
           05  INCC-QUANTITY              PIC S9(9) COMP.
           05  INCC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCC-VOYAGE-REF            PIC X(16).
           05  INCC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INCC-FILLER          PIC X(17).
