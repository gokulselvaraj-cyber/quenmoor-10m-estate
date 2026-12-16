      * ==================================================================
      * COPYBOOK : REFT04H7 - LEVANT TRANSIT REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFT04H7.
           05  REFT-REC-TYPE        PIC X(2).
           05  REFT-REFERRAL-NO           PIC X(12).
           05  REFT-TRANSIT-REF           PIC X(12).
           05  REFT-INSURED-NAME          PIC X(60).
           05  REFT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFT-CURRENCY-CODE         PIC X(3).
           05  REFT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFT-CREATED-TS            PIC X(26).
           05  REFT-UPDATED-TS            PIC X(26).
           05  REFT-CARGO-CLASS           PIC X(4).
           05  REFT-BROKER-REF            PIC X(14).
           05  REFT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFT-FILLER          PIC X(35).
