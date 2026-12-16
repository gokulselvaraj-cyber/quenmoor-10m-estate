      * ==================================================================
      * COPYBOOK : CURH03TF - GULF HULL CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURH03TF.
           05  CURH-REC-TYPE        PIC X(2).
           05  CURH-CURRENCY-NO           PIC X(12).
           05  CURH-HULL-REF              PIC X(12).
           05  CURH-PRIORITY              PIC S9(9) COMP.
           05  CURH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURH-UPDATED-TS            PIC X(26).
           05  CURH-COUNTRY-CODE          PIC X(2).
           05  CURH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURH-PORT-OF-DISCHARGE     PIC X(5).
           05  CURH-VESSEL-NAME           PIC X(40).
           05  CURH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURH-CARGO-CLASS           PIC X(4).
           05  CURH-FILLER          PIC X(19).
