      * ==================================================================
      * COPYBOOK : INCR04SP - LEVANT REINSURANCE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCR04SP.
           05  INCR-REC-TYPE        PIC X(2).
           05  INCR-INCIDENT-NO           PIC X(12).
           05  INCR-REINSURANCE-REF       PIC X(10).
           05  INCR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCR-STATUS-CODE           PIC X(3).
           05  INCR-LINE-COUNT            PIC S9(9) COMP.
           05  INCR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCR-REMARKS               PIC X(120).
           05  INCR-APPROVED-FLAG         PIC X.
           05  INCR-PERIL-CODE            PIC X(4).
           05  INCR-PORT-OF-DISCHARGE     PIC X(5).
           05  INCR-UPDATED-TS            PIC X(26).
           05  INCR-FILLER          PIC X(17).
