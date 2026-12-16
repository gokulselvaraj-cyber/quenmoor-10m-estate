      * ==================================================================
      * COPYBOOK : EXCO02MR - NORDIC OFFSHORE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCO02MR.
           05  EXCO-REC-TYPE        PIC X(2).
           05  EXCO-EXCESS-NO             PIC X(12).
           05  EXCO-OFFSHORE-REF          PIC X(10).
           05  EXCO-INSURED-NAME          PIC X(60).
           05  EXCO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCO-CARGO-CLASS           PIC X(4).
           05  EXCO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCO-SURVEYOR-REF          PIC X(12).
           05  EXCO-FILLER          PIC X(19).
