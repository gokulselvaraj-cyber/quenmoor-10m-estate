      * ==================================================================
      * COPYBOOK : PREL06Q5 - NORDIC1LIABILITY PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREL06Q5.
           05  PREL-REC-TYPE        PIC X(2).
           05  PREL-PREMIUM-NO            PIC X(12).
           05  PREL-LIABILITY-REF         PIC X(10).
           05  PREL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREL-REMARKS               PIC X(120).
           05  PREL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PREL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PREL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PREL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREL-VESSEL-NAME           PIC X(40).
           05  PREL-UPDATED-TS            PIC X(26).
           05  PREL-FILLER          PIC X(21).
