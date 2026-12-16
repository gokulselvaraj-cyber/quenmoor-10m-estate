      * ==================================================================
      * COPYBOOK : POLB01J0 - APAC BROKER POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLB01J0.
           05  POLB-REC-TYPE        PIC X(2).
           05  POLB-POLICY-NO             PIC X(12).
           05  POLB-BROKER-REF            PIC X(16).
           05  POLB-SETTLEMENT-DATE       PIC 9(8).
           05  POLB-SETTLEMENT-DATE-R REDEFINES POLB-SETTLEMENT-DATE.
               10  POLB-YYYY  PIC 9(4).
               10  POLB-MM    PIC 99.
               10  POLB-DD    PIC 99.
           05  POLB-INSURED-NAME          PIC X(60).
           05  POLB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLB-SURVEYOR-REF          PIC X(12).
           05  POLB-LINE-COUNT            PIC S9(9) COMP.
           05  POLB-CARGO-CLASS           PIC X(4).
           05  POLB-UPDATED-TS            PIC X(26).
           05  POLB-APPROVED-FLAG         PIC X.
           05  POLB-FILLER          PIC X(28).
