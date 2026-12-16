      * ==================================================================
      * COPYBOOK : CURC05ZR - APAC1CARGO CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURC05ZR.
           05  CURC-REC-TYPE        PIC X(2).
           05  CURC-CURRENCY-NO           PIC X(12).
           05  CURC-CARGO-REF             PIC X(16).
           05  CURC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURC-VESSEL-NAME           PIC X(40).
           05  CURC-CREATED-TS            PIC X(26).
           05  CURC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURC-CURRENCY-CODE         PIC X(3).
           05  CURC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURC-PERIL-CODE            PIC X(4).
           05  CURC-UPDATED-TS            PIC X(26).
           05  CURC-PORT-OF-DISCHARGE     PIC X(5).
           05  CURC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURC-FILLER          PIC X(31).
