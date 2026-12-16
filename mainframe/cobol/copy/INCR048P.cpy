      * ==================================================================
      * COPYBOOK : INCR048P - BALTIC REINSURANCE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCR048P.
           05  INCR-REC-TYPE        PIC X(2).
           05  INCR-INCIDENT-NO           PIC X(12).
           05  INCR-REINSURANCE-REF       PIC X(10).
           05  INCR-PORT-OF-DISCHARGE     PIC X(5).
           05  INCR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCR-LINE-COUNT            PIC S9(9) COMP.
           05  INCR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCR-PERIL-CODE            PIC X(4).
           05  INCR-CURRENCY-CODE         PIC X(3).
           05  INCR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCR-REMARKS               PIC X(120).
           05  INCR-STATUS-CODE           PIC X(3).
           05  INCR-CARGO-CLASS           PIC X(4).
           05  INCR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCR-VOYAGE-REF            PIC X(16).
           05  INCR-FILLER          PIC X(17).
