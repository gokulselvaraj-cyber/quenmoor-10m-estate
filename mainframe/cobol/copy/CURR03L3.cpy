      * ==================================================================
      * COPYBOOK : CURR03L3 - GULF REINSURANCE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURR03L3.
           05  CURR-REC-TYPE        PIC X(2).
           05  CURR-CURRENCY-NO           PIC X(12).
           05  CURR-REINSURANCE-REF       PIC X(12).
           05  CURR-CANCELLED-FLAG        PIC X.
           05  CURR-INSURED-NAME          PIC X(60).
           05  CURR-VESSEL-NAME           PIC X(40).
           05  CURR-CURRENCY-CODE         PIC X(3).
           05  CURR-BROKER-REF            PIC X(14).
           05  CURR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURR-STATUS-CODE           PIC X(3).
           05  CURR-FILLER          PIC X(31).
