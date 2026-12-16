      * ==================================================================
      * COPYBOOK : INCO03TP - GULF OFFSHORE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCO03TP.
           05  INCO-REC-TYPE        PIC X(2).
           05  INCO-INCIDENT-NO           PIC X(12).
           05  INCO-OFFSHORE-REF          PIC X(12).
           05  INCO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCO-PORT-OF-LOADING       PIC X(5).
           05  INCO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCO-UPDATED-TS            PIC X(26).
           05  INCO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCO-VESSEL-NAME           PIC X(40).
           05  INCO-PRIORITY              PIC S9(9) COMP.
           05  INCO-INSURED-NAME          PIC X(60).
           05  INCO-STATUS-CODE           PIC X(3).
           05  INCO-FILLER          PIC X(29).
