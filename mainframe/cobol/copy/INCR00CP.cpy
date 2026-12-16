      * ==================================================================
      * COPYBOOK : INCR00CP - REINSURANCE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCR00CP.
           05  INCR-REC-TYPE        PIC X(2).
           05  INCR-INCIDENT-NO           PIC X(12).
           05  INCR-REINSURANCE-REF       PIC X(10).
           05  INCR-CREATED-TS            PIC X(26).
           05  INCR-LIEN-FLAG             PIC X.
           05  INCR-STATUS-CODE           PIC X(3).
           05  INCR-VESSEL-NAME           PIC X(40).
           05  INCR-VOYAGE-REF            PIC X(16).
           05  INCR-BROKER-REF            PIC X(14).
           05  INCR-PRIORITY              PIC S9(9) COMP.
           05  INCR-CURRENCY-CODE         PIC X(3).
           05  INCR-PORT-OF-DISCHARGE     PIC X(5).
           05  INCR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCR-FILLER          PIC X(17).
