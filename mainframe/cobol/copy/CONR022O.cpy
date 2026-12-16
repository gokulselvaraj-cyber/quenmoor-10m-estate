      * ==================================================================
      * COPYBOOK : CONR022O - AMER REINSURANCE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONR022O.
           05  CONR-REC-TYPE        PIC X(2).
           05  CONR-CONDITION-NO          PIC X(12).
           05  CONR-REINSURANCE-REF       PIC X(12).
           05  CONR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONR-QUANTITY              PIC S9(9) COMP.
           05  CONR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONR-FILLER          PIC X(16).
