      * ==================================================================
      * COPYBOOK : CURR06X3 - NORDIC1REINSURANCE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURR06X3.
           05  CURR-REC-TYPE        PIC X(2).
           05  CURR-CURRENCY-NO           PIC X(12).
           05  CURR-REINSURANCE-REF       PIC X(16).
           05  CURR-PORT-OF-DISCHARGE     PIC X(5).
           05  CURR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURR-STATUS-CODE           PIC X(3).
           05  CURR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURR-BROKER-REF            PIC X(14).
           05  CURR-FILLER          PIC X(31).
