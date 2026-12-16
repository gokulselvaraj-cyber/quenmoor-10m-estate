      * ==================================================================
      * COPYBOOK : CURR01X3 - AMER REINSURANCE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURR01X3.
           05  CURR-REC-TYPE        PIC X(2).
           05  CURR-CURRENCY-NO           PIC X(12).
           05  CURR-REINSURANCE-REF       PIC X(12).
           05  CURR-APPROVED-FLAG         PIC X.
           05  CURR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURR-BROKER-REF            PIC X(14).
           05  CURR-CARGO-CLASS           PIC X(4).
           05  CURR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURR-CURRENCY-CODE         PIC X(3).
           05  CURR-FILLER          PIC X(31).
