      * ==================================================================
      * COPYBOOK : SALB05KL - APAC1BROKER SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALB05KL.
           05  SALB-REC-TYPE        PIC X(2).
           05  SALB-SALVAGE-NO            PIC X(12).
           05  SALB-BROKER-REF            PIC X(12).
           05  SALB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALB-CURRENCY-CODE         PIC X(3).
           05  SALB-UPDATED-TS            PIC X(26).
           05  SALB-VESSEL-NAME           PIC X(40).
           05  SALB-FILLER          PIC X(37).
