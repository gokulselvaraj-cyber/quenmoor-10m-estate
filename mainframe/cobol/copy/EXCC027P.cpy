      * ==================================================================
      * COPYBOOK : EXCC027P - AMER CARGO EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCC027P.
           05  EXCC-REC-TYPE        PIC X(2).
           05  EXCC-EXCLUSION-NO          PIC X(12).
           05  EXCC-CARGO-REF             PIC X(10).
           05  EXCC-SURVEYOR-REF          PIC X(12).
           05  EXCC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCC-REMARKS               PIC X(120).
           05  EXCC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCC-CARGO-CLASS           PIC X(4).
           05  EXCC-CONTACT-EMAIL         PIC X(80).
           05  EXCC-CREATED-TS            PIC X(26).
           05  EXCC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCC-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCC-FILLER          PIC X(29).
